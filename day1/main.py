import sys
from pathlib import Path
from functools import reduce


def main():
    ids = []
    ids_freq = {}

    if len(sys.argv) < 2:
        print("No file argument")
        return 1
    file_path = Path(sys.argv[1])
    if not file_path.exists():
        print("File doesn't exists")
        return 1
    with open(file_path, "r", encoding="utf-8") as file:
        for line in file:
            id_num = int(line.strip())
            if id_num not in ids:
                ids.append(id_num)
                ids_freq[id_num] = 1
            else:
                ids_freq[id_num] += 1

    ids_sorted = sorted(set(ids), key=lambda a: -ids_freq[a])

    if len(ids_sorted) <= 3:
        part1_result = part2_result = reduce(
            lambda a, b: int(a) * int(b), ids_sorted, 1
        )
    else:
        part1_result = int(ids_sorted[0]) * int(ids_sorted[1]) * int(ids_sorted[2])
        part2_result = int(ids_sorted[-1]) * int(ids_sorted[-2]) * int(ids_sorted[-3])

    print("Part1: " + str(part1_result))
    print("Part2: " + str(part2_result))
    return 0


if __name__ == "__main__":
    main()
