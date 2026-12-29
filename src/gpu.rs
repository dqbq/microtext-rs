//! Hand-written GPU matmul: PTX kernel written by us, CUDA driver API
//! called through dlopen FFI. No crates, no CUDA toolkit at build time.
//! The PTX is JIT-compiled by the driver on the target GPU (Colab T4).

use std::ffi::{c_char, c_void, CString};
use std::time::Instant;

const PTX: &str = r#"
.version 7.0
.target sm_75
.address_size 64
.visible .entry matmul(
    .param .u64 A, .param .u64 B, .param .u64 C,
    .param .u32 M, .param .u32 N, .param .u32 K
)
{
    .reg .pred %p<3>;
    .reg .f32 %f<5>;
    .reg .b32 %r<12>;
    .reg .b64 %rd<10>;
    ld.param.u64 %rd1, [A];
    ld.param.u64 %rd2, [B];
    ld.param.u64 %rd3, [C];
    ld.param.u32 %r6, [M];
    ld.param.u32 %r7, [N];
    ld.param.u32 %r8, [K];
    mov.u32 %r1, %ctaid.x;
    mov.u32 %r2, %ntid.x;
    mov.u32 %r3, %tid.x;
    mad.lo.u32 %r4, %r1, %r2, %r3;
    mov.u32 %r1, %ctaid.y;
    mov.u32 %r2, %ntid.y;
    mov.u32 %r3, %tid.y;
    mad.lo.u32 %r5, %r1, %r2, %r3;
    setp.ge.u32 %p1, %r5, %r6;
    setp.ge.u32 %p2, %r4, %r7;
    or.pred %p1, %p1, %p2;
    @%p1 bra DONE;
    mov.f32 %f1, 0f00000000;
    mov.u32 %r9, 0;
LOOP:
    setp.ge.u32 %p1, %r9, %r8;
    @%p1 bra STORE;
    mul.lo.u32 %r10, %r5, %r8;
    add.u32 %r10, %r10, %r9;
    cvt.u64.u32 %rd4, %r10;
    shl.b64 %rd4, %rd4, 2;
    add.u64 %rd4, %rd1, %rd4;
    ld.global.f32 %f2, [%rd4];
    mul.lo.u32 %r10, %r9, %r7;
    add.u32 %r10, %r10, %r4;
    cvt.u64.u32 %rd5, %r10;
    shl.b64 %rd5, %rd5, 2;
    add.u64 %rd5, %rd2, %rd5;
    ld.global.f32 %f3, [%rd5];
    fma.rn.f32 %f1, %f2, %f3, %f1;
    add.u32 %r9, %r9, 1;
    bra LOOP;
STORE:
    mul.lo.u32 %r10, %r5, %r7;
    add.u32 %r10, %r10, %r4;
    cvt.u64.u32 %rd6, %r10;
    shl.b64 %rd6, %rd6, 2;
    add.u64 %rd6, %rd3, %rd6;
    st.global.f32 [%rd6], %f1;
DONE:
    ret;
}
"#;

#[link(name = "dl")]
extern "C" {
    fn dlopen(filename: *const c_char, flag: i32) -> *mut c_void;
    fn dlsym(handle: *mut c_void, symbol: *const c_char) -> *mut c_void;
}

type CuResult = i32;
type FnInit = unsafe extern "C" fn(u32) -> CuResult;
type FnDeviceGet = unsafe extern "C" fn(*mut i32, i32) -> CuResult;
type FnCtxCreate = unsafe extern "C" fn(*mut *mut c_void, u32, i32) -> CuResult;
type FnModuleLoad = unsafe extern "C" fn(*mut *mut c_void, *const c_void) -> CuResult;
type FnModuleFn = unsafe extern "C" fn(*mut *mut c_void, *mut c_void, *const c_char) -> CuResult;
type FnMemAlloc = unsafe extern "C" fn(*mut u64, usize) -> CuResult;
type FnMemcpyHtoD = unsafe extern "C" fn(u64, *const c_void, usize) -> CuResult;
type FnMemcpyDtoH = unsafe extern "C" fn(*mut c_void, u64, usize) -> CuResult;
type FnLaunch = unsafe extern "C" fn(
    *mut c_void,
    u32,
    u32,
    u32,
    u32,
    u32,
    u32,
    u32,
    *mut c_void,
    *mut *mut c_void,
    *mut *mut c_void,
) -> CuResult;
type FnSync = unsafe extern "C" fn() -> CuResult;
type FnMemFree = unsafe extern "C" fn(u64) -> CuResult;

struct Cuda {
    init: FnInit,
    device_get: FnDeviceGet,
    ctx_create: FnCtxCreate,
    module_load: FnModuleLoad,
    module_fn: FnModuleFn,
    mem_alloc: FnMemAlloc,
    h2d: FnMemcpyHtoD,
    d2h: FnMemcpyDtoH,
    launch: FnLaunch,
    sync: FnSync,
    mem_free: FnMemFree,
}

