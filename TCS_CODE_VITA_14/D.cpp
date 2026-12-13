/*
================================================================================
Problem D: Robot Route (TCS CodeVita)
================================================================================

Problem Description:
A medical robot on an N x M grid needs to deliver medicine from Pharmacy P to 
Ward D, starting at Start cell S at minute 0 with a battery capacity of B units. 
The medicine must be delivered within T minutes of pickup (cold-chain limit).

Map Symbols:
S - Start cell (normal cell afterwards)
P - Pharmacy (medicine is picked up on first entry)
D - Ward (medicine delivered here)
H - Sanitizer station
C - Charging station
G - Timed door
W - Wet floor
X - Crowded corridor
. - Normal cell
# - Wall (cannot be entered)

Movement Costs:
- Enter ., S, P, D, H, G, C: 1 minute, 1 battery unit
- Enter W: 1 minute, 2 battery units
- Enter X: 2 minutes, 1 battery unit
- Wait: 1 minute, 0 battery units (allowed on any cell)
- Charge: 1 minute, sets battery to B (only on C cell)

Rules:
1. Timed door (G): Moving into G is allowed ONLY if the move starts at an even minute 
   (0, 2, 4, ...), counted from minute 0. Leaving or waiting on G is unrestricted.
2. Pickup (P): Entering P for the first time picks up medicine; cold-chain clock 
   starts at 0. Afterwards, P is a normal cell.
3. Cold chain: Every action after pickup adds to the cold-chain clock. Any action 
   exceeding limit T is forbidden.
4. Wet floor (W): Enterable before pickup (costs 2 battery). Cannot be entered after pickup.
5. Sanitizer (H): Entering H after pickup sanitizes the robot for the rest of the trip. 
   Waiting on H or entering before pickup does not sanitize.
6. Delivery (D): Before pickup, D is a normal cell. After pickup, D can be entered ONLY 
   if the robot is sanitized. Delivering occurs at the minute the move ends.

Objective:
Print a single integer: the minimum delivery time counted from minute 0, or -1 if impossible.
================================================================================
*/

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

// Dijkstra state representation
struct State {
    int t;      // Global time elapsed from minute 0
    int r, c;   // Current cell coordinates
    int b;      // Remaining battery units (0 to B)
    int p;      // 0 = before pickup, 1 = after pickup
    int s;      // 0 = unsanitized, 1 = sanitized
    int clk;    // Cold-chain clock elapsed since pickup (0 to T)

    // Min-heap ordering by global time
    bool operator>(const State &other) const {
        return t > other.t;
    }
};

const int INF = 1e9;

// distArr[r][c][b][p][s][clk][t % 2]: minimum time to reach state
// Parity of global time (t % 2) is tracked because entering G requires an even minute
int distArr[20][20][21][2][2][41][2];

void solve() {
    int N, M, B, T;
    while (cin >> N >> M >> B >> T) {
        vector<string> grid(N);
        int sr = -1, sc = -1;

        for (int i = 0; i < N; i++) {
            cin >> grid[i];
            for (int j = 0; j < M; j++) {
                if (grid[i][j] == 'S') {
                    sr = i;
                    sc = j;
                }
            }
        }

        // Initialize distance table
        for (int r = 0; r < N; r++) {
            for (int c = 0; c < M; c++) {
                for (int b = 0; b <= B; b++) {
                    for (int p = 0; p < 2; p++) {
                        for (int s = 0; s < 2; s++) {
                            for (int clk = 0; clk <= T; clk++) {
                                distArr[r][c][b][p][s][clk][0] = INF;
                                distArr[r][c][b][p][s][clk][1] = INF;
                            }
                        }
                    }
                }
            }
        }

        priority_queue<State, vector<State>, greater<State>> pq;

        distArr[sr][sc][B][0][0][0][0] = 0;
        pq.push({0, sr, sc, B, 0, 0, 0});

        int ans = -1;
        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};

        while (!pq.empty()) {
            State cur = pq.top();
            pq.pop();

            int t = cur.t;
            int r = cur.r;
            int c = cur.c;
            int b = cur.b;
            int p = cur.p;
            int s = cur.s;
            int clk = cur.clk;

            if (distArr[r][c][b][p][s][clk][t % 2] < t) {
                continue;
            }

            // Target reached safely at D post-pickup
            if (p == 1 && grid[r][c] == 'D') {
                ans = t;
                break;
            }

            // Action 1: Move to an adjacent cell
            for (int i = 0; i < 4; i++) {
                int nr = r + dr[i];
                int nc = c + dc[i];

                if (nr < 0 || nr >= N || nc < 0 || nc >= M) continue;

                char cell = grid[nr][nc];
                if (cell == '#') continue;

                // Timed door: Entering G is only permitted starting at an even minute
                if (cell == 'G' && (t % 2 != 0)) continue;

                // Wet floor: Cannot be entered post-pickup
                if (cell == 'W' && p == 1) continue;

                // Ward D: Cannot be entered post-pickup unless sanitized
                if (cell == 'D' && p == 1 && s == 0) continue;

                // Determine time duration and battery cost
                int d = 1, bc = 1;
                if (cell == 'W') {
                    d = 1;
                    bc = 2;
                } else if (cell == 'X') {
                    d = 2;
                    bc = 1;
                }

                if (b < bc) continue; // Insufficient battery

                int nb = b - bc;
                int np = p;
                int ns = s;
                int nclk = clk;

                if (p == 1) {
                    nclk += d;
                    if (nclk > T) continue; // Exceeds cold-chain limit
                } else {
                    if (cell == 'P') {
                        np = 1;      // Pickup medicine
                        nclk = 0;    // Cold-chain clock resets to 0 upon entering P
                    }
                }

                // Entering H after pickup sanitizes the robot
                if (np == 1 && cell == 'H') {
                    ns = 1;
                }

                int nt = t + d;
                int nparity = nt % 2;

                if (nt < distArr[nr][nc][nb][np][ns][nclk][nparity]) {
                    distArr[nr][nc][nb][np][ns][nclk][nparity] = nt;
                    pq.push({nt, nr, nc, nb, np, ns, nclk});
                }
            }

            // Action 2: Wait for 1 minute (0 battery cost, allowed anywhere)
            int wait_clk = clk;
            if (p == 1) {
                wait_clk += 1;
            }
            if (!(p == 1 && wait_clk > T)) {
                int nt = t + 1;
                int nparity = nt % 2;
                if (nt < distArr[r][c][b][p][s][wait_clk][nparity]) {
                    distArr[r][c][b][p][s][wait_clk][nparity] = nt;
                    pq.push({nt, r, c, b, p, s, wait_clk});
                }
            }

            // Action 3: Charge at a charging station C (1 minute, resets battery to B)
            if (grid[r][c] == 'C') {
                int charge_clk = clk;
                if (p == 1) {
                    charge_clk += 1;
                }
                if (!(p == 1 && charge_clk > T)) {
                    int nt = t + 1;
                    int nparity = nt % 2;
                    int nb = B;
                    if (nt < distArr[r][c][nb][p][s][charge_clk][nparity]) {
                        distArr[r][c][nb][p][s][charge_clk][nparity] = nt;
                        pq.push({nt, r, c, nb, p, s, charge_clk});
                    }
                }
            }
        }

        cout << ans << "\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    solve();

    return 0;
}
