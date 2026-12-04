def main():
    grid = []
    with open("day3/sample.txt") as fp:
        content = fp.read()
        lines = content.split("\n")
    for l in lines:
        if not l:
            continue
        line = []
        for char in l:
            line.append(char)
        grid.append(line)

    part1(grid)
    part2(grid)


def is_square(grid: list[list[str]], top_left_row, top_left_col, spacing):
    square_coords = [
        (top_left_row, top_left_col + spacing),
        (top_left_row + spacing, top_left_col),
        (top_left_row + spacing, top_left_col + spacing),
    ]
    for row, col in square_coords:
        if row >= len(grid) or col >= len(grid[0]) or grid[row][col] != "#":
            return False
    return True


def square_count(grid: list[list[str]], row: int, col: int):
    spacing = []
    for i in range(col + 1, len(grid[0])):
        if grid[row][i] == "#":
            spacing.append(i - col)

    count = 0
    for s in spacing:
        if is_square(grid, row, col, s):
            count += 1
    return count


def part1(grid: list[list[str]]):
    squares = 0
    for row in range(len(grid)):
        for col in range(len(grid[0])):
            if grid[row][col] == "#":
                squares += square_count(grid, row, col)
    print(squares)


def find_edge_candidates(grid: list[list[str]], anchor_row: int, anchor_col: int):
    candidates = []
    for row in range(anchor_row, len(grid)):
        for col in range(anchor_col, len(grid[0])):
            if (row > anchor_row or col > anchor_col) and grid[row][col] == "#":
                candidates.append((row, col))
    return candidates


def is_valid_rotated_square(
    grid: list[list[str]],
    anchor_row: int,
    anchor_col: int,
    candidate_row: int,
    candidate_col: int,
):
    pass


def part2(grid: list[list[str]]):
    squares = 0
    for row in range(len(grid)):
        for col in range(len(grid[0])):
            if grid[row][col] == "#":
                # find edge candidates
                candiates = find_edge_candidates(grid, row, col)
                print(candiates)
                # for each edge candidate, check  if it forms a valid square
                # increment counts for each valid square from edge candidate
                pass
            pass
    pass


if __name__ == "__main__":
    main()
