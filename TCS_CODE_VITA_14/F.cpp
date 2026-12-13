/*
================================================================================
Problem F: Smart Cut (TCS CodeVita)
================================================================================

Problem Description:
A paper artist is preparing a square design for an exhibition containing N line segments.
Exactly 4 segments form the square boundary; all other segments are required cuts.
The square may be rotated (sides not necessarily axis-aligned).

Rules:
1. Operations:
   - Folds: costs 1 unit.
   - Physical cuts: costs 1 unit.
   Objective: Minimize total effort (folds + physical cuts).
2. Allowed Folds:
   - Must pass through the center of the current folded paper shape and divide it 
     into two congruent halves that coincide when reflected.
   - For a square: 4 symmetry axes (2 midlines parallel to sides, 2 diagonals).
   - For a non-square rectangle: 2 symmetry axes (midlines connecting opposite sides).
   - For an isosceles right triangle: 1 symmetry axis (connecting right-angle vertex 
     to midpoint of hypotenuse).
3. Fold Validity:
   - The fold line must NOT intersect the relative interior of any required cut 
     segment in the current folded configuration. (Passing through endpoints is allowed).
4. Transformation & Cuts:
   - Cut segments lying on the folded-over half are reflected across the fold line.
   - Multiple required cuts can be completed by one physical cut only when their 
     transformed segments coincide exactly, including both endpoints.
   - Cuts that are not combined through folding may be made individually.

Objective:
Print one integer: the minimum total effort (folds + physical cuts) required to 
complete all cuts.
================================================================================
*/

#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

const double EPS = 1e-6;

// 2D Point representation
struct Pt {
    double x, y;
};

// Line Segment representation
struct Seg {
    Pt p1, p2;
};

// Line Equation: a*x + b*y + c = 0 with normalized normal vector (a^2 + b^2 = 1)
struct LineEq {
    double a, b, c;
};

// Euclidean distance between two points
double getDist(Pt a, Pt b) {
    return hypot(a.x - b.x, a.y - b.y);
}

// Construct normalized line equation from two distinct points
LineEq lineFromPoints(Pt p1, Pt p2) {
    double a = p2.y - p1.y;
    double b = p1.x - p2.x;
    double norm = hypot(a, b);
    if (norm < 1e-9) return {0, 0, 0};
    a /= norm;
    b /= norm;
    double c = -(a * p1.x + b * p1.y);
    return {a, b, c};
}

// Reflect a point across a given line
Pt reflectPoint(Pt p, LineEq line) {
    double d = line.a * p.x + line.b * p.y + line.c;
    return {p.x - 2 * line.a * d, p.y - 2 * line.b * d};
}

// Sutherland-Hodgman polygon clipping against half-plane: a*x + b*y + c >= -EPS
vector<Pt> clipPoly(const vector<Pt>& poly, LineEq line) {
    vector<Pt> res;
    int n = poly.size();
    for (int i = 0; i < n; i++) {
        Pt cur = poly[i];
        Pt prev = poly[(i - 1 + n) % n];
        double d_cur = line.a * cur.x + line.b * cur.y + line.c;
        double d_prev = line.a * prev.x + line.b * prev.y + line.c;

        if (d_cur >= -EPS) {
            if (d_prev < -EPS) {
                double t = d_prev / (d_prev - d_cur);
                res.push_back({prev.x + t * (cur.x - prev.x), prev.y + t * (cur.y - prev.y)});
            }
            res.push_back(cur);
        } else if (d_prev >= -EPS) {
            double t = d_prev / (d_prev - d_cur);
            res.push_back({prev.x + t * (cur.x - prev.x), prev.y + t * (cur.y - prev.y)});
        }
    }

    // Clean duplicate consecutive vertices
    vector<Pt> cleaned;
    for (const auto& p : res) {
        if (cleaned.empty() || getDist(p, cleaned.back()) > EPS) {
            cleaned.push_back(p);
        }
    }
    if (cleaned.size() > 1 && getDist(cleaned.front(), cleaned.back()) < EPS) {
        cleaned.pop_back();
    }
    return cleaned;
}

