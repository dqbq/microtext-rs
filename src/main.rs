//! MicroText CLI: `info`, `prepare`, `train`, `generate`.

use microtext::{Config, Model};
use std::path::Path;
use std::process::ExitCode;

const USAGE: &str = "\
microtext — text-to-text transformer from scratch (10K parameters)

USAGE:
  microtext info     [--model model.bin]
  microtext prepare  [--in data/sample-bn-en.txt] [--out-dir data/prepared]
                     [--val-percent 10]
  microtext train    [--data data/sample-bn-en.txt] [--val data/prepared/val.txt]
                     [--steps 2000] [--lr 0.01] [--seed 42]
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

fn load_or_new(args: &[String]) -> Result<Model, String> {
    match flag(args, "--model") {
        Some(path) => {
            Model::load(Path::new(&path)).map_err(|e| format!("cannot load model {path}: {e}"))
        }
        None => Ok(Model::new(Config::tiny_10k(), 42)),
    }
}

fn info(args: &[String]) -> Result<(), String> {
    let model = load_or_new(args)?;
    let c = &model.config;
    println!("microtext tiny-10k");
    println!(
        "vocab={} (bytes) embed_rank={} d_model={} layers={} context={} mlp_hidden={}",
        c.vocab, c.embed_rank, c.d_model, c.n_layer, c.context, c.mlp_hidden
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
        "input {} bytes, {} lines -> kept {}, duplicates removed {}, too short removed {}",
        s.input_bytes, s.lines_in, s.lines_kept, s.duplicates_removed, s.too_short_removed
    );
    println!("train {train_path}: {} bytes", s.train_bytes);
    println!("val   {val_path}: {} bytes", s.val_bytes);
    if prepared.val.is_empty() {
        println!("warning: validation set is empty; add more data or raise --val-percent");
    }
    Ok(())
}

fn train(args: &[String]) -> Result<(), String> {
    let data_path = flag(args, "--data").unwrap_or_else(|| "data/sample-bn-en.txt".into());
    let steps: usize = parse(args, "--steps", 2000)?;
    let lr: f32 = parse(args, "--lr", 0.01)?;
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
    let mut model = Model::new(Config::tiny_10k(), seed);
    println!(
        "training {} parameters on {} bytes, {steps} steps, lr {lr}",
        model.param_count(),
        data.len()
    );
    // Train in chunks so validation loss can be measured between chunks.
    let chunk = if log_every == 0 { steps } else { log_every };
    let mut done = 0;
    let mut first = 0.0;
    let mut last = 0.0;
    while done < steps {
        let this = chunk.min(steps - done);
        let (chunk_first, chunk_last) =
            model.train_on(&data, this, lr, seed + done as u64, 0, &mut |_, _| {});
        if done == 0 {
            first = chunk_first;
        }
        last = chunk_last;
        done += this;
        match &val_data {
            Some(val) if !val.is_empty() => {
                let val_loss = model.eval_loss(val, 20);
                println!("step {done:>6}  loss {last:.4}  val_loss {val_loss:.4}");
            }
            _ => println!("step {done:>6}  loss {last:.4}"),
        }
    }
    model
        .save(Path::new(&out))
        .map_err(|e| format!("cannot save model {out}: {e}"))?;
    println!("loss {first:.4} -> {last:.4}; saved {out}");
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
        Some("prepare") => prepare(&args[1..]),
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
