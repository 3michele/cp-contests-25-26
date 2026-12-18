use std::collections::HashSet;

/// Returns, for each position in `0..n`, the number of segments `(l, r)` covering it.
///
/// `Θ(n + m)` time, where `m` is the number of segments.
pub fn coverage(n: usize, segments: &[(usize, usize)]) -> Vec<usize> {
    let mut starts = vec![0; n];
    let mut ends = vec![0; n];
    for &(l, r) in segments {
        assert!(l <= r && r < n, "invalid segment");
        starts[l] += 1;
        ends[r] += 1;
    }

    let mut freq = vec![0; n];
    let mut active = 0;
    for p in 0..n {
        active += starts[p];
        freq[p] = active;
        active -= ends[p];
    }
    freq
}

/// For each value, the sorted list of the positions where it occurs.
///
/// `Θ(n)` time and space to build, `O(log n)` time per query.
pub struct PositionLists {
    positions: Vec<Vec<usize>>,
}

impl PositionLists {
    pub fn new(freq: &[usize]) -> Self {
        let max_value = freq.iter().copied().max().unwrap_or(0);
        let mut positions = vec![Vec::new(); max_value + 1];
        for p in 0..freq.len() {
            positions[freq[p]].push(p);
        }
        Self { positions }
    }

    /// Checks if the value `k` occur in `[i, j]`.
    pub fn is_there(&self, i: usize, j: usize, k: usize) -> bool {
        if k >= self.positions.len() {
            return false;
        }
        let list = &self.positions[k];

        // First position >= i
        let mut lo = 0;
        let mut hi = list.len();
        while lo < hi {
            let mid = (lo + hi) / 2;
            if list[mid] < i {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }

        lo < list.len() && list[lo] <= j
    }
}

/// Alternative solution: a segment tree with the set of the values of its segment in each node.
///
/// `O(n log n)` expected time and space to build, `O(log n)` expected time per query.
pub struct SetTree {
    size: usize,
    sets: Vec<HashSet<usize>>,
}

impl SetTree {
    pub fn new(freq: &[usize]) -> Self {
        let size = freq.len().next_power_of_two();
        let mut sets = vec![HashSet::new(); 2 * size];

        for p in 0..freq.len() {
            sets[size + p].insert(freq[p]);
        }
        for v in (1..size).rev() {
            sets[v] = &sets[2 * v] | &sets[2 * v + 1];
        }

        Self { size, sets }
    }

    /// Does the value `k` occur in `[i, j]`?
    pub fn is_there(&self, i: usize, j: usize, k: usize) -> bool {
        self.is_there_rec(1, 0, self.size - 1, i, j, k)
    }

    fn is_there_rec(&self, v: usize, l: usize, r: usize, i: usize, j: usize, k: usize) -> bool {
        if r < i || j < l {
            return false;
        }
        if i <= l && r <= j {
            return self.sets[v].contains(&k);
        }

        let mid = (l + r) / 2;
        self.is_there_rec(2 * v, l, mid, i, j, k)
            || self.is_there_rec(2 * v + 1, mid + 1, r, i, j, k)
    }
}
