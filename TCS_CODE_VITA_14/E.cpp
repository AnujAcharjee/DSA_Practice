/*
================================================================================
Problem E: Echoes Of The Past (TCS CodeVita)
================================================================================

Problem Description:
The player must escape an R x C maze to reach Target T. An echo follows the player's 
footsteps with a delay of D turns, repeating every past move.

Symbols:
S - Start cell (player and echo start here)
T - Target position
. - Empty cell
# - Wall (cannot enter)
! - Trap (alternates active and inactive states)
a, b, ... - Switches (entering toggles matching gate A, B, ...)
A, B, ... - Gates (opened/closed by matching switch; initially closed)

Rules:
1. Turn execution sequence:
   (1) Trap state determined: Active on turn t iff (t - 1) mod 6 is in {2, 3, 4}.
   (2) Player moves (U, D, L, R).
   (3) Echo moves (repeats player's move from turn t - D if t > D).
   Switches toggle immediately when entered.
2. Player movement:
   - Cannot leave grid, enter a wall, a closed gate, or the cell occupied by the 
     echo at the start of the turn.
   - Entering an active trap ends the game in failure.
   - If player enters a switch that closes a gate on the echo, game ends in failure.
3. Echo movement:
   - Stays at S during turns 1...D.
   - On turn t > D, replays move from turn t - D.
   - Fails if it moves into a closed gate, an active trap, or the cell occupied by 
     the player after player's move this turn.
   - If echo toggles a switch that closes a gate on the player or echo, game ends in failure.
4. Win condition: Player reaches T safely after all events of that turn complete.

Objective:
Print the minimum number of player moves to reach T within M moves, or -1 if impossible.
================================================================================
*/

#include <iostream>
#include <vector>
#include <queue>
#include <set>

using namespace std;

// State representation for BFS traversal
struct State {
    int pr, pc;          // Player row and column
    int er, ec;          // Echo row and column
    int gmask;           // Bitmask of gate states (0 = closed, 1 = open)
    int phase;           // Turn modulo 6, determines trap active/inactive status
    vector<int> hist;    // Queue of player's last D moves waiting to be replayed by echo

    // Strict weak ordering for std::set visited lookup
    bool operator<(const State &other) const {
        if (pr != other.pr) return pr < other.pr;
        if (pc != other.pc) return pc < other.pc;
        if (er != other.er) return er < other.er;
        if (ec != other.ec) return ec < other.ec;
        if (gmask != other.gmask) return gmask < other.gmask;
        if (phase != other.phase) return phase < other.phase;
        return hist < other.hist;
    }
};

