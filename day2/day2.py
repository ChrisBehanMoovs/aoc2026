from collections import Counter


def main():
    with open("input.txt") as fp:
        program = fp.readline().strip()
    part1(program=program)
    part2(program=program)
    harry_style(program=program)


def distance(from_: str, to: str):
    distance_map = {
        "r": {"o": 1, "y": 2, "g": 3, "b": 4, "v": 5, "r": 6},
        "o": {"y": 1, "g": 2, "b": 3, "v": 4, "r": 5, "o": 6},
        "y": {"g": 1, "b": 2, "v": 3, "r": 4, "o": 5, "y": 6},
        "g": {"b": 1, "v": 2, "r": 3, "o": 4, "y": 5, "g": 6},
        "b": {"v": 1, "r": 2, "o": 3, "y": 4, "g": 5, "b": 6},
        "v": {"r": 1, "o": 2, "y": 3, "g": 4, "b": 5, "v": 6},
    }
    return distance_map[from_][to]


def program_distance(start: str, program: str):
    point = start
    total = 0
    for c in program:
        total += distance(point, c)
        point = c
    print(total)


def part1(program: str):
    program_distance("r", program)


def part2(program: str):
    waypoint_counts = Counter(program)
    rearranged_program = (
        "r" * waypoint_counts["r"]
        + "v" * waypoint_counts["v"]
        + "b" * waypoint_counts["b"]
        + "g" * waypoint_counts["g"]
        + "y" * waypoint_counts["y"]
        + "o" * waypoint_counts["o"]
    )
    program_distance("r", rearranged_program)


def harry_style(program: str):
    unique_chars = Counter(program)
    ans = (6 * len(program)) - (len(unique_chars))
    print(ans)


if __name__ == "__main__":
    main()
