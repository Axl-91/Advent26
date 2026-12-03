def main():
    ids = []
    ids_freq = {}
    with open("input", "r", encoding="utf-8") as file:
        for line in file:
            id_num = int(line.strip())
            if id_num not in ids:
                ids.append(id_num)
                ids_freq[id_num] = 1
            else:
                ids_freq[id_num] += 1

    ids_sorted = sorted(set(ids), key=lambda a: -ids_freq[a])
    result = int(ids_sorted[0]) * int(ids_sorted[1]) * int(ids_sorted[2])

    print(result)
    return result


if __name__ == "__main__":
    main()
