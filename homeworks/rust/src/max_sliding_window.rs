use std::collections::VecDeque;

pub fn max_sliding_window(arr: Vec<i32>, k: i32) -> Vec<i32> {
    let mut queue = VecDeque::new();
    let mut res = Vec::with_capacity(arr.len() - k as usize + 1);
    res.resize(arr.len() - k as usize + 1, 0);

    for i in 0..arr.len() {
        while let Some(&p) = queue.back() {
            if arr[i] >= arr[p as usize] {
                queue.pop_back();
            } else {
                break;
            }
        }
        queue.push_back(i as usize);

        let index = i as i32 + 1 - k;
        if index < 0 {
            continue;
        }

        // Here only after the first window
        assert!(!queue.is_empty());
        res[index as usize] = arr[*unsafe { queue.front().unwrap_unchecked() }];

        if *unsafe { queue.front().unwrap_unchecked() } <= index as usize {
            queue.pop_front();
        }
    }

    res 
}

#[test]
fn test_0() {
    println!("{:?}", max_sliding_window([1, -1].into(), 1));
}

#[test]
fn test_1() {
    println!("{:?}", max_sliding_window([1,3,-1,-3,5,3,6,7].into(), 3));
}

#[test]
fn test_2() {
    println!("{:?}", max_sliding_window([1].into(), 1));
}