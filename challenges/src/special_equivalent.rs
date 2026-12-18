//! Challenge 5.

use itertools::Itertools;

/// Returns Yes (1) if `a` can be turned into `b` by swapping two characters at even positions, or two characters at
/// odd positions, any number of times, No (0) ow.
///
/// Complexity: `O(n log n)` time, `O(n)` extra space.
pub fn special_equivalent(a: &str, b: &str) -> bool {
    let halves = |s: &str| {
        let (even, odd): (Vec<_>, Vec<_>) = s.chars().enumerate().partition(|(i, _)| i % 2 == 0);
        [even, odd].map(|half| {
            half.into_iter()
                .map(|(_, c)| c)
                .sorted_unstable()
                .collect_vec()
        })
    };
    halves(a) == halves(b)
}

/// Same as [`special_equivalent`], written with plain loops.
pub fn special_equivalent_loop(a: &str, b: &str) -> bool {
    let a: Vec<char> = a.chars().collect();
    let b: Vec<char> = b.chars().collect();
    if a.len() != b.len() {
        return false;
    }

    let mut a_even = Vec::new();
    let mut a_odd = Vec::new();
    let mut b_even = Vec::new();
    let mut b_odd = Vec::new();
    for i in 0..a.len() {
        if i % 2 == 0 {
            a_even.push(a[i]);
            b_even.push(b[i]);
        } else {
            a_odd.push(a[i]);
            b_odd.push(b[i]);
        }
    }

    a_even.sort_unstable();
    a_odd.sort_unstable();
    b_even.sort_unstable();
    b_odd.sort_unstable();
    a_even == b_even && a_odd == b_odd
}
