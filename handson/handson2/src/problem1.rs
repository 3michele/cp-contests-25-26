/// Segment tree in which the maximum stored in a node also acts as a lazy cap on its subtree.
///
/// `Θ(n)` time to build, `O(log n)` time per operation.
pub struct ChminTree {
    n: usize,
    max: Vec<i32>,
}

impl ChminTree {
    /// Builds the tree on a non-empty array.
    pub fn new(a: &[i32]) -> Self {
        assert!(!a.is_empty(), "the array must not be empty");
        let size = a.len().next_power_of_two();
        let mut max = vec![i32::MIN; 2 * size];

        for k in 0..a.len() {
            max[size + k] = a[k];
        }
        for v in (1..size).rev() {
            max[v] = max[2 * v].max(max[2 * v + 1]);
        }

        Self { n: a.len(), max }
    }

    /// Sets `A[k] = min(A[k], t)` for every `k` in `[i, j]`.
    pub fn update(&mut self, i: usize, j: usize, t: i32) {
        assert!(i <= j && j < self.n, "invalid range");
        let last = self.max.len() / 2 - 1;
        self.update_rec(1, 0, last, i, j, t);
    }

    /// `v` is the current node, `[l, r]` its segment.
    fn update_rec(&mut self, v: usize, l: usize, r: usize, i: usize, j: usize, t: i32) {
        if r < i || j < l || self.max[v] <= t {
            return;
        }
        if i <= l && r <= j {
            self.max[v] = t;
            return;
        }

        let mid = (l + r) / 2;
        self.update_rec(2 * v, l, mid, i, j, t);
        self.update_rec(2 * v + 1, mid + 1, r, i, j, t);
        // Taking the min keeps the cap already stored in v
        let children_max = self.max[2 * v].max(self.max[2 * v + 1]);
        self.max[v] = self.max[v].min(children_max);
    }

    /// Returns the maximum of `A[k]` for `k` in `[i, j]`.
    pub fn max(&self, i: usize, j: usize) -> i32 {
        assert!(i <= j && j < self.n, "invalid range");
        let last = self.max.len() / 2 - 1;
        self.max_rec(1, 0, last, i, j)
    }

    fn max_rec(&self, v: usize, l: usize, r: usize, i: usize, j: usize) -> i32 {
        if r < i || j < l {
            return i32::MIN;
        }
        if i <= l && r <= j {
            return self.max[v];
        }

        let mid = (l + r) / 2;
        let left = self.max_rec(2 * v, l, mid, i, j);
        let right = self.max_rec(2 * v + 1, mid + 1, r, i, j);
        // The cap stored in v applies to both children
        left.max(right).min(self.max[v])
    }
}
