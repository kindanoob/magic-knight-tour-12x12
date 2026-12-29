# Checks a closed 12x12 knight's tour in which all rows, columns and both diagonals equal 870.
# Run:  python check.py              (checks tour.txt)
#       python check.py found.txt    (checks another file)
# It prints CORRECT only if every test passes. Otherwise it stops with WRONG and the reason.
import sys

name = sys.argv[1] if len(sys.argv) > 1 else "tour.txt"
print("Checking", name)
try:
    grid = [[int(x) for x in line.split()] for line in open(name, encoding="utf-8-sig") if line.strip()]
except (OSError, ValueError) as error:                           # no such file, or something that is not a number
    sys.exit(f"WRONG: {error}")

n = range(12)
if len(grid) != 12 or any(len(row) != 12 for row in grid):
    sys.exit("WRONG: the board is not 12x12")
if sorted(x for row in grid for x in row) != list(range(1, 145)):
    sys.exit("WRONG: not every number from 1 to 144 is there")

where = {grid[r][c]: (r, c) for r in n for c in n}               # where each number stands
for k in range(1, 145):
    (r1, c1), (r2, c2) = where[k], where[k % 144 + 1]            # k and the next number; after 144 comes 1
    if {abs(r1 - r2), abs(c1 - c2)} != {1, 2}:
        sys.exit(f"WRONG: no knight's move after {k}")

rows = [sum(grid[r]) for r in n]
columns = [sum(grid[r][c] for r in n) for c in n]
diagonals = [sum(grid[i][i] for i in n), sum(grid[i][11 - i] for i in n)]
print("rows     ", rows)
print("columns  ", columns)
print("diagonals", diagonals)
if set(rows + columns + diagonals) != {870}:
    sys.exit("WRONG: not every sum is 870")
print("CORRECT")
