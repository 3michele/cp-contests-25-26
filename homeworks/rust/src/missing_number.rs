pub fn missing_number(arr: Vec<i32>) -> i32 {
    let sum = ((arr.len() * (arr.len() + 1)) >> 1) as i32;
    sum - arr.iter().sum::<i32>()
}

/*
    We are using the XOR logical operator; in particular we are exploiting the following two features: 
        - a XOR 0 = a; 
        - a XOR a = 0; 
    O(n) time and O(1) space. 
*/
pub fn missing_number_xor(arr: Vec<i32>) -> i32 {
    let mut now = 0;
    for x in &arr {
        now ^= *x; 
    }

    for i in 0..=arr.len() {
        now ^= i as i32;
    }

    return now;
}

#[test]
fn test() {
    let a1 = [3, 0, 1];
    assert_eq!(missing_number_xor(a1.to_vec()), 2);

    let a2 = [0, 1];
    assert_eq!(missing_number_xor(a2.to_vec()), 2);

    let a3 = [9,6,4,2,3,5,7,0,1];
    assert_eq!(missing_number_xor(a3.to_vec()), 8);
}