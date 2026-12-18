//! Challenge 4.

use itertools::Itertools;

/// Returns the run-length encoding of `s`, as `(character, length)` pairs.
///
/// Complexity: `O(n)` time, `O(1)` extra space besides the output.
pub fn rle(s: &str) -> Vec<(char, usize)> {
    s.chars()
        .chunk_by(|&c| c)
        .into_iter()
        .map(|(c, run)| (c, run.count()))
        .collect()
}

/// Same as [`rle`], written as a plain loop.
pub fn rle_loop(s: &str) -> Vec<(char, usize)> {
    let mut runs: Vec<(char, usize)> = Vec::new();

    for c in s.chars() {
        match runs.last_mut() {
            Some(last) if last.0 == c => last.1 += 1,
            _ => runs.push((c, 1)),
        }
    }

    runs
}
