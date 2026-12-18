//! Problem 1: holiday planning.

/// Returns the maximum number of attractions that can be visited in at most `d` days.
///
/// `attractions[i][t]` is the number of attractions visited in city `i` on the `t`-th day spent
/// there; all the rows have length `d`.
///
/// `Θ(n d^2)` time, `Θ(d)` extra space.
pub fn max_attractions(attractions: &[Vec<u32>]) -> u64 {
    if attractions.is_empty() {
        return 0;
    }
    let days = attractions[0].len();

    let mut best = vec![0u64; days + 1];
    let mut prefix = vec![0u64; days + 1];

    for city in attractions {
        for t in 0..days {
            prefix[t + 1] = prefix[t] + city[t] as u64;
        }

        for j in (1..=days).rev() {
            for k in 1..=j {
                best[j] = best[j].max(best[j - k] + prefix[k]);
            }
        }
    }

    best[days]
}
