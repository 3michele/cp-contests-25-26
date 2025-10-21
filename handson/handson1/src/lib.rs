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

// Binary tree, stored as an array
pub struct Tree {
    nodes: Vec<Node>,
}

impl Tree {
    pub fn with_root(key: u32) -> Self {
        Self {
            nodes: vec![Node::new(key)],
        }
    }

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
        let node = Node::new(key);
        self.nodes.push(node);
        if is_left {
            self.nodes[parent_id].id_left = Some(child_id);
        } else {
            self.nodes[parent_id].id_right = Some(child_id);
        }

        child_id
    }

    pub fn sum(&self) -> u32 {
        self.rec_sum(Some(0))
    }

    fn rec_sum(&self, index: Option<usize>) -> u32 {
        match index {
            Some(i) => {
                assert!(i < self.nodes.len(), "Node id is out of range");
                let node = &self.nodes[i];

                let sum_left = self.rec_sum(node.id_left);
                let sum_right = self.rec_sum(node.id_right);
                node.key + sum_left + sum_right
            }
            None => 0,
        }
    }

    /// API. 
    pub fn check_bst(&self) -> bool {
        self.check_bst_rec_1(Some(0)).0
        // self.check_bst_rec_2(Some(0), u32::MIN, u32::MAX)
    }

    /// Solution 1, assuming no duplicates.
    fn check_bst_rec_1(&self, index: Option<usize>) -> (bool, u32, u32) {
        match index {
            Some(i) => {
                assert!(i < self.nodes.len(), "Node id is out of range");
                let node = &self.nodes[i];

                let (check_l, min_l, max_l) = self.check_bst_rec_1(node.id_left);
                let (check_r, min_r, max_r) = self.check_bst_rec_1(node.id_right);

                let check = check_l && check_r && max_l < node.key && node.key < min_r;

                let min = std::cmp::min(min_l, std::cmp::min(min_r, node.key));
                let max = std::cmp::max(max_l, std::cmp::max(max_r, node.key));

                (check, min, max)
            }
            None => (true, u32::MAX, u32::MIN),
        }
    }

    /// Solution 2, assuming no duplicates.
    fn _check_bst_rec_2(&self, index: Option<usize>, min: u32, max: u32) -> bool {
        match index {
            Some(i) => {
                assert!(i < self.nodes.len(), "Node id is out of range");
                let node = &self.nodes[i];

                if node.key <= min || node.key >= max {
                    return false;
                }

                let check_l = self._check_bst_rec_2(node.id_left, min, node.key);
                let check_r = self._check_bst_rec_2(node.id_right, node.key, max);

                check_l && check_r
            }
            None => true,
        }
    }

    pub fn max_path_sum(&self) -> u32 {
        if self.nodes.is_empty() {
            return 0;
        }
        self.max_path_sum_rec(0).0
    }

    fn max_path_sum_rec(&self, index: usize) -> (u32, u32) {
        assert!(index < self.nodes.len(), "Node id is out of range");

        let node = &self.nodes[index];

        if let (Some(left), Some(right)) = (node.id_left, node.id_right) {
            let (max_l, line_l) = self.max_path_sum_rec(left);
            let (max_r, line_r) = self.max_path_sum_rec(right);

            (
                std::cmp::max(node.key + line_l + line_r, std::cmp::max(max_l, max_r)),
                node.key + std::cmp::max(line_l, line_r),
            )
        } else if let Some(left) = node.id_left {
            let (max, line) = self.max_path_sum_rec(left);

            (max, node.key + line)
        } else if let Some(right) = node.id_right {
            let (max, line) = self.max_path_sum_rec(right);

            (max, node.key + line)
        } else {
            // Node is a leaf.
            (u32::MIN, node.key)
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn test_sum() {
        let mut tree = Tree::with_root(10);

        assert_eq!(tree.sum(), 10);

        tree.add_node(0, 5, true); // id 1
        tree.add_node(0, 22, false); // id 2

        assert_eq!(tree.sum(), 37);

        tree.add_node(1, 7, false); // id 3
        tree.add_node(2, 20, true); // id 4

        assert_eq!(tree.sum(), 64);
    }

    #[test]
    fn test_1() {
        let mut t = Tree::with_root(5);
        t.add_node(0, 3, true);
        t.add_node(0, 8, false);
        assert!(t.check_bst());
        assert_eq!(t.sum(), 16);
    }

    #[test]
    fn test_2() {
        let mut t = Tree::with_root(10);
        let l = t.add_node(0, 5, true);
        let r = t.add_node(0, 20, false);
        t.add_node(l, 3, true);
        t.add_node(l, 7, false);
        t.add_node(r, 15, true);
        t.add_node(r, 30, false);
        assert!(t.check_bst());
        assert_eq!(t.sum(), 90);
    }

    #[test]
    fn test_3() {
        let mut t = Tree::with_root(10);
        let l = t.add_node(0, 15, true);
        t.add_node(l, 5, true);
        assert!(!t.check_bst());
    }

    #[test]
    fn test_4() {
        let mut t = Tree::with_root(1);
        t.add_node(0, 2, true);
        t.add_node(0, 3, false);
        assert_eq!(t.sum(), 6);
        assert!(!t.check_bst());
    }

    #[test]
    fn test_5() {
        let mut t = Tree::with_root(4);
        let l = t.add_node(0, 2, true);
        let r = t.add_node(0, 6, false);
        t.add_node(l, 1, true);
        t.add_node(l, 3, false);
        t.add_node(r, 5, true);
        t.add_node(r, 7, false);
        assert!(t.check_bst());
        assert_eq!(t.sum(), 28);
    }

    #[test]
    fn test_6() {
        let mut t = Tree::with_root(8);
        let l = t.add_node(0, 4, true);
        let r = t.add_node(0, 10, false);
        t.add_node(l, 2, true);
        t.add_node(l, 6, false);
        t.add_node(r, 9, true);
        t.add_node(r, 12, false);
        assert_eq!(t.max_path_sum(), 40);
    }

    #[test]
    fn test_7() {
        let mut t = Tree::with_root(10);
        let l = t.add_node(0, 5, true);
        t.add_node(l, 2, true);
        t.add_node(0, 15, false);
        assert_eq!(t.max_path_sum(), 32);
    }

    #[test]
    fn test_8() {
        let mut t = Tree::with_root(50);
        t.add_node(0, 25, true);
        t.add_node(0, 75, false);
        assert!(t.check_bst());
        assert_eq!(t.max_path_sum(), 150);
    }

    #[test]
    fn test_9() {
        let mut t = Tree::with_root(10);
        let l = t.add_node(0, 5, true);
        let r = t.add_node(0, 15, false);
        t.add_node(l, 1, true);
        t.add_node(l, 8, false);
        t.add_node(r, 12, true);
        t.add_node(r, 20, false);
        assert_eq!(t.max_path_sum(), 58);
    }

    #[test]
    fn test_10() {
        let mut t = Tree::with_root(5);
        let l = t.add_node(0, 3, true);
        let r = t.add_node(0, 8, false);
        t.add_node(l, 1, true);
        t.add_node(l, 4, false);
        t.add_node(r, 6, true);
        t.add_node(r, 9, false);
        // leaf = 4 -> 3 -> 5 -> 8 -> 9 = leaf
        assert_eq!(t.max_path_sum(), 29);
    }
}

