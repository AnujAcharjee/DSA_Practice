/*
================================================================================
Problem A: Umbrella Distribution / Professor Timetable (TCS CodeVita)
================================================================================

Problem Description:
A transition is the step between two consecutive periods: transition k is the 
step from period k to period k+1, so a day has M-1 transitions.

Rules:
1. Every professor starts directly at the building of their first scheduled class, 
   regardless of which period that class occurs in. No umbrella is required to reach 
   the first class.
2. If two consecutive classes of a professor are in the same building, they do not 
   need an umbrella.
3. If their next class is in a different building, they:
   - take one umbrella from their current building,
   - walk to the next building,
   - leave the umbrella at the destination.
4. All movements occurring in the same transition happen simultaneously. Every 
   departing professor must obtain an umbrella from their departure building before 
   any incoming umbrellas become available. An umbrella left at a building during 
   a transition becomes available only from the next transition onward, so it cannot 
   be used by another professor moving in the same transition.
5. A professor remains in their current building during free periods. Their next 
   scheduled class is compared with their previous scheduled class, ignoring any 
   free periods in between. If the buildings differ, the move happens in the 
   transition immediately before the period of that next class (for example, for 
   1 0 2, the move from building 1 to building 2 occurs in the transition from 
   period 2 to period 3). If the buildings are the same, no umbrella is needed.
6. After their final scheduled class, professors make no further movements and 
   require no additional umbrellas.
7. A professor whose timetable contains only free periods never moves and requires 
   no umbrellas.

Objective:
Determine the minimum total number of umbrellas that must initially be placed 
across all N buildings so that every professor can follow their timetable without 
ever being unable to find an umbrella.

Input:
The first line contains three space-separated integers N, P, and M:
- N = number of buildings (1 to N)
- P = number of professors
- M = number of periods
Next P lines contain M space-separated integers representing the building where a 
professor teaches during that period (0 represents a free period).

Output:
Print a single integer: the minimum total number of umbrellas that must initially 
be placed across all N buildings.
================================================================================
*/

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    // Fast I/O to handle large input within the 1-second time limit
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, p, m;
    while (cin >> n >> p >> m) {
        if (m <= 1 || n <= 0 || p <= 0) {
            // Consume remaining data if any, and print 0 (no transitions possible)
            for (int i = 0; i < p; i++) {
                for (int j = 0; j < m; j++) {
                    int dummy;
                    cin >> dummy;
                }
            }
            cout << 0 << "\n";
            continue;
        }

        // depart[b][t]: Count of umbrellas leaving building b during transition t
        // arrive[b][t]: Count of umbrellas arriving at building b during transition t
        // Transitions are indexed 1 to m - 1
        vector<vector<int>> depart(n + 1, vector<int>(m, 0));
        vector<vector<int>> arrive(n + 1, vector<int>(m, 0));

        // Process each professor's timetable
        for (int i = 0; i < p; i++) {
            int prev = 0; // Tracks the last non-free building visited

            for (int j = 0; j < m; j++) {
                int curr;
                cin >> curr;

                if (curr == 0) continue; // Free period, stay in current building

                // If this is not the first class and the building changes,
                // the move happens in the transition immediately before period (j + 1), which is transition j.
                if (prev != 0 && prev != curr) {
                    depart[prev][j]++;
                    arrive[curr][j]++;
                }

                prev = curr;
            }
        }

        long long totalUmbrellas = 0;

        // Calculate the minimum initial umbrellas required for each building independently
        for (int b = 1; b <= n; b++) {
            long long departures = 0;
            long long arrivals = 0;
            long long required = 0;

            for (int t = 1; t < m; t++) {
                // Departures happen first; umbrellas must be present before departures occur
                departures += depart[b][t];

                // The deficit at transition t is (cumulative departures up to t) - (cumulative arrivals up to t - 1)
                required = max(required, departures - arrivals);

                // Umbrellas that arrive in transition t only become available from transition t + 1 onward
                arrivals += arrive[b][t];
            }

            totalUmbrellas += required;
        }

        cout << totalUmbrellas << "\n";
    }

    return 0;
}
