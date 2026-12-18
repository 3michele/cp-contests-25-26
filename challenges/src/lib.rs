//! Concise Rust puzzles.
//!
//! Each puzzle has two versions: the combinator one, which is the required solution, and a
//! `*_loop` one with the same behaviour, written with plain loops for comparison.

mod majority;
mod max_depth;
mod missing_number;
mod rle;
mod special_equivalent;

pub use majority::{majority, majority_loop};
pub use max_depth::{max_depth, max_depth_loop};
pub use missing_number::{missing_number, missing_number_loop};
pub use rle::{rle, rle_loop};
pub use special_equivalent::{special_equivalent, special_equivalent_loop};
