pub fn leaders_array(a: Vec<i32>) -> Vec<i32> {
    let mut res = Vec::new();
    res.push(a[a.len()-1]);
    let mut max = res[0];

    for i in (0..(a.len()-1)).rev() {
        if a[i] >= max {
            max = a[i];
            res.push(a[i]);
        }
    }

    res.into_iter().rev().collect()
}

// #[test]
// fn test_1() {
//     println!("{:?}", leaders_array(&[16, 17, 4, 3, 5, 2]));
// }

// #[test]
// fn test_2() {
//     println!("{:?}", leaders_array(&[10, 4, 2, 4, 1]));
// }

// #[test]
// fn test_3() {
//     println!("{:?}", leaders_array(&[5, 10, 20, 40]));
// }

// #[test]
// fn test_4() {
//     println!("{:?}", leaders_array(&[30, 10, 10, 5]));
// }