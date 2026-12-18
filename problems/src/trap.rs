/// Returns the units of rain water trapped between bars of the given heights.
///
/// Complexity: `O(n)` time, `O(n)` extra space.
pub fn trap(heights: &[i32]) -> i32 {
    let n = heights.len();
    if n == 0 {
        return 0;
    }

    let mut right_max = vec![0; n];
    right_max[n - 1] = heights[n - 1];
    for i in (0..n - 1).rev() {
        right_max[i] = heights[i].max(right_max[i + 1]);
    }

    let mut left_max = i32::MIN;
    let mut water = 0;
    for i in 0..n {
        left_max = left_max.max(heights[i]);
        let level = left_max.min(right_max[i]);
        water += level - heights[i];
    }

    water
}
