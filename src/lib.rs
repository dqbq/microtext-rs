//! MicroText: a text-to-text transformer built from scratch in Rust.
//!
//! Zero dependencies. The autodiff tape, Adam optimizer, RNG and
//! byte-level tokenizer are all hand-written in this crate.
//!
//! Milestones: 10,016-parameter and 100,672-parameter presets, plus an
//! experimental 100K variant (looped shared layers, mixed local/global
//! heads) measured against the plain baseline. See `docs/research.md`.

pub mod asio;
pub mod curriculum;
pub mod data;
pub mod gpu;
pub mod model;
pub mod rng;
// Matrix kernels index several flat buffers at once; range loops are the
// clear way to write them.
#[allow(clippy::needless_range_loop)]
pub mod tape;

pub use model::{Config, Model};
