/*
================================================================================
Problem C: ASCII Census (TCS CodeVita)
================================================================================

Problem Description:
The annual census has begun in ASCII City! ASCII City is represented entirely using 
characters on an R x C grid. The city contains houses, rooms, roads, and people.

Each person is represented by a 3x3 stick figure footprint:
   Row 0:  . O .   (Head 'O' centered)
   Row 1:  / | \   (Arms and torso)
   Row 2:  / . \   (Legs)

Rules:
1. Wall characters are '+', '-', and '|'.
2. A house is a closed rectangular loop of wall characters:
   - Four corners must be '+'.
   - Top and bottom sides consist only of '-' and '+'.
   - Left and right sides consist only of '|' and '+'.
   - Every cell on these four sides must be a wall character; a '.' is a gap.
3. Roads are isolated/open wall segments that are not part of a house. Roads are 
   never houses and are ignored.
4. Houses may contain internal walls (which may contain gaps) that divide the house 
   into rooms. Distinguishing a house with several rooms from several houses sharing 
   walls is not required.
5. A person lives inside a house if every character of their complete stick figure 
   lies strictly within the outer boundary of that house. No person is partially 
   inside a house.
6. A person is counted if their figure lies inside the outer boundary of at least 
   one house. Each person inside a house is counted exactly once.

Objective:
Print a single integer: the number of people whose complete figures are inside houses.
================================================================================
*/

#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Representation of a closed rectangular house boundary
struct House {
    int r1, r2, c1, c2;
};

void solve() {
    int R, C;
    while (cin >> R >> C) {
        vector<string> grid(R);
        for (int i = 0; i < R; i++) {
            cin >> grid[i];
        }

        // 2D Prefix sums to validate wall segments in O(1) time
        // prefH[r][c]: count of '-' or '+' in grid[r][0...c-1]
        // prefV[r][c]: count of '|' or '+' in grid[0...r-1][c]
        vector<vector<int>> prefH(R, vector<int>(C + 1, 0));
        vector<vector<int>> prefV(R + 1, vector<int>(C, 0));

        for (int r = 0; r < R; r++) {
            for (int c = 0; c < C; c++) {
                prefH[r][c + 1] = prefH[r][c] + (grid[r][c] == '-' || grid[r][c] == '+' ? 1 : 0);
                prefV[r + 1][c] = prefV[r][c] + (grid[r][c] == '|' || grid[r][c] == '+' ? 1 : 0);
            }
        }

        // Checks if all characters in row r between c1 and c2 are horizontal wall characters
        auto isH = [&](int r, int c1, int c2) {
            return (prefH[r][c2 + 1] - prefH[r][c1]) == (c2 - c1 + 1);
        };

        // Checks if all characters in col c between r1 and r2 are vertical wall characters
        auto isV = [&](int c, int r1, int r2) {
            return (prefV[r2 + 1][c] - prefV[r1][c]) == (r2 - r1 + 1);
        };

        vector<House> houses;

        // Detect all valid closed rectangular house boundaries
        for (int r1 = 0; r1 < R; r1++) {
            for (int c1 = 0; c1 < C; c1++) {
                if (grid[r1][c1] != '+') continue;

                for (int r2 = r1 + 2; r2 < R; r2++) {
                    if (grid[r2][c1] != '+') continue;
                    if (!isV(c1, r1, r2)) continue; // Left wall must be continuous

                    for (int c2 = c1 + 2; c2 < C; c2++) {
                        if (grid[r1][c2] != '+' || grid[r2][c2] != '+') continue;
                        if (!isH(r1, c1, c2)) continue; // Top wall must be continuous
                        if (!isH(r2, c1, c2)) continue; // Bottom wall must be continuous
                        if (!isV(c2, r1, r2)) continue; // Right wall must be continuous

                        houses.push_back({r1, r2, c1, c2});
                    }
                }
            }
        }

        // Locate all person head positions ('O')
        vector<pair<int, int>> people;
        for (int r = 0; r < R; r++) {
            for (int c = 0; c < C; c++) {
                if (grid[r][c] == 'O') {
                    people.push_back({r, c});
                }
            }
        }

        int ans = 0;
        // Verify if each person's 3x3 footprint lies strictly inside at least one house
        for (const auto &p : people) {
            int pr = p.first;
            int pc = p.second;
            bool inside = false;

            for (const auto &h : houses) {
                // Stick figure footprint: rows [pr, pr+2], cols [pc-1, pc+1]
                // For strict containment: r1 < pr, pr + 2 < r2, c1 < pc - 1, pc + 1 < c2
                if (h.r1 < pr && pr + 2 < h.r2 && h.c1 < pc - 1 && pc + 1 < h.c2) {
                    inside = true;
                    break;
                }
            }

            if (inside) {
                ans++;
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