// Movement vectors: 0 = Up, 1 = Right, 2 = Down, 3 = Left
int dr[] = {-1, 0, 1, 0};
int dc[] = {0, 1, 0, -1};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int R, C, D, M;
    while (cin >> R >> C >> D >> M) {
        vector<vector<char>> grid(R, vector<char>(C));
        int sr = -1, sc = -1, tr = -1, tc = -1;
        vector<pair<int, int>> gatePos(26, {-1, -1});

        for (int r = 0; r < R; r++) {
            for (int c = 0; c < C; c++) {
                cin >> grid[r][c];
                if (grid[r][c] == 'S') {
                    sr = r;
                    sc = c;
                } else if (grid[r][c] == 'T') {
                    tr = r;
                    tc = c;
                } else if (grid[r][c] >= 'A' && grid[r][c] <= 'Z') {
                    int g_idx = grid[r][c] - 'A';
                    gatePos[g_idx] = {r, c};
                }
            }
        }

        // BFS queue storing pair: <State, turnNumber>
        queue<pair<State, int>> q;
        set<State> visited;

        State start = {sr, sc, sr, sc, 0, 0, {}};
        q.push({start, 0});
        visited.insert(start);

        int ans = -1;

        while (!q.empty()) {
            State cur = q.front().first;
            int t = q.front().second;
            q.pop();

            if (t == M) continue;

            int nt = t + 1;
            // Traps are active when (nt - 1) % 6 is 2, 3, or 4
            int trap_mod = (nt - 1) % 6;
            bool trap_active = (trap_mod == 2 || trap_mod == 3 || trap_mod == 4);

            for (int d = 0; d < 4; d++) {
                int npr = cur.pr + dr[d];
                int npc = cur.pc + dc[d];

                // 1. Player movement validation
                if (npr < 0 || npr >= R || npc < 0 || npc >= C) continue;

                char cell = grid[npr][npc];
                if (cell == '#') continue; // Cannot walk into walls
                if (npr == cur.er && npc == cur.ec) continue; // Cannot enter cell occupied by echo at start of turn

                // Cannot enter a closed gate
                if (cell >= 'A' && cell <= 'Z' && cell != 'S' && cell != 'T') {
                    int g_idx = cell - 'A';
                    if (!((cur.gmask >> g_idx) & 1)) continue;
                }

                // Entering an active trap causes failure
                if (cell == '!' && trap_active) continue;

                // Player activates switch immediately upon entering
                int cur_gmask = cur.gmask;
                if (cell >= 'a' && cell <= 'z') {
                    int s_idx = cell - 'a';
                    cur_gmask ^= (1 << s_idx); // Toggle gate state
                    // If gate closes on the echo, game ends in failure
                    if (!((cur_gmask >> s_idx) & 1)) {
                        if (gatePos[s_idx] == make_pair(cur.er, cur.ec)) continue;
                    }
                }

                // 2. Echo movement
                int ner = cur.er;
                int nec = cur.ec;
                bool echo_fail = false;

                if (nt <= D) {
                    // Echo stays at starting position S for turns 1 to D
                    if (npr == ner && npc == nec) {
                        echo_fail = true; // Cannot occupy same cell
                    }
                } else {
                    // Echo executes oldest recorded move from player (turn nt - D)
                    int echo_dir = cur.hist[0];
                    ner = cur.er + dr[echo_dir];
                    nec = cur.ec + dc[echo_dir];

                    // Echo failure checks
                    if (ner < 0 || ner >= R || nec < 0 || nec >= C) {
                        echo_fail = true;
                    } else {
                        char ecell = grid[ner][nec];
                        if (ecell == '#') {
                            echo_fail = true;
                        } else if (ecell >= 'A' && ecell <= 'Z' && ecell != 'S' && ecell != 'T') {
                            int g_idx = ecell - 'A';
                            if (!((cur_gmask >> g_idx) & 1)) {
                                echo_fail = true; // Closed gate
                            }
                        } else if (ecell == '!' && trap_active) {
                            echo_fail = true; // Active trap
                        } else if (ner == npr && nec == npc) {
                            echo_fail = true; // Collision with player
                        }

                        // Echo toggles switch if entered
                        if (!echo_fail && ecell >= 'a' && ecell <= 'z') {
                            int s_idx = ecell - 'a';
                            cur_gmask ^= (1 << s_idx);
                            // If gate closes on player or echo, game ends in failure
                            if (!((cur_gmask >> s_idx) & 1)) {
                                if (gatePos[s_idx] == make_pair(npr, npc) ||
                                    gatePos[s_idx] == make_pair(ner, nec)) {
                                    echo_fail = true;
                                }
                            }
                        }
                    }
                }

                if (echo_fail) continue;

                // 3. Win check (all events of the turn completed safely)
                if (npr == tr && npc == tc) {
                    ans = nt;
                    while (!q.empty()) q.pop();
                    break;
                }

                // Update move buffer for the echo
                vector<int> nhist = cur.hist;
                if (nt <= D) {
                    nhist.push_back(d);
                } else {
                    nhist.erase(nhist.begin()); // Drop the move echo just executed
                    nhist.push_back(d);         // Append player's latest move
                }

                State nextState = {npr, npc, ner, nec, cur_gmask, nt % 6, nhist};
                if (visited.find(nextState) == visited.end()) {
                    visited.insert(nextState);
                    q.push({nextState, nt});
                }
            }

            if (ans != -1) break;
        }

        cout << ans << "\n";
    }

    return 0;
}