fn load() -> Result<Cuda, String> {
    unsafe {
        let name = CString::new("libcuda.so.1").unwrap();
        let lib = dlopen(name.as_ptr(), 1); // RTLD_LAZY
        if lib.is_null() {
            return Err("libcuda.so.1 not found (no NVIDIA driver / GPU runtime)".into());
        }
        macro_rules! sym {
            ($n:literal, $t:ty) => {{
                let s = CString::new($n).unwrap();
                let p = dlsym(lib, s.as_ptr());
                if p.is_null() {
                    return Err(format!("missing CUDA symbol {}", $n));
                }
                std::mem::transmute::<*mut c_void, $t>(p)
            }};
        }
        Ok(Cuda {
            init: sym!("cuInit", FnInit),
            device_get: sym!("cuDeviceGet", FnDeviceGet),
            ctx_create: sym!("cuCtxCreate", FnCtxCreate),
            module_load: sym!("cuModuleLoadData", FnModuleLoad),
            module_fn: sym!("cuModuleGetFunction", FnModuleFn),
            mem_alloc: sym!("cuMemAlloc", FnMemAlloc),
            h2d: sym!("cuMemcpyHtoD", FnMemcpyHtoD),
            d2h: sym!("cuMemcpyDtoH", FnMemcpyDtoH),
            launch: sym!("cuLaunchKernel", FnLaunch),
            sync: sym!("cuCtxSynchronize", FnSync),
            mem_free: sym!("cuMemFree", FnMemFree),
        })
    }
}

fn check(code: CuResult, what: &str) -> Result<(), String> {
    if code == 0 {
        Ok(())
    } else {
        Err(format!("{what} failed: CUDA error {code}"))
    }
}

/// GPU matmul C = A*B, row-major f32. Returns C.
pub fn gpu_matmul(
    a: &[f32],
    b: &[f32],
    m: usize,
    n: usize,
    k: usize,
    iters: usize,
) -> Result<(Vec<f32>, f64), String> {
    let cu = load()?;
    unsafe {
        check((cu.init)(0), "cuInit")?;
        let mut dev: i32 = 0;
        check((cu.device_get)(&mut dev, 0), "cuDeviceGet")?;
        let mut ctx: *mut c_void = std::ptr::null_mut();
        check((cu.ctx_create)(&mut ctx, 0, dev), "cuCtxCreate")?;
        let ptx = CString::new(PTX).unwrap();
        let mut module: *mut c_void = std::ptr::null_mut();
        check(
            (cu.module_load)(&mut module, ptx.as_ptr() as *const c_void),
            "cuModuleLoadData",
        )?;
        let fname = CString::new("matmul").unwrap();
        let mut func: *mut c_void = std::ptr::null_mut();
        check(
            (cu.module_fn)(&mut func, module, fname.as_ptr()),
            "cuModuleGetFunction",
        )?;
        let (mut da, mut db, mut dc) = (0u64, 0u64, 0u64);
        check((cu.mem_alloc)(&mut da, m * k * 4), "cuMemAlloc A")?;
        check((cu.mem_alloc)(&mut db, k * n * 4), "cuMemAlloc B")?;
        check((cu.mem_alloc)(&mut dc, m * n * 4), "cuMemAlloc C")?;
        check(
            (cu.h2d)(da, a.as_ptr() as *const c_void, m * k * 4),
            "HtoD A",
        )?;
        check(
            (cu.h2d)(db, b.as_ptr() as *const c_void, k * n * 4),
            "HtoD B",
        )?;
        let (mu, nu, ku) = (m as u32, n as u32, k as u32);
        let mut params: [*mut c_void; 6] = [
            &mut da as *mut u64 as *mut c_void,
            &mut db as *mut u64 as *mut c_void,
            &mut dc as *mut u64 as *mut c_void,
            &mu as *const u32 as *mut c_void,
            &nu as *const u32 as *mut c_void,
            &ku as *const u32 as *mut c_void,
        ];
        let grid_x = n.div_ceil(16) as u32;
        let grid_y = m.div_ceil(16) as u32;
        let start = Instant::now();
        for _ in 0..iters {
            check(
                (cu.launch)(
                    func,
                    grid_x,
                    grid_y,
                    1,
                    16,
                    16,
                    1,
                    0,
                    std::ptr::null_mut(),
                    params.as_mut_ptr(),
                    std::ptr::null_mut(),
                ),
                "cuLaunchKernel",
            )?;
        }
        check((cu.sync)(), "cuCtxSynchronize")?;
        let secs = start.elapsed().as_secs_f64();
        let mut c = vec![0f32; m * n];
        check(
            (cu.d2h)(c.as_mut_ptr() as *mut c_void, dc, m * n * 4),
            "DtoH C",
        )?;
        (cu.mem_free)(da);
        (cu.mem_free)(db);
        (cu.mem_free)(dc);
        Ok((c, secs))
    }
}

