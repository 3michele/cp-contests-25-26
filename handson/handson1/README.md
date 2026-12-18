# Handson 1

Statement: [Handson 1](https://pages.di.unipi.it/rossano/blog/2024/handson12425/) on the course page. 

On a binary tree stored as an array of nodes (`Tree` in [`src/lib.rs`](src/lib.rs)):

1. `is_bst` checks whether the tree is a BST with distinct keys. `is_bst_by_interval` is a second solution.
2. `max_path_sum` returns the maximum sum of a path between two leaves, or `None` if there are fewer than two.

All of them take `O(n)` time and `O(h)` stack space, where `h` is the height of the tree. The detailed explanations 
are in the [report](handson1.pdf).
