# Scaling plan: 1M -> 10M -> 100M -> 1B

Data rule ~20 bytes/param: 1M=20MB, 10M=200MB, 100M=2GB, 1B=20GB
clean bn+en, open license, manifest-hashed.
Compute: naive GPU kernel 354 GFLOPS on T4 (peak ~8 TFLOPS fp32).
Before 10M training: tiled shared-memory matmul kernel, batched
windows, fused norm/softmax/SiLU kernels, fp16 mixed precision.
10M preset: d_model 352, 7 layers, 8 heads, context 512, mlp 1408.
Adam memory at 10M ~160MB, fits T4. 1B needs ~16GB optimizer alone:
multi-GPU cloud, not Colab. Architecture (HOS/CIA) must win at
1M-10M controlled comparison before any 100M+ spend.
