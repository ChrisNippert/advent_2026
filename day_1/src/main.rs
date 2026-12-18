use std::collections::HashMap;
use std::fs::File;
use std::io::{self, BufRead};
use std::path::Path;

fn main() {
    // File hosts.txt must exist in the current path
    if let Ok(lines) = read_lines("/dev/stdin") {
        let mut ids = HashMap::new();

        // Consumes the iterator, returns an (Optional) String
        for line in lines.map_while(Result::ok) {
            // println!("{}", line);
            let e = ids.entry(line);
            e.and_modify(|i| *i += 1).or_insert(1);
        }

        let mut vals: Vec<_> = ids.iter().collect();
        vals.sort_by(|a, b| b.1.cmp(a.1));
        // println!(
            // "{}:{} {}:{} {}:{}",
            // vals[0].0, vals[0].1, vals[1].0, vals[1].1, vals[2].0, vals[2].1
        // );

        let res: i32 = vals[0].0.parse::<i32>().unwrap()
            * vals[1].0.parse::<i32>().unwrap()
            * vals[2].0.parse::<i32>().unwrap();
        println!("{}", res);
    }
}

// The output is wrapped in a Result to allow matching on errors.
// Returns an Iterator to the Reader of the lines of the file.
fn read_lines<P>(filename: P) -> io::Result<io::Lines<io::BufReader<File>>>
where
    P: AsRef<Path>,
{
    let file = File::open(filename)?;
    Ok(io::BufReader::new(file).lines())
}
