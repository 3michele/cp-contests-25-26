/// Returns the maximum sum of a non-empty contiguous subarray of `a`, or `None` if `a` is empty.
///
/// Complexity: `O(n)` time, `O(1)` extra space.
pub fn max_sub_array(a: &[i32]) -> Option<i32> {
    if a.is_empty() {
        return None;
    }

    let mut ending_here = a[0];
    let mut best = a[0];

    for i in 1..a.len() {
        // Either start a new subarray at `i`, or extend the one ending at `i - 1`
        if ending_here + a[i] > a[i] {
            ending_here += a[i];
        } else {
            ending_here = a[i];
        }

        if ending_here > best {
            best = ending_here;
        }
    }

    Some(best)
}

/// Same problem, solved by divide and conquer; `None` if `a` is empty.
///
/// Complexity: `O(n log n)` time, `O(log n)` extra space for the recursion.
pub fn max_sub_array_divide_and_conquer(a: &[i32]) -> Option<i32> {
    if a.is_empty() {
        return None;
    }
    if a.len() == 1 {
        return Some(a[0]);
    }

    let mid = a.len() / 2;

    // Best suffix of the left half `a[..mid]`
    let mut best_suffix = i32::MIN;
    let mut sum = 0;
    for i in (0..mid).rev() {
        sum += a[i];
        if sum > best_suffix {
            best_suffix = sum;
        }
    }

    // Best prefix of the right half `a[mid..]`
    let mut best_prefix = i32::MIN;
    sum = 0;
    for j in mid..a.len() {
        sum += a[j];
        if sum > best_prefix {
            best_prefix = sum;
        }
    }

    let crossing = best_suffix + best_prefix;
    let best_left = max_sub_array_divide_and_conquer(&a[..mid]).unwrap();
    let best_right = max_sub_array_divide_and_conquer(&a[mid..]).unwrap();

    let mut best = crossing;
    if best_left > best {
        best = best_left;
    }
    if best_right > best {
        best = best_right;
    }
    Some(best)
}
