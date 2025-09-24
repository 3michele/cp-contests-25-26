#[inline]
fn min(a: i32, b: i32) -> i32 {
    if a < b { a } else { b }
}

pub fn trap(arr: Vec<i32>) -> i32 {
    let mut dp_left = Vec::with_capacity(arr.len());
    dp_left.resize(arr.len(), 0);
    let mut dp_right = Vec::with_capacity(arr.len());
    dp_right.resize(arr.len(), 0);

    // Init dp_left[]
    let mut max_l = arr[0]; 
    dp_left[0] = -1;
    for i in 1..arr.len() {
        dp_left[i] = max_l; 
        if arr[i] > max_l {
            max_l = arr[i];
        }
    }

    // Init dp_right[]
    let mut max_r = arr[arr.len()-1]; 
    dp_right[arr.len()-1] = -1; 
    for i in (0..arr.len()-1).rev() {
        dp_right[i] = max_r; 
        if arr[i] > max_r {
            max_r = arr[i];
        }
    }

    // Compute 
    let mut res = 0;
    for i in 1..(arr.len()-1) {
        if arr[i] >= dp_left[i] || arr[i] >= dp_right[i] {
            continue;
        }

        res += min(dp_left[i], dp_right[i]) - arr[i];
    }

    res 
}

#[test]
fn test_0() {
    println!("{}", trap([4,2,0,3,2,5].into()));
}