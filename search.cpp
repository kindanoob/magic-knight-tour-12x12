// Searches for a closed 12x12 knight's tour, numbered 1..144, in which every row,
// every column and both diagonals add up to 870.
//
// Build:  g++ -O3 -std=c++17 -o search search.cpp
// Run:    ./search            (stops at the first solution)
//         ./search 7 600      (random seed 7, give up after about 600 seconds)
//
// THE FAMILY OF TOURS
// The tour is made of 36 rectangles. Rectangle s (s = 1..36) has the corners
//     A = (r, c)    B = (r, c2)    C = (r2, c2)    D = (r2, c)
// and its corners carry the numbers
//     A = s,   B = 55-s,   C = 72+s,   D = 127-s     for s = 1..18   (first half)
//     A = s,   B = 91-s,   C = 72+s,   D = 163-s     for s = 19..36  (second half)
//
// Columns: A+D = B+C = 127 in the first half, 163 in the second half.
//   A column that meets 3 rectangles of each half has the sum 3*127 + 3*163 = 870.
// Rows: A+B = 55 or 91 (call it "low"), C+D = 199 or 235 ("high").
//   If a row meets x low and y high pairs of the first half, x+y = 3, and then
//   y low and x high pairs of the second half, its sum is 290*(x+y) = 870.
// So rows and columns only need counting. The diagonals are left to the search.
//
// THE SEARCH
// 1. Symmetric::build() builds tours in which every rectangle is centred on the board
//    (r2 = 11-r, c2 = 11-c). Their diagonals can never be 870: see HOW_IT_WAS_FOUND.md.
// 2. Walk::step() then removes a few rectangles at a time, lists the ways to put others in
//    their place, and picks one at random. The new rectangles need not be centred.
//    Every tour on the way has exact rows and columns; only the diagonals change.

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <random>
#include <vector>

const int N = 12, CELLS = 144, SUM = 870, STEPS = 36, HALF = 18;
enum { A, B, C, D };

std::mt19937_64 rng;
int randomBelow(int n) { return int(rng() % n); }   // 0..n-1; the % favours some values by a tiny amount, harmless here

int cell(int row, int col) { return row * N + col; }
int row(int x) { return x / N; }
int col(int x) { return x % N; }
int mirror(int x) { return cell(row(x), N - 1 - col(x)); }       // left-right
int flip(int x) { return cell(N - 1 - row(x), col(x)); }         // top-bottom

std::vector<int> moves[CELLS];   // knight's moves from each cell
bool knight(int x, int y) {
    int dr = std::abs(row(x) - row(y)), dc = std::abs(col(x) - col(y));
    return dr + dc == 3 && dr && dc;
}

bool reach[STEPS + 1][CELLS][CELLS];   // reach[n][x][y]: some walk of n knight's moves leads from x to y

// Number written on a corner of rectangle s.
int number(int s, int corner) {
    if (corner == A) return s;
    if (corner == C) return 72 + s;
    if (corner == B) return s <= HALF ? 55 - s : 91 - s;
    return s <= HALF ? 127 - s : 163 - s;
}

typedef std::array<int, 4> Rect;             // cells of the corners A, B, C, D
typedef std::array<Rect, STEPS + 1> Tour;    // rectangles 1..36 (0 is not used)

// Corners that carry neighbouring numbers must be a knight's move apart.
struct Link { int corner, step2, corner2; };
std::vector<Link> links[STEPS + 1];

// ---------------------------------------------------------------- symmetric tours
// Only A has to be chosen for each step; the other corners are its mirror images.
struct Symmetric {
    int a[STEPS + 1];
    bool used[CELLS];
    int rowCount[2][N / 2], colCount[2][N / 2], lowerCount[N / 2];
    long nodes, limit;

    bool place(int s, int x, int sign) {     // sign +1: put, -1: take away
        int half = s > HALF, r = std::min(row(x), N - 1 - row(x)), c = std::min(col(x), N - 1 - col(x));
        bool lower = row(x) >= N / 2;
        if (sign > 0) {
            if (used[x] || rowCount[half][r] == 3 || colCount[half][c] == 3) return false;
            int upper = rowCount[0][r] + rowCount[1][r] - lowerCount[r];
            if (lower ? lowerCount[r] == 3 : upper == 3) return false;
        }
        used[x] = used[mirror(x)] = used[flip(x)] = used[CELLS - 1 - x] = sign > 0;
        rowCount[half][r] += sign; colCount[half][c] += sign; lowerCount[r] += lower ? sign : 0;
        a[s] = x;
        return true;
    }
    // An unused cell needs two neighbours that are still free, or the tour can never pass through it.
    // (Cells come in groups of four mirror images, so it is enough to look at one of them.)
    bool deadEnd(int s) const {
        for (int x : moves[a[s]]) {
            if (used[x]) continue;
            int exits = 0;
            for (int y : moves[x]) exits += !used[y] || same(y, a[s + 1]) || same(y, a[1]) || (s >= HALF && same(y, a[HALF]));
            if (exits < 2) return true;
        }
        return false;
    }
    static bool same(int x, int y) { return x == y || x == mirror(y) || x == flip(y) || x == CELLS - 1 - y; }

    bool extend(int s) {                     // steps 1..s are placed
        if (++nodes > limit) return false;
        if (s == STEPS)
            return knight(a[36], mirror(a[18])) && knight(a[1], a[36]);
        std::vector<int> next = moves[a[s]];
        std::shuffle(next.begin(), next.end(), rng);
        for (int x : next) {
            // Can the rest of the path still end next to the cells it has to join?
            if (s <= HALF && !reach[HALF + 1 - s][x][flip(a[1])]) continue;
            if (s >= HALF && !(reach[STEPS - s][x][a[1]] && reach[STEPS - s][x][mirror(a[18])])) continue;
            if (!place(s + 1, x, +1)) continue;
            if (!deadEnd(s) && extend(s + 1)) return true;
            place(s + 1, x, -1);
        }
        return false;
    }
    Tour build() {
        for (;;) {
            *this = Symmetric();
            limit = 5000;
            place(1, randomBelow(CELLS), +1);
            if (!extend(1)) continue;
            Tour t{};
            for (int s = 1; s <= STEPS; s++) t[s] = {a[s], mirror(a[s]), CELLS - 1 - a[s], flip(a[s])};
            return t;
        }
    }
};

// ---------------------------------------------------------------- the walk
struct Walk {
    Tour t, chosen;
    bool used[CELLS], open[STEPS + 1];             // open: rectangle is taken off the board
    int colCount[2][N], low[2][N], high[2][N];     // per half: rectangles in a column, low and high pairs in a row
    std::vector<int> todo;
    long nodes; int refills;

    void place(int s, int sign) {
        const Rect& q = t[s]; int h = s > HALF;
        for (int x : q) used[x] = sign > 0;
        colCount[h][col(q[A])] += sign; colCount[h][col(q[B])] += sign;
        low[h][row(q[A])] += sign; high[h][row(q[C])] += sign;
        open[s] = sign < 0;
    }
    bool fits(int s, const Rect& q) const {
        int h = s > HALF, r = row(q[A]), r2 = row(q[C]), c = col(q[A]), c2 = col(q[C]);
        if (r == r2 || c == c2) return false;
        for (int x : q) if (used[x]) return false;
        if (colCount[h][c] == 3 || colCount[h][c2] == 3) return false;
        if (low[h][r] + high[h][r] == 3 || low[h][r2] + high[h][r2] == 3) return false;
        for (const Link& l : links[s])
            if (!open[l.step2] && !knight(q[l.corner], t[l.step2][l.corner2])) return false;
        return true;
    }
    void refill(size_t i) {
        if (++nodes > 20000) return;
        if (i == todo.size()) {
            for (int r = 0; r < N; r++) if (low[1][r] != high[0][r] || high[1][r] != low[0][r]) return;
            if (randomBelow(++refills) == 0) chosen = t;      // every refill found has (almost exactly) the same chance
            return;
        }
        int s = todo[i], next[4] = {-1, -1, -1, -1};          // placed neighbours of the four corners
        for (const Link& l : links[s]) if (!open[l.step2]) next[l.corner] = t[l.step2][l.corner2];
        bool ac = next[A] >= 0 && next[C] >= 0;
        if (!ac && !(next[B] >= 0 && next[D] >= 0)) return;
        const Rect before = t[s];
        for (int x : moves[next[ac ? A : B]]) for (int y : moves[next[ac ? C : D]]) {
            Rect q = ac ? Rect{x, cell(row(x), col(y)), y, cell(row(y), col(x))}
                        : Rect{cell(row(x), col(y)), x, cell(row(y), col(x)), y};
            if (!fits(s, q)) continue;
            t[s] = q; place(s, +1);
            refill(i + 1);
            place(s, -1);
        }
        t[s] = before;
    }
    void start(const Tour& tour) {
        *this = Walk();
        t = tour;
        for (int s = 1; s <= STEPS; s++) place(s, +1);
    }
    bool step() {                                  // returns true if the tour changed
        todo.clear();
        int parts = 1 + randomBelow(3), length = std::max(1, (5 + randomBelow(6)) / parts);
        for (int p = 0; p < parts; p++) {
            int first = randomBelow(STEPS);
            for (int i = 0; i < length; i++) {
                int s = (first + i) % STEPS + 1;
                if (!open[s]) { place(s, -1); todo.push_back(s); }
            }
        }
        Tour before = t;
        nodes = refills = 0; chosen = t;
        refill(0);
        t = chosen;
        for (int s : todo) place(s, +1);
        return t != before;
    }
};

// ---------------------------------------------------------------- numbers on the board
typedef std::array<std::array<int, N>, N> Grid;
Grid toGrid(const Tour& t, int shift) {            // shift: start the numbering later
    Grid g;
    for (int s = 1; s <= STEPS; s++) for (int k = 0; k < 4; k++)
        g[row(t[s][k])][col(t[s][k])] = (number(s, k) - 1 + shift) % CELLS + 1;
    return g;
}
bool fullyMagic(const Grid& g) {
    int d1 = 0, d2 = 0;
    for (int i = 0; i < N; i++) { d1 += g[i][i]; d2 += g[i][N - 1 - i]; }
    if (d1 != SUM || d2 != SUM) return false;
    for (int i = 0; i < N; i++) {
        int r = 0, c = 0;
        for (int j = 0; j < N; j++) { r += g[i][j]; c += g[j][i]; }
        if (r != SUM || c != SUM) return false;
    }
    return true;
}

int main(int argc, char** argv) {
    unsigned long long seed = argc > 1 ? std::strtoull(argv[1], nullptr, 10) : 1;
    double limit = argc > 2 ? std::atof(argv[2]) : 1e9;
    if (!(limit > 0)) {
        std::cout << "The time limit must be a number of seconds above 0.\n";
        return 2;
    }
    rng.seed(seed);
    for (int x = 0; x < CELLS; x++) for (int y = 0; y < CELLS; y++) if (knight(x, y)) moves[x].push_back(y);
    for (int x = 0; x < CELLS; x++) reach[0][x][x] = true;
    for (int n = 1; n <= STEPS; n++) for (int x = 0; x < CELLS; x++) for (int y = 0; y < CELLS; y++)
        for (int z : moves[y]) if (reach[n - 1][x][z]) reach[n][x][y] = true;
    std::vector<std::pair<int, int>> at(CELLS);    // which corner carries each number
    for (int s = 1; s <= STEPS; s++) for (int k = 0; k < 4; k++) at[number(s, k) - 1] = {s, k};
    for (int i = 0; i < CELLS; i++) {
        auto p = at[i], q = at[(i + 1) % CELLS];
        links[p.first].push_back({p.second, q.first, q.second});
        links[q.first].push_back({q.second, p.first, p.second});
    }
    auto begin = std::chrono::steady_clock::now();
    auto seconds = [&] { return std::chrono::duration<double>(std::chrono::steady_clock::now() - begin).count(); };
    static Symmetric symmetric; static Walk walk;
    long starts = 0, changes = 0; double shown = 0;
    while (seconds() < limit) {
        walk.start(symmetric.build());
        starts++;
        for (int i = 0; i < 2000 && seconds() < limit; i++) {
            if (!walk.step()) continue;
            changes++;
            for (int shift = 0; shift < CELLS; shift += 36) {
                Grid g = toGrid(walk.t, shift);
                if (!fullyMagic(g)) continue;
                std::ofstream file("found.txt");
                for (auto& line : g) for (int j = 0; j < N; j++) {
                    std::cout << std::setw(4) << line[j] << (j == N - 1 ? "\n" : "");
                    file << std::setw(4) << line[j] << (j == N - 1 ? "\n" : "");
                }
                std::cout << "Found after " << int(seconds()) << " seconds, " << starts << " starting tours and "
                          << changes << " changes.\n";
                file.close();
                if (!file) {
                    std::cout << "Could not write found.txt. Please copy the numbers above.\n";
                    return 1;
                }
                std::cout << "Saved in found.txt\n";
                return 0;
            }
        }
        if (seconds() > shown + 10) {
            shown = seconds();
            std::cerr << int(shown) << " s, " << starts << " starting tours, " << changes << " changes\n";
        }
    }
    std::cout << "Nothing found in " << limit << " seconds, and found.txt was not changed. Try another seed.\n";
    return 2;
}
