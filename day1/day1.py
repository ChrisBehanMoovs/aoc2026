from collections import defaultdict


def main():
    path = "input.txt"
    with open(path) as fp:
        lines = fp.readlines()
    ids = [int(line) for line in lines]
    part1_ans = part_1(ids)
    print(f"Part 1 ans: {part1_ans}")
    part2_ans = part_2(ids)
    print(f"Part 2 ans: {part2_ans}")


def top_n_counts(nums: list[int], n: int, largest=True):
    counts = defaultdict(int)
    for n_ in nums:
        counts[n_] += 1
    sorted_by_val = dict(
        sorted(
            counts.items(), key=lambda id_and_count: id_and_count[1], reverse=largest
        )
    )
    top_n = list(sorted_by_val.keys())[:n]
    result = 1
    for num in top_n:
        result *= num
    return result


def part_1(ids: list[int]) -> int:
    return top_n_counts(ids, 3, True)


def part_2(ids: list[int]) -> int:
    return top_n_counts(ids, 3, False)


if __name__ == "__main__":
    main()
