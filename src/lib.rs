//! MicroText: a text-to-text transformer built from scratch in Rust.
//!
//! Zero dependencies. The autodiff tape, Adam optimizer, RNG and
//! byte-level tokenizer are all hand-written in this crate.
//!
//! First milestone: a 10,016-parameter model that trains and generates.
//! The config scales from there (more layers, wider `d_model`, longer
//! context) without changing the code paths.

pub mod data;
pub mod model;
pub mod rng;
// Matrix kernels index several flat buffers at once; range loops are the
// clear way to write them.
#[allow(clippy::needless_range_loop)]
pub mod tape;

pub use model::{Config, Model};
