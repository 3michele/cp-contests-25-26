use std::collections::VecDeque;

/// Returns the maximum of each window of `k` consecutive elements of `a`, from left to right.
///
/// Complexity: `O(n)` time, since each position enters and leaves the deque at most once;
/// `O(k)` extra space.
pub fn max_sliding_window(a: &[i32], k: usize) -> Vec<i32> {
    if k == 0 || k > a.len() {
        return Vec::new();
    }

    let mut queue: VecDeque<usize> = VecDeque::with_capacity(k);
    let mut result = Vec::with_capacity(a.len() - k + 1);

    for i in 0..a.len() {
        // Drop the front position if it has just left the window `[i + 1 - k, i]`
        if let Some(&front) = queue.front() {
            if front + k <= i {
                queue.pop_front();
            }
        }

        // Drop from the back the positions whose value is not larger than `a[i]`
        while let Some(&back) = queue.back() {
            if a[back] <= a[i] {
                queue.pop_back();
            } else {
                break;
            }
        }
        queue.push_back(i);

        // Once the first window is complete, its maximum is at the front
        if i + 1 >= k {
            result.push(a[queue[0]]);
        }
    }

    result
}
