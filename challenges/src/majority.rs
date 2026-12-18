//! Challenge 3.

/// Returns the value occurring more than `⌊n/2⌋` times in `a`, if there is one.
///
/// Complexity: `O(n)` time, `O(1)` extra space.
pub fn majority(a: &[u32]) -> Option<u32> {
    // First pass: the only possible majority element
    let (candidate, _) = a.iter().fold((0, 0usize), |(c, count), &x| match count {
        0 => (x, 1),
        _ if x == c => (c, count + 1),
        _ => (c, count - 1),
    });

    // Second pass: check if it is a majority element
    let occurrences = a.iter().filter(|&&x| x == candidate).count();
    (occurrences > a.len() / 2).then_some(candidate)
}

/// Same as [`majority`], written as two plain loops.
pub fn majority_loop(a: &[u32]) -> Option<u32> {
    // First pass: Boyer-Moore voting
    let mut candidate: u32 = 0;
    let mut count: usize = 0;
    for i in 0..a.len() {
        if count == 0 {
            candidate = a[i];
            count = 1;
        } else if a[i] == candidate {
            count += 1;
        } else {
            count -= 1;
        }
    }

    // Second pass: count the occurrences of the candidate
    let mut occurrences: usize = 0;
    for i in 0..a.len() {
        if a[i] == candidate {
            occurrences += 1;
        }
    }

    if occurrences > a.len() / 2 {
        Some(candidate)
    } else {
        None
    }
}