pub fn gpu_test() -> Result<String, String> {
    let (m, n, k, iters) = (512usize, 512usize, 512usize, 50usize);
    let mut seed = 0x1234_5678u64;
    let mut rnd = move || {
        seed = seed.wrapping_mul(6364136223846793005).wrapping_add(1);
        ((seed >> 33) as f32 / (1u64 << 31) as f32) - 0.5
    };
    let a: Vec<f32> = (0..m * k).map(|_| rnd()).collect();
    let b: Vec<f32> = (0..k * n).map(|_| rnd()).collect();
    let (c, secs) = gpu_matmul(&a, &b, m, n, k, iters)?;
    // CPU reference on a few entries
    let mut max_diff = 0f32;
    for &(i, j) in &[(0, 0), (10, 20), (511, 511), (100, 7), (255, 300)] {
        let mut s = 0f32;
        for t in 0..k {
            s += a[i * k + t] * b[t * n + j];
        }
        max_diff = max_diff.max((s - c[i * n + j]).abs());
    }
    let gflops = 2.0 * (m * n * k) as f64 * iters as f64 / secs / 1e9;
    Ok(format!(
        "GPU matmul {m}x{k}x{n} x{iters}: {secs:.3}s, {gflops:.1} GFLOPS, max |gpu-cpu| = {max_diff:.2e}"))
}

/// Cached GPU context for training dispatch. Single-threaded use.
static GPU: std::sync::OnceLock<Option<(Cuda, usize)>> = std::sync::OnceLock::new();

fn gpu_ctx() -> Option<&'static (Cuda, usize)> {
    GPU.get_or_init(|| {
        if std::env::var("MICROTEXT_GPU")
            .map(|v| v == "0")
            .unwrap_or(false)
        {
            return None;
        }
        let cu = load().ok()?;
        unsafe {
            if (cu.init)(0) != 0 {
                return None;
            }
            let mut dev: i32 = 0;
            if (cu.device_get)(&mut dev, 0) != 0 {
                return None;
            }
            let mut ctx: *mut c_void = std::ptr::null_mut();
            if (cu.ctx_create)(&mut ctx, 0, dev) != 0 {
                return None;
            }
            let ptx = CString::new(PTX).unwrap();
            let mut module: *mut c_void = std::ptr::null_mut();
            if (cu.module_load)(&mut module, ptx.as_ptr() as *const c_void) != 0 {
                return None;
            }
            let fname = CString::new("matmul").unwrap();
            let mut func: *mut c_void = std::ptr::null_mut();
            if (cu.module_fn)(&mut func, module, fname.as_ptr()) != 0 {
                return None;
            }
            Some((cu, func as usize))
        }
    })
    .as_ref()
}

/// Try GPU matmul; None means fall back to CPU.
pub fn try_matmul(a: &[f32], b: &[f32], m: usize, n: usize, k: usize) -> Option<Vec<f32>> {
    let (cu, func) = gpu_ctx()?;
    let func = *func as *mut c_void;
    unsafe {
        let (mut da, mut db, mut dc) = (0u64, 0u64, 0u64);
        if (cu.mem_alloc)(&mut da, m * k * 4) != 0 {
            return None;
        }
        if (cu.mem_alloc)(&mut db, k * n * 4) != 0 {
            (cu.mem_free)(da);
            return None;
        }
        if (cu.mem_alloc)(&mut dc, m * n * 4) != 0 {
            (cu.mem_free)(da);
            (cu.mem_free)(db);
            return None;
        }
        let ok = (cu.h2d)(da, a.as_ptr() as *const c_void, m * k * 4) == 0
            && (cu.h2d)(db, b.as_ptr() as *const c_void, k * n * 4) == 0;
        if !ok {
            (cu.mem_free)(da);
            (cu.mem_free)(db);
            (cu.mem_free)(dc);
            return None;
        }
        let (mu, nu, ku) = (m as u32, n as u32, k as u32);
        let mut params: [*mut c_void; 6] = [
            &mut da as *mut u64 as *mut c_void,
            &mut db as *mut u64 as *mut c_void,
            &mut dc as *mut u64 as *mut c_void,
            &mu as *const u32 as *mut c_void,
            &nu as *const u32 as *mut c_void,
            &ku as *const u32 as *mut c_void,
        ];
        let launched = (cu.launch)(
            func,
            n.div_ceil(16) as u32,
            m.div_ceil(16) as u32,
            1,
            16,
            16,
            1,
            0,
            std::ptr::null_mut(),
            params.as_mut_ptr(),
            std::ptr::null_mut(),
        ) == 0
            && (cu.sync)() == 0;
        if !launched {
            (cu.mem_free)(da);
            (cu.mem_free)(db);
            (cu.mem_free)(dc);
            return None;
        }
        let mut c = vec![0f32; m * n];
        let got = (cu.d2h)(c.as_mut_ptr() as *mut c_void, dc, m * n * 4) == 0;
        (cu.mem_free)(da);
        (cu.mem_free)(db);
        (cu.mem_free)(dc);
        if got {
            Some(c)
        } else {
            None
        }
    }
}
