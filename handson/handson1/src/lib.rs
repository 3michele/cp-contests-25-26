pub struct Node {
    key: u32,
    id_left: Option<usize>,
    id_right: Option<usize>,
}

impl Node {
    fn new(key: u32) -> Self {
        Self {
            key,
            id_left: None,
            id_right: None,
        }
    }
}

/// Non-empty binary tree, stored as an array of nodes; the root has id 0.
pub struct Tree {
    nodes: Vec<Node>,
}

impl Tree {
    /// Creates a tree containing only the root, with the given key.
    pub fn with_root(key: u32) -> Self {
        Self {
            nodes: vec![Node::new(key)],
        }
    }

    /// Adds a left or right child to the node `parent_id` and returns the id of the new node.
    ///
    /// Panics if `parent_id` does not exist or already has that child.
    pub fn add_node(&mut self, parent_id: usize, key: u32, is_left: bool) -> usize {
        assert!(
            parent_id < self.nodes.len(),
            "Parent node id does not exist"
        );
        if is_left {
            assert!(
                self.nodes[parent_id].id_left.is_none(),
                "Parent node has the left child already set"
            );
        } else {
            assert!(
                self.nodes[parent_id].id_right.is_none(),
                "Parent node has the right child already set"
            );
        }

        let child_id = self.nodes.len();
        self.nodes.push(Node::new(key));
        if is_left {
            self.nodes[parent_id].id_left = Some(child_id);
        } else {
            self.nodes[parent_id].id_right = Some(child_id);
        }

        child_id
    }

    /// Returns the sum of all the keys.
    pub fn sum(&self) -> u32 {
        self.rec_sum(Some(0))
    }

    fn rec_sum(&self, index: Option<usize>) -> u32 {
        let Some(i) = index else {
            return 0;
        };
        let node = &self.nodes[i];
        node.key + self.rec_sum(node.id_left) + self.rec_sum(node.id_right)
    }

    /// Problem 1.
    ///
    /// `Θ(n)` time, `Θ(h)` stack space.
    pub fn is_bst(&self) -> bool {
        let (ok, _) = self.check_bst_rec(Some(0));
        ok
    }

    /// Returns whether the subtree is a BST, and its minimum and maximum key
    /// (`None` for an empty subtree).
    fn check_bst_rec(&self, index: Option<usize>) -> (bool, Option<(u32, u32)>) {
        let Some(i) = index else {
            return (true, None);
        };
        let node = &self.nodes[i];

        let (left_ok, left_range) = self.check_bst_rec(node.id_left);
        let (right_ok, right_range) = self.check_bst_rec(node.id_right);

        let mut ok = left_ok && right_ok;
        let mut min = node.key;
        let mut max = node.key;

        if let Some((left_min, left_max)) = left_range {
            if left_max >= node.key {
                ok = false;
            }
            min = min.min(left_min);
            max = max.max(left_max);
        }
        if let Some((right_min, right_max)) = right_range {
            if right_min <= node.key {
                ok = false;
            }
            min = min.min(right_min);
            max = max.max(right_max);
        }

        (ok, Some((min, max)))
    }

    /// Problem 1, second solution: every node narrows the interval of keys allowed below it.
    ///
    /// `O(n)` time, `O(h)` stack space.
    pub fn is_bst_by_interval(&self) -> bool {
        self.check_interval_rec(Some(0), None, None)
    }

    /// `low` and `high` are exclusive bounds; `None` means unbounded.
    fn check_interval_rec(
        &self,
        index: Option<usize>,
        low: Option<u32>,
        high: Option<u32>,
    ) -> bool {
        let Some(i) = index else {
            return true;
        };
        let node = &self.nodes[i];

        if let Some(low) = low {
            if node.key <= low {
                return false;
            }
        }
        if let Some(high) = high {
            if node.key >= high {
                return false;
            }
        }

        self.check_interval_rec(node.id_left, low, Some(node.key))
            && self.check_interval_rec(node.id_right, Some(node.key), high)
    }

    /// Problem 2.
    ///
    /// `Θ(n)` time, `Θ(h)` stack space.
    pub fn max_path_sum(&self) -> Option<u64> {
        let (best, _) = self.max_path_sum_rec(0);
        best
    }

    /// Returns the best leaf-to-leaf path inside the subtree, if any, and the best path from its
    /// root down to a leaf.
    fn max_path_sum_rec(&self, index: usize) -> (Option<u64>, u64) {
        let node = &self.nodes[index];
        let key = node.key as u64;

        match (node.id_left, node.id_right) {
            (None, None) => (None, key),
            // A node with one child is not a leaf, so the path has to go on into the child
            (Some(child), None) | (None, Some(child)) => {
                let (best, down) = self.max_path_sum_rec(child);
                (best, key + down)
            }
            (Some(left), Some(right)) => {
                let (left_best, left_down) = self.max_path_sum_rec(left);
                let (right_best, right_down) = self.max_path_sum_rec(right);

                let mut best = left_down + key + right_down;
                if let Some(path) = left_best {
                    best = best.max(path);
                }
                if let Some(path) = right_best {
                    best = best.max(path);
                }

                (Some(best), key + left_down.max(right_down))
            }
        }
    }
}
