#[inline]
fn max_int(a: i32, b: i32) -> i32 {
    if a > b { a } else { b }
}

// O(n)
// pub fn max_sub_array(arr: Vec<i32>) -> i32 {
//     let mut now = arr[0];
//     let mut max = arr[0];

//     for i in 1..arr.len() {
//         now = max_int(arr[i], now + arr[i]);
//         if now > max {
//             max = now; 
//         }
//     }

//     max
// }


// O(n*logn)
pub fn max_sub_array(arr: Vec<i32>) -> i32 {
    compute(&arr, 0, arr.len()-1)
}

pub fn compute(arr: &[i32], i: usize, j: usize) -> i32 {
    if i == j {
        return arr[i];
    }
    
    let p = (i + j) / 2; 
    let left = compute(arr, i, p);
    let right = compute(arr, p+1, j);

    let mut sum_left = arr[p];
    let mut max_left = arr[p];
    for i in (i..p).rev() {
        sum_left += arr[i];
        if sum_left > max_left {
            max_left = sum_left; 
        }
    }

    let mut sum_right = arr[p+1]; 
    let mut max_right = arr[p+1];
    for i in p+2..=j {
        sum_right += arr[i];
        if sum_right > max_right {
            max_right = sum_right;
        }
    }

    max_int(max_left + max_right, max_int(left, right))
}