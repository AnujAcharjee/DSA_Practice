/*
================================================================================
Problem B: EV Charging Center (TCS CodeVita)
================================================================================

Problem Description:
An electric vehicle (EV) charging center has a limited number of chargers (K). 
Ambulances, fire vehicles, police vehicles, and VIP vehicles have higher priority 
than normal vehicles. Some vehicles have reserved a charger in advance; others 
wait for a free charger and leave if they wait too long.

Priorities (smaller number means higher priority):
1. A (Ambulance)     = 1
2. F (Fire vehicle)  = 2
3. P (Police vehicle)= 3
4. V (VIP vehicle)   = 4
5. N (Normal vehicle)= 5

Rules:
1. Once a vehicle starts charging, it charges for exactly chargingTime units 
   without interruption. The charger becomes free again at (start time + chargingTime).
2. Selection order for the waiting list (unreserved vehicles that have arrived, 
   not started charging, and not left):
   - Higher priority (smaller priority number) first.
   - If priorities are equal, smaller arrivalTime first.
   - If arrival times are equal, smaller id first.
3. Every unreserved vehicle has deadline = arrivalTime + maxWait. It can start 
   charging up to and including its deadline; otherwise it leaves without charging.
4. Reserved vehicles start charging on their reserved charger exactly at reservationTime. 
   They never leave without charging and their type and maxWait are ignored.
5. Reservation rule: An unreserved vehicle can start on a charger at current time t 
   only if:
   current time + chargingTime <= next reservation time of that charger.
   (The earliest reservation on it with start time > t).
6. Order of events at each integer minute t = 0, 1, 2, ...:
   Step 1: Vehicles whose charging ends at time t free their chargers.
   Step 2: Vehicles without a reservation arriving at time t join the waiting list.
   Step 3: Reserved vehicles whose reservationTime is t start charging on their reserved chargers.
   Step 4: Free chargers (checked in increasing order of charger number 1 to K) are 
           assigned to the first waiting vehicle (in selection order) that satisfies 
           the reservation rule.
   Step 5: Waiting vehicles whose deadline is t leave without charging.

Objective:
Print two space-separated integers:
1. maximumWaitingTime among all vehicles that started charging (or 0 if none started).
2. vehiclesLeft without charging.
================================================================================
*/

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Structure representing each vehicle
struct Vehicle {
    int id;
    char type;
    int priority;
    int arrivalTime;
    int chargingTime;
    int maxWait;
    int deadline;
    int reservedCharger;
    int reservationTime;

    // States: 0 = UNARRIVED, 1 = WAITING, 2 = CHARGING, 3 = FINISHED, 4 = LEFT
    int state;
    int startTime;
};

// Map vehicle character type to numeric priority (1 is highest)
int getPriority(char type) {
    switch (type) {
        case 'A': return 1;
        case 'F': return 2;
        case 'P': return 3;
        case 'V': return 4;
        case 'N': return 5;
        default: return 6;
    }
}

void solve() {
    int M, K;
    while (cin >> M >> K) {
        vector<Vehicle> vehicles(M);
        // chargerReservations[c] keeps track of all reservation times on charger c
        vector<vector<int>> chargerReservations(K + 1);

        for (int i = 0; i < M; i++) {
            cin >> vehicles[i].id
                >> vehicles[i].type
                >> vehicles[i].arrivalTime
                >> vehicles[i].chargingTime
                >> vehicles[i].maxWait
                >> vehicles[i].reservedCharger
                >> vehicles[i].reservationTime;

            vehicles[i].priority = getPriority(vehicles[i].type);
            vehicles[i].deadline = vehicles[i].arrivalTime + vehicles[i].maxWait;
            vehicles[i].state = 0; // UNARRIVED
            vehicles[i].startTime = -1;

            if (vehicles[i].reservedCharger != -1) {
                chargerReservations[vehicles[i].reservedCharger].push_back(vehicles[i].reservationTime);
            }
        }

        // Sort reservations for each charger chronologically
        for (int c = 1; c <= K; c++) {
            sort(chargerReservations[c].begin(), chargerReservations[c].end());
        }

        // Track charger occupancy
        vector<int> busyUntil(K + 1, -1);  // Minute when charger becomes free (-1 if free)
        vector<int> occupant(K + 1, -1);   // Vehicle ID currently charging (-1 if free)

        int finishedOrLeftCount = 0;
        int t = 0;

        // Simulation loop across integer time steps
        while (finishedOrLeftCount < M) {
            // Step 1: Free chargers whose vehicles finish at time t
            for (int c = 1; c <= K; c++) {
                if (occupant[c] != -1 && busyUntil[c] == t) {
                    int vId = occupant[c];
                    for (int i = 0; i < M; i++) {
                        if (vehicles[i].id == vId) {
                            vehicles[i].state = 3; // FINISHED
                            finishedOrLeftCount++;
                            break;
                        }
                    }
                    occupant[c] = -1;
                    busyUntil[c] = -1;
                }
            }

            // Step 2: Unreserved vehicles arriving at time t join the waiting list
            for (int i = 0; i < M; i++) {
                if (vehicles[i].reservedCharger == -1 && vehicles[i].arrivalTime == t) {
                    vehicles[i].state = 1; // WAITING
                }
            }

            // Step 3: Reserved vehicles start charging at their reserved time
            for (int i = 0; i < M; i++) {
                if (vehicles[i].reservedCharger != -1 && vehicles[i].reservationTime == t) {
                    int c = vehicles[i].reservedCharger;
                    occupant[c] = vehicles[i].id;
                    busyUntil[c] = t + vehicles[i].chargingTime;
                    vehicles[i].startTime = t;
                    vehicles[i].state = 2; // CHARGING
                }
            }

            // Step 4: Assign free chargers (1 to K) to eligible waiting vehicles
            for (int c = 1; c <= K; c++) {
                if (occupant[c] == -1) {
                    // Find earliest upcoming reservation on charger c strictly after current time t
                    int nextReservation = 1e9;
                    for (int resTime : chargerReservations[c]) {
                        if (resTime > t) {
                            nextReservation = min(nextReservation, resTime);
                        }
                    }

                    // Collect all currently waiting vehicles
                    vector<int> waitingIndices;
                    for (int i = 0; i < M; i++) {
                        if (vehicles[i].state == 1) {
                            waitingIndices.push_back(i);
                        }
                    }

                    // Sort waiting vehicles by defined tie-breaking selection order:
                    // 1. Smaller priority number (higher priority)
                    // 2. Smaller arrivalTime
                    // 3. Smaller id
                    sort(waitingIndices.begin(), waitingIndices.end(), [&](int a, int b) {
                        if (vehicles[a].priority != vehicles[b].priority)
                            return vehicles[a].priority < vehicles[b].priority;
                        if (vehicles[a].arrivalTime != vehicles[b].arrivalTime)
                            return vehicles[a].arrivalTime < vehicles[b].arrivalTime;
                        return vehicles[a].id < vehicles[b].id;
                    });

                    // Assign charger c to the first waiting vehicle whose charging finishes before next reservation
                    for (int idx : waitingIndices) {
                        if (t + vehicles[idx].chargingTime <= nextReservation) {
                            occupant[c] = vehicles[idx].id;
                            busyUntil[c] = t + vehicles[idx].chargingTime;
                            vehicles[idx].startTime = t;
                            vehicles[idx].state = 2; // CHARGING
                            break; // Charger is now occupied, proceed to next charger
                        }
                    }
                }
            }

            // Step 5: Waiting vehicles whose deadline is t leave without charging
            for (int i = 0; i < M; i++) {
                if (vehicles[i].state == 1 && vehicles[i].deadline == t) {
                    vehicles[i].state = 4; // LEFT
                    finishedOrLeftCount++;
                }
            }

            t++;
        }

        // Calculate maximum waiting time and count of departed vehicles
        int maxWaitingTime = 0;
        int vehiclesLeft = 0;

        for (int i = 0; i < M; i++) {
            if (vehicles[i].startTime != -1) {
                int waitTime = vehicles[i].startTime - vehicles[i].arrivalTime;
                maxWaitingTime = max(maxWaitingTime, waitTime);
            }
            if (vehicles[i].state == 4) {
                vehiclesLeft++;
            }
        }

        cout << maxWaitingTime << " " << vehiclesLeft << "\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    solve();

    return 0;
}
