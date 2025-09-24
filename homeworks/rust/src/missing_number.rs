pub fn missing_number(arr: Vec<i32>) -> i32 {
    let sum = ((arr.len() * (arr.len() + 1)) >> 1) as i32;
    sum - arr.iter().sum::<i32>()
}