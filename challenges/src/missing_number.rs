//! Challenge 2.

/// Returns the value missing from `a`, which contains `n = a.len()` distinct values from the range
/// above.
///
/// Complexity: `O(n)` time, `O(1)` extra space.
pub fn missing_number(a: &[u32]) -> u32 {
    a.iter()
        // Pair each value with its index `i`
        .zip(0u32..)
        .fold(a.len() as u32, |acc, (&v, i)| acc ^ v ^ i)
}

/// Same as [`missing_number`], written as a plain loop.
pub fn missing_number_loop(a: &[u32]) -> u32 {
    let n = a.len();
    let mut result = n as u32;

    for i in 0..n {
        result ^= a[i];
        result ^= i as u32;
    }

    result
}
