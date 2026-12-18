//! Challenge 1.

/// Returns the maximum nesting depth of the parentheses in `s`.
///
/// Complexity: `O(n)` time, `O(1)` extra space.
pub fn max_depth(s: &str) -> usize {
    s.chars()
        // Depth after each character
        .scan(0usize, |depth, c| {
            *depth = match c {
                '(' => *depth + 1,
                ')' => depth.saturating_sub(1),
                _ => *depth,
            };
            Some(*depth)
        })
        // Deepest point; 0 for the empty string
        .max()
        .unwrap_or(0)
}

/// Same as [`max_depth`], written as a plain loop.
pub fn max_depth_loop(s: &str) -> usize {
    let mut depth: usize = 0;
    let mut best: usize = 0;

    for c in s.chars() {
        if c == '(' {
            depth += 1;
        } else if c == ')' && depth > 0 {
            depth -= 1;
        }

        if depth > best {
            best = depth;
        }
    }

    best
}
