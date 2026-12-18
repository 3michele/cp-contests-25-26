# Handson 2

Statement: [Handson 2](https://pages.di.unipi.it/rossano/blog/2024/handson2) on the course page.

1. [`src/problem1.rs`](src/problem1.rs): range updates `A[k] = min(A[k], t)` and range maximum queries.
   `ChminTree`, `O(log n)` time per operation.
2. [`src/problem2.rs`](src/problem2.rs): is there a position in `[i, j]` covered by exactly `k` segments?
   `PositionLists`, `O(log n)` time per query; `SetTree` is the alternative.

The detailed explanations are in the [report](handson2.pdf).
