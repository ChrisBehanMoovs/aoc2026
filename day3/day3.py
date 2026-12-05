def main():
    grid = []
    with open("day3/input.txt") as fp:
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
        for col in range(anchor_col + 1, len(grid[0])):
            if grid[row][col] == "#":
                candidates.append((row, col))
    return candidates


def is_corner(grid: list[list[str]], r, c):
    if 0 <= r < len(grid) and 0 <= c < len(grid[0]) and grid[r][c] == "#":
        return True
    return False


def is_valid_rotated_square(
    grid: list[list[str]],
    anchor_row: int,
    anchor_col: int,
    candidate_row: int,
    candidate_col: int,
):
    delta_row, delta_col = (candidate_row - anchor_row), (candidate_col - anchor_col)
    potential_left = (anchor_row + delta_col), (anchor_col + (-delta_row))
    potential_bot = (candidate_row + delta_col), (candidate_col + (-delta_row))
    if is_corner(grid, potential_left[0], potential_left[1]) and is_corner(
        grid, potential_bot[0], potential_bot[1]
    ):
        return True


def part2(grid: list[list[str]]):
    squares = 0
    for row in range(len(grid)):
        for col in range(len(grid[0])):
            if grid[row][col] == "#":
                # find edge candidates
                candiates = find_edge_candidates(grid, row, col)
                for c in candiates:
                    # for each edge candidate, check  if it forms a valid square
                    # increment counts for each valid square from edge candidate
                    if is_valid_rotated_square(grid, row, col, c[0], c[1]):
                        squares += 1

    print(squares)


if __name__ == "__main__":
    main()
