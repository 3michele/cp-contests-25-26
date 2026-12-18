//! Problem 2: design a course.

/// Returns the difficulties of the topics sorted by increasing beauty and, for equal beauty, by
/// decreasing difficulty.
///
/// The courses are then the strictly increasing subsequences.
fn sorted_difficulties(topics: &[(i32, i32)]) -> Vec<i32> {
    let mut sorted = topics.to_vec();
    sorted.sort_unstable_by(|a, b| a.0.cmp(&b.0).then(b.1.cmp(&a.1)));
    sorted.iter().map(|topic| topic.1).collect()
}

/// Returns the length of the longest course, as a longest increasing subsequence.
///
/// `O(n log n)` time, `O(n)` extra space.
pub fn longest_course(topics: &[(i32, i32)]) -> usize {
    // tail[l] = smallest last element of an increasing subsequence of length l + 1
    let mut tail: Vec<i32> = Vec::new();

    for x in sorted_difficulties(topics) {
        // First position in tail with a value >= x
        let mut lo = 0;
        let mut hi = tail.len();
        while lo < hi {
            let mid = (lo + hi) / 2;
            if tail[mid] < x {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }

        if lo == tail.len() {
            tail.push(x);
        } else {
            tail[lo] = x;
        }
    }

    tail.len()
}

/// Alternative solution: `len[i]` is the length of the longest course starting at topic `i`.
///
/// `Θ(n^2)` time, `Θ(n)` extra space.
pub fn longest_course_quadratic(topics: &[(i32, i32)]) -> usize {
    let d = sorted_difficulties(topics);
    let n = d.len();
    let mut len = vec![1; n];
    let mut best = 0;

    for i in (0..n).rev() {
        for j in i + 1..n {
            if d[i] < d[j] {
                len[i] = len[i].max(len[j] + 1);
            }
        }
        best = best.max(len[i]);
    }

    best
}
