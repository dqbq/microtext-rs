//! MicroText CLI: `info`, `train`, `generate`.

use microtext::{Config, Model};
use std::path::Path;
use std::process::ExitCode;

const USAGE: &str = "\
microtext — text-to-text transformer from scratch (10K parameters)

USAGE:
  microtext info     [--model model.bin]
  microtext train    [--data data/sample.txt] [--steps 2000] [--lr 0.01]
                     [--seed 42] [--log-every 100] [--out model.bin]
  microtext generate [--model model.bin] [--prompt \"the small model\"]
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

fn train(args: &[String]) -> Result<(), String> {
    let data_path = flag(args, "--data").unwrap_or_else(|| "data/sample.txt".into());
    let steps: usize = parse(args, "--steps", 2000)?;
    let lr: f32 = parse(args, "--lr", 0.01)?;
    let seed: u64 = parse(args, "--seed", 42)?;
    let log_every: usize = parse(args, "--log-every", 100)?;
    let out = flag(args, "--out").unwrap_or_else(|| "model.bin".into());

    let data = std::fs::read(&data_path)
        .map_err(|e| format!("cannot read training data {data_path}: {e}"))?;
    let mut model = Model::new(Config::tiny_10k(), seed);
    println!(
        "training {} parameters on {} bytes, {steps} steps, lr {lr}",
        model.param_count(),
        data.len()
    );
    let (first, last) = model.train_on(&data, steps, lr, seed, log_every, &mut |step, loss| {
        println!("step {step:>6}  loss {loss:.4}");
    });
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
