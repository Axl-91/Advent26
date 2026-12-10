use std::fs::read_to_string;

fn get_min_instr(barcode: &str) -> usize {
    let bytes = barcode.as_bytes();

    for window in 1..=bytes.len() {
        let mut pattern = vec![None; window];
        let mut compatible = true;

        for (index, &color) in bytes.iter().enumerate() {
            if color == b'?' {
                continue;
            }
            let pattern_pos = index % window;

            match pattern[pattern_pos] {
                None => pattern[pattern_pos] = Some(color),
                Some(existing_color) if existing_color == color => {}
                Some(_) => {
                    compatible = false;
                    break;
                }
            }
        }
        if compatible {
            return window;
        }
    }
    0
}

fn get_total_amount_instr(barcodes: Vec<&str>) -> usize {
    let mut total_instructions = 0;

    for i in 0..barcodes.len() {
        let min_instructions = get_min_instr(barcodes[i]);
        total_instructions += min_instructions;
    }
    return total_instructions;
}

fn main() {
    let input_data = read_to_string("input").expect("Failure at read");

    let barcodes: Vec<&str> = input_data.lines().collect();
    let barcode_integrade = barcodes.join("");

    let part1_result = get_total_amount_instr(barcodes);
    let part2_result = get_total_amount_instr(vec![&barcode_integrade]);

    println!("Part1: {:?}", part1_result);
    println!("Part2: {:?}", part2_result);
}
