def main():
    with open("day4/input.txt") as fp:
        input_ = fp.read()
        lines = input_.split("\n")
    part1(lines)
    part2(lines)


def part2(lines: list[str]):
    barcode = "".join(lines)
    n = 1
    while n <= len(barcode):
        if can_make_barcode_with_n_colors(barcode, n):
            print(n)
            break
        n += 1


def part1(lines: list[str]):
    shortest_instructions = []
    for l in lines:
        n = 1
        while n <= len(l):
            if can_make_barcode_with_n_colors(l, n):
                shortest_instructions.append(n)
                break
            n += 1

    print(sum(shortest_instructions))


def can_make_barcode_with_n_colors(barcode: str, n: int):
    position_map = {}
    for idx, c in enumerate(barcode):
        if c == "?":
            continue

        pos = idx % n
        if pos in position_map and position_map[pos] != c:
            return False

        position_map[pos] = c

    return True


def wildcard_compare(wildcard: str, s: str):
    for idx, _ in enumerate(s):
        if wildcard[idx] != "?" and wildcard[idx] != s[idx]:
            return False
    return True


def is_repeating(full: str, sub: str):
    if not full:
        return True

    if len(full) <= len(sub) and wildcard_compare(sub[: len(full)], full):
        return True

    if sub == full[: len(sub)]:
        return is_repeating(full[len(sub) :], sub)

    return False


if __name__ == "__main__":
    main()