// Count number of unique segments (coinciding segments are merged)
int countUnique(const vector<Seg>& cuts) {
    vector<Seg> u;
    for (const auto& s : cuts) {
        bool match = false;
        for (const auto& existing : u) {
            if ((getDist(s.p1, existing.p1) < EPS && getDist(s.p2, existing.p2) < EPS) ||
                (getDist(s.p1, existing.p2) < EPS && getDist(s.p2, existing.p1) < EPS)) {
                match = true;
                break;
            }
        }
        if (!match) {
            u.push_back(s);
        }
    }
    return u.size();
}

// Find allowed reflection symmetry axes based on paper polygon geometry
vector<LineEq> getAxes(const vector<Pt>& poly) {
    vector<LineEq> axes;
    int n = poly.size();

    if (n == 4) {
        double s0 = getDist(poly[0], poly[1]);
        double s1 = getDist(poly[1], poly[2]);
        bool isSquare = abs(s0 - s1) < EPS;

        // Midline 1
        Pt m01 = {(poly[0].x + poly[1].x) / 2.0, (poly[0].y + poly[1].y) / 2.0};
        Pt m23 = {(poly[2].x + poly[3].x) / 2.0, (poly[2].y + poly[3].y) / 2.0};
        axes.push_back(lineFromPoints(m01, m23));

        // Midline 2
        Pt m12 = {(poly[1].x + poly[2].x) / 2.0, (poly[1].y + poly[2].y) / 2.0};
        Pt m30 = {(poly[3].x + poly[0].x) / 2.0, (poly[3].y + poly[0].y) / 2.0};
        axes.push_back(lineFromPoints(m12, m30));

        // Squares also have 2 diagonal symmetry axes
        if (isSquare) {
            axes.push_back(lineFromPoints(poly[0], poly[2]));
            axes.push_back(lineFromPoints(poly[1], poly[3]));
        }
    } else if (n == 3) {
        // Isosceles right triangle: 1 symmetry axis connecting right angle to hypotenuse midpoint
        for (int i = 0; i < 3; i++) {
            Pt prev = poly[(i - 1 + 3) % 3];
            Pt cur = poly[i];
            Pt next = poly[(i + 1) % 3];

            double dotVal = (prev.x - cur.x) * (next.x - cur.x) + (prev.y - cur.y) * (next.y - cur.y);
            if (abs(dotVal) < EPS) {
                Pt mHyp = {(prev.x + next.x) / 2.0, (prev.y + next.y) / 2.0};
                axes.push_back(lineFromPoints(cur, mHyp));
                break;
            }
        }
    }
    return axes;
}

