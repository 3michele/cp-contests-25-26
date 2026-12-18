/// Returns the leaders of `a`, in their original order.
///
/// Complexity: `O(n)` time, `O(1)` extra space besides the output.
pub fn leaders_array(a: &[i32]) -> Vec<i32> {
    let mut leaders = Vec::new();
    let mut max = i32::MIN;

    for i in (0..a.len()).rev() {
        if a[i] >= max {
            max = a[i];
            leaders.push(a[i]);
        }
    }

    leaders.reverse();
    leaders
}
