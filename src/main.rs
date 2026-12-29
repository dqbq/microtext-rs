//! MicroText CLI: `info`, `prepare`, `train`, `generate`.

use microtext::{Config, Model};
use std::path::Path;
use std::process::ExitCode;

const USAGE: &str = "\
microtext — text-to-text model from scratch (10K and 100K presets)

USAGE:
  microtext info     [--size 10k|100k|100k-exp] [--model model.bin]
  microtext prepare  [--in data/sample-bn-en.txt] [--out-dir data/prepared]
                     [--val-percent 10]
  microtext extract  --in api-response.json   (Wikimedia JSON -> text)
  microtext train    [--size 100k] [--data data/sample-bn-en.txt]
                     [--val data/prepared/val.txt] [--steps 2000]
                     [--batch 4] [--lr 0.003] [--seed 42]
                     [--log-every 100] [--out model.bin]
  microtext generate [--model model.bin] [--prompt \"ছোট মডেল\"]
                     [--tokens 128] [--temperature 0.8] [--seed 42]
";

fn flag(args: &[String], name: &str) -> Option<String> {
    args.windows(2)
        .find(|pair| pair[0] == name)
        .map(|pair| pair[1].clone())
}

fn parse<T: std::str::FromStr>(args: &[String], name: &str, default: T) -> Result<T, String> {
    match flag(args, name) {
        Some(value) => value
            .parse::<T>()
            .map_err(|_| format!("invalid value for {name}: {value}")),
        None => Ok(default),
    }
}

fn config_for_size(args: &[String]) -> Result<Config, String> {
    match flag(args, "--size").as_deref() {
        None | Some("100k") => Ok(Config::small_100k()),
        Some("10k") => Ok(Config::tiny_10k()),
        Some("100k-exp") => Ok(Config::small_100k_experimental()),
        Some("1m") => Ok(Config::medium_1m()),
        Some("10m") => Ok(Config::medium_10m()),
        Some(other) => Err(format!(
            "unknown --size {other}; use 10k, 100k, or 100k-exp"
        )),
    }
}

fn load_or_new(args: &[String]) -> Result<Model, String> {
    match flag(args, "--model") {
        Some(path) => {
            Model::load(Path::new(&path)).map_err(|e| format!("cannot load model {path}: {e}"))
        }
        None => Ok(Model::new(config_for_size(args)?, 42)),
    }
}

fn info(args: &[String]) -> Result<(), String> {
    let model = load_or_new(args)?;
    let c = &model.config;
    println!("microtext {} parameters", model.param_count());
    println!(
        "vocab={} (bytes) embed_rank={} d_model={} layers={} heads={} loops={} \
         local_window={} context={} mlp_hidden={}",
        c.vocab,
        c.embed_rank,
        c.d_model,
        c.n_layer,
        c.n_head,
        c.n_loop,
        c.local_window,
        c.context,
        c.mlp_hidden
    );
    for (name, count) in model.param_breakdown() {
        println!("  {name:<24} {count:>6}");
    }
    println!("  {:<24} {:>6}", "TOTAL parameters", model.param_count());
    Ok(())
}

fn prepare(args: &[String]) -> Result<(), String> {
    let in_path = flag(args, "--in").unwrap_or_else(|| "data/sample-bn-en.txt".into());
    let out_dir = flag(args, "--out-dir").unwrap_or_else(|| "data/prepared".into());
    let val_percent: u64 = parse(args, "--val-percent", 10)?;
    if val_percent >= 100 {
        return Err("--val-percent must be below 100".into());
    }
    let raw =
        std::fs::read(&in_path).map_err(|e| format!("cannot read raw data {in_path}: {e}"))?;
    let prepared = microtext::data::prepare(&raw, val_percent);
    std::fs::create_dir_all(&out_dir)
        .map_err(|e| format!("cannot create output dir {out_dir}: {e}"))?;
    let train_path = format!("{out_dir}/train.txt");
    let val_path = format!("{out_dir}/val.txt");
    std::fs::write(&train_path, &prepared.train)
        .map_err(|e| format!("cannot write {train_path}: {e}"))?;
    std::fs::write(&val_path, &prepared.val)
        .map_err(|e| format!("cannot write {val_path}: {e}"))?;
    let s = &prepared.stats;
    println!(
        "input {} bytes, {} lines -> kept {}, duplicates removed {}, \
         too short removed {}, quality removed {}",
        s.input_bytes,
        s.lines_in,
        s.lines_kept,
        s.duplicates_removed,
        s.too_short_removed,
        s.quality_removed
    );
    println!("train {train_path}: {} bytes", s.train_bytes);
    println!("val   {val_path}: {} bytes", s.val_bytes);
    println!(
        "manifest train_hash={:016x} val_hash={:016x}",
        microtext::data::fnv1a(&prepared.train),
        microtext::data::fnv1a(&prepared.val)
    );
    if prepared.val.is_empty() {
        println!("warning: validation set is empty; add more data or raise --val-percent");
    }
    Ok(())
}

fn extract(args: &[String]) -> Result<(), String> {
    use std::io::Write;
    let in_path = flag(args, "--in").ok_or("extract needs --in <api-response.json>")?;
    let raw = std::fs::read(&in_path).map_err(|e| format!("cannot read {in_path}: {e}"))?;
    let text = microtext::data::extract_wiki_text(&raw);
    std::io::stdout()
        .write_all(&text)
        .map_err(|e| format!("cannot write extracted text: {e}"))
}

fn dump_extract() -> Result<(), String> {
    let stdin = std::io::stdin();
    let stdout = std::io::stdout();
    let n = microtext::data::extract_dump(stdin.lock(), stdout.lock())
        .map_err(|e| format!("dump extract failed: {e}"))?;
    eprintln!("dump-extract wrote {n} bytes");
    Ok(())
}

fn average(args: &[String]) -> Result<(), String> {
    let out = flag(args, "--out").ok_or("average needs --out <model.bin>")?;
    let paths: Vec<&String> = args
        .iter()
        .filter(|a| a.ends_with(".bin") && *a != &out)
        .collect();
    if paths.is_empty() {
        return Err("average needs input .bin files".into());
    }
    let mut models = Vec::new();
    for path in &paths {
        models.push(
            Model::load(std::path::Path::new(path))
                .map_err(|e| format!("cannot load {path}: {e}"))?,
        );
    }
    let merged = Model::average(&models).ok_or("model shapes differ")?;
    merged
        .save(std::path::Path::new(&out))
        .map_err(|e| e.to_string())?;
    println!("averaged {} models -> {out}", models.len());
    Ok(())
}

fn curriculum(args: &[String]) -> Result<(), String> {
    let out = flag(args, "--out").unwrap_or_else(|| "curriculum.txt".into());
    let lines: usize = parse(args, "--lines", 20000)?;
    let text = microtext::curriculum::generate(lines);
    std::fs::write(&out, &text).map_err(|e| e.to_string())?;
    println!("curriculum: {} bytes -> {out}", text.len());
    Ok(())
}

fn eval(args: &[String]) -> Result<(), String> {
    let model_path = flag(args, "--model").ok_or("eval needs --model")?;
    let data_path = flag(args, "--data").ok_or("eval needs --data")?;
    let windows: usize = parse(args, "--windows", 50)?;
    let model = Model::load(std::path::Path::new(&model_path))
        .map_err(|e| format!("cannot load {model_path}: {e}"))?;
    let data = std::fs::read(&data_path).map_err(|e| e.to_string())?;
    println!("{:.4}", model.eval_loss(&data, windows));
    Ok(())
}

fn quantize(args: &[String]) -> Result<(), String> {
    let model_path = flag(args, "--model").ok_or("quantize needs --model")?;
    let out = flag(args, "--out").ok_or("quantize needs --out")?;
    let bits: u32 = parse(args, "--bits", 4)?;
    let model = Model::load(std::path::Path::new(&model_path))
        .map_err(|e| format!("cannot load {model_path}: {e}"))?;
    model
        .save_quantized(std::path::Path::new(&out), bits)
        .map_err(|e| e.to_string())?;
    let before = std::fs::metadata(&model_path).map(|m| m.len()).unwrap_or(0);
    let after = std::fs::metadata(&out).map(|m| m.len()).unwrap_or(0);
    println!(
        "quantized {bits}-bit: {before} -> {after} bytes ({:.1}x smaller)",
        before as f64 / after.max(1) as f64
    );
    Ok(())
}

fn asio_train(args: &[String]) -> Result<(), String> {
    let data_path = flag(args, "--data").ok_or("asio-train needs --data")?;
    let epochs: usize = parse(args, "--epochs", 20)?;
    let window: usize = parse(args, "--window", 16)?;
    let order: usize = parse(args, "--order", 3)?;
    let data = std::fs::read(&data_path).map_err(|e| e.to_string())?;
    let split = data.len() * 9 / 10;
    let (train, val) = data.split_at(split);
    let mut model = microtext::asio::Asio::new(window, order);
    println!(
        "ASIO params={} file_bytes~{} window={window} order={order}",
        model.param_count(),
        model.param_count() * 4
    );
    for epoch in 0..epochs {
        let mut total = 0.0f32;
        let mut n = 0usize;
        for i in 1..train.len() {
            let start = i.saturating_sub(window);
            total += model.learn(&train[start..i], train[i], 0.5);
            n += 1;
        }
        println!(
            "epoch {epoch} mean_residual={:.4} train_acc={:.4} val_acc={:.4}",
            total / n as f32,
            model.accuracy(&train[..train.len().min(20000)]),
            model.accuracy(&val[..val.len().min(20000)])
        );
    }
    Ok(())
}

fn train(args: &[String]) -> Result<(), String> {
    let data_path = flag(args, "--data").unwrap_or_else(|| "data/sample-bn-en.txt".into());
    let steps: usize = parse(args, "--steps", 2000)?;
    let batch: usize = parse(args, "--batch", 4)?;
    let lr: f32 = parse(args, "--lr", 0.003)?;
    let seed: u64 = parse(args, "--seed", 42)?;
    let log_every: usize = parse(args, "--log-every", 100)?;
    let out = flag(args, "--out").unwrap_or_else(|| "model.bin".into());

    let data = std::fs::read(&data_path)
        .map_err(|e| format!("cannot read training data {data_path}: {e}"))?;
    let val_data = match flag(args, "--val") {
        Some(path) => Some(
            std::fs::read(&path).map_err(|e| format!("cannot read validation data {path}: {e}"))?,
        ),
        None => None,
    };
    let mut model = match flag(args, "--init") {
        Some(path) => Model::load(std::path::Path::new(&path))
            .map_err(|e| format!("cannot load init {path}: {e}"))?,
        None => Model::new(config_for_size(args)?, seed),
    };
    println!(
        "training {} parameters on {} bytes, {steps} steps, batch {batch}, peak lr {lr}",
        model.param_count(),
        data.len()
    );
    // Train in chunks so validation loss can be measured between chunks.
    // With validation data, the checkpoint saved is the best-val one,
    // not the final one: Experiment 1 showed both presets overfit the
    // small corpus after ~1,000 steps while train loss kept falling.
    let chunk = if log_every == 0 { steps } else { log_every };
    let mut done = 0;
    let mut first = 0.0;
    let mut last = 0.0;
    let mut best: Option<(f32, usize)> = None;
    while done < steps {
        let this = chunk.min(steps - done);
        let chunk_lr = microtext::model::lr_at(done, steps, lr);
        let (chunk_first, chunk_last) = model.train_on(
            &data,
            this,
            batch,
            chunk_lr,
            seed + done as u64,
            0,
            &mut |_, _| {},
        );
        if done == 0 {
            first = chunk_first;
        }
        last = chunk_last;
        done += this;
        match &val_data {
            Some(val) if !val.is_empty() => {
                let val_loss = model.eval_loss(val, 20);
                println!("step {done:>6}  loss {last:.4}  val_loss {val_loss:.4}");
                if best.map_or(true, |(best_loss, _)| val_loss < best_loss) {
                    model
                        .save(Path::new(&out))
                        .map_err(|e| format!("cannot save model {out}: {e}"))?;
                    best = Some((val_loss, done));
                }
            }
            _ => println!("step {done:>6}  loss {last:.4}"),
        }
    }
    match best {
        Some((best_loss, best_step)) => {
            println!(
                "loss {first:.4} -> {last:.4}; saved best checkpoint \
                 (val_loss {best_loss:.4} at step {best_step}) to {out}"
            );
        }
        None => {
            model
                .save(Path::new(&out))
                .map_err(|e| format!("cannot save model {out}: {e}"))?;
            println!("loss {first:.4} -> {last:.4}; saved {out}");
        }
    }
    Ok(())
}

fn generate(args: &[String]) -> Result<(), String> {
    let model = load_or_new(args)?;
    let prompt = flag(args, "--prompt").unwrap_or_else(|| "the small model".into());
    let tokens: usize = parse(args, "--tokens", 128)?;
    let temperature: f32 = parse(args, "--temperature", 0.8)?;
    let seed: u64 = parse(args, "--seed", 42)?;
    let out = model.generate(prompt.as_bytes(), tokens, temperature, seed);
    println!("{}", String::from_utf8_lossy(&out));
    Ok(())
}

fn run() -> Result<(), String> {
    let args: Vec<String> = std::env::args().skip(1).collect();
    match args.first().map(String::as_str) {
        Some("info") => info(&args[1..]),
        Some("gpu-test") => match microtext::gpu::gpu_test() {
            Ok(m) => {
                println!("{m}");
                Ok(())
            }
            Err(e) => Err(e),
        },
        Some("prepare") => prepare(&args[1..]),
        Some("extract") => extract(&args[1..]),
        Some("dump-extract") => dump_extract(),
        Some("average") => average(&args[1..]),
        Some("curriculum") => curriculum(&args[1..]),
        Some("eval") => eval(&args[1..]),
        Some("quantize") => quantize(&args[1..]),
        Some("asio-train") => asio_train(&args[1..]),
        Some("train") => train(&args[1..]),
        Some("generate") => generate(&args[1..]),
        Some("-h" | "--help" | "help") | None => {
            print!("{USAGE}");
            Ok(())
        }
        Some(other) => Err(format!("unknown command: {other}\n\n{USAGE}")),
    }
}

fn main() -> ExitCode {
    match run() {
        Ok(()) => ExitCode::SUCCESS,
        Err(message) => {
            eprintln!("error: {message}");
            ExitCode::FAILURE
        }
    }
}