// Recursive search to find the minimum effort (folds + distinct cuts)
int minEffort(const vector<Pt>& poly, const vector<Seg>& cuts, int folds) {
    int curUnique = countUnique(cuts);
    int ans = folds + curUnique;

    // Prune search depth to prevent unnecessary folding
    if (folds >= 4) {
        return ans;
    }

    vector<LineEq> axes = getAxes(poly);

    for (const auto& line : axes) {
        bool validFold = true;
        // Verify fold line does not intersect the relative interior of any cut
        for (const auto& s : cuts) {
            double d1 = line.a * s.p1.x + line.b * s.p1.y + line.c;
            double d2 = line.a * s.p2.x + line.b * s.p2.y + line.c;

            if ((d1 > EPS && d2 < -EPS) || (d1 < -EPS && d2 > EPS)) {
                validFold = false;
                break;
            }
            if (abs(d1) < EPS && abs(d2) < EPS) {
                validFold = false;
                break;
            }
        }

        if (!validFold) continue;

        // Reflect cuts from negative side onto the positive side
        vector<Seg> nextCuts;
        for (const auto& s : cuts) {
            Pt mid = {(s.p1.x + s.p2.x) / 2.0, (s.p1.y + s.p2.y) / 2.0};
            double dm = line.a * mid.x + line.b * mid.y + line.c;
            if (dm < -EPS) {
                nextCuts.push_back({reflectPoint(s.p1, line), reflectPoint(s.p2, line)});
            } else {
                nextCuts.push_back(s);
            }
        }

        // Clip the paper polygon along the fold line
        vector<Pt> nextPoly = clipPoly(poly, line);
        if (nextPoly.size() == 3 || nextPoly.size() == 4) {
            ans = min(ans, minEffort(nextPoly, nextCuts, folds + 1));
        }
    }

    return ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N;
    while (cin >> N) {
        vector<Seg> allSegs(N);
        for (int i = 0; i < N; i++) {
            cin >> allSegs[i].p1.x >> allSegs[i].p1.y >> allSegs[i].p2.x >> allSegs[i].p2.y;
        }

        vector<Pt> squarePoly;
        vector<Seg> cutSegs;
        bool found = false;

        // Find the 4 segments forming the closed square boundary
        for (int i = 0; i < N && !found; i++) {
            for (int j = i + 1; j < N && !found; j++) {
                for (int k = j + 1; k < N && !found; k++) {
                    for (int l = k + 1; l < N && !found; l++) {
                        vector<Seg> cand = {allSegs[i], allSegs[j], allSegs[k], allSegs[l]};
                        vector<Pt> pts;
                        for (auto& s : cand) {
                            pts.push_back(s.p1);
                            pts.push_back(s.p2);
                        }

                        vector<Pt> uniquePts;
                        for (auto& p : pts) {
                            bool exists = false;
                            for (auto& u : uniquePts) {
                                if (getDist(p, u) < 1e-4) {
                                    exists = true;
                                    break;
                                }
                            }
                            if (!exists) uniquePts.push_back(p);
                        }

                        if (uniquePts.size() != 4) continue;

                        vector<vector<int>> adj(4);
                        for (auto& s : cand) {
                            int idx1 = -1, idx2 = -1;
                            for (int m = 0; m < 4; m++) {
                                if (getDist(s.p1, uniquePts[m]) < 1e-4) idx1 = m;
                                if (getDist(s.p2, uniquePts[m]) < 1e-4) idx2 = m;
                            }
                            if (idx1 != -1 && idx2 != -1 && idx1 != idx2) {
                                adj[idx1].push_back(idx2);
                                adj[idx2].push_back(idx1);
                            }
                        }

                        bool validDeg = true;
                        for (int m = 0; m < 4; m++) {
                            if (adj[m].size() != 2) validDeg = false;
                        }
                        if (!validDeg) continue;

                        vector<int> cycle = {0, adj[0][0]};
                        for (int m = 0; m < 2; m++) {
                            int nxt = (adj[cycle.back()][0] != cycle[cycle.size() - 2]) ? adj[cycle.back()][0] : adj[cycle.back()][1];
                            cycle.push_back(nxt);
                        }

                        vector<Pt> curPoly = {uniquePts[cycle[0]], uniquePts[cycle[1]], uniquePts[cycle[2]], uniquePts[cycle[3]]};
                        double s0 = getDist(curPoly[0], curPoly[1]);
                        double s1 = getDist(curPoly[1], curPoly[2]);
                        double s2 = getDist(curPoly[2], curPoly[3]);
                        double s3 = getDist(curPoly[3], curPoly[0]);
                        double d1 = getDist(curPoly[0], curPoly[2]);
                        double d2 = getDist(curPoly[1], curPoly[3]);

                        // Check square geometry: equal edges and equal diagonals
                        if (abs(s0 - s1) < 1e-3 && abs(s1 - s2) < 1e-3 && abs(s2 - s3) < 1e-3 && abs(d1 - d2) < 1e-3 && s0 > 1e-3) {
                            // Ensure counter-clockwise vertex orientation
                            double signedArea = 0;
                            for (int m = 0; m < 4; m++) {
                                signedArea += curPoly[m].x * curPoly[(m + 1) % 4].y - curPoly[(m + 1) % 4].x * curPoly[m].y;
                            }
                            if (signedArea < 0) {
                                reverse(curPoly.begin(), curPoly.end());
                            }
                            squarePoly = curPoly;

                            // The other N - 4 segments are the required cuts
                            for (int m = 0; m < N; m++) {
                                if (m != i && m != j && m != k && m != l) {
                                    cutSegs.push_back(allSegs[m]);
                                }
                            }
                            found = true;
                        }
                    }
                }
            }
        }

        cout << minEffort(squarePoly, cutSegs, 0) << "\n";
    }

    return 0;
}
