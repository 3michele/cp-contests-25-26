/// Returns the value missing from `a`, which holds `n = a.len()` distinct values of `0..=n`.
///
/// Complexity: `O(n)` time, `O(1)` extra space.
pub fn missing_number(a: &[u32]) -> u32 {
    let n = a.len();

    let mut result = n as u32;
    for i in 0..n {
        result ^= i as u32;
        result ^= a[i];
    }

    result
}
