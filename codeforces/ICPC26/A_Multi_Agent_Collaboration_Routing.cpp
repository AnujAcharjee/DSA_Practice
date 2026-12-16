#include <bits/stdc++.h>
using namespace std;

using ll = long long;

constexpr double TIME_LIMIT = 4.5;
constexpr int MAXN = 505;

int N, M;
ll L0, B;

ll O[MAXN], pin[MAXN], pout[MAXN];
int L[MAXN], R[MAXN];

double Q[MAXN];
double S[MAXN][MAXN];
double Risk[MAXN][MAXN];

bool edge[MAXN][MAXN];

vector<int> adj[MAXN];
vector<int> pred[MAXN];

int indegree[MAXN];

double totalQ = 0;
ll fixedCost = 0;

mt19937 rng(712367);

auto startTime = chrono::steady_clock::now();

double elapsed() {
    return chrono::duration<double>(
        chrono::steady_clock::now() - startTime
    ).count();
}

double random01() {
    return generate_canonical<double, 53>(rng);
}

int randomInt(int l, int r) {
    return uniform_int_distribution<int>(l, r)(rng);
}

struct Metrics {
    ll cost = 0;
    double gain = 0;
    double risk = 0;
    int violation = 0;
};

vector<int> bestOrder;
double bestScore = -1e100;

int penalty(int u, int p) {
    if (p < L[u]) return L[u] - p;
    if (p > R[u]) return p - R[u];
    return 0;
}

Metrics evaluate(const vector<int>& a) {
    Metrics res;

    ll tokens = L0;

    for (int i = 0; i < N; i++) {
        int u = a[i];

        res.cost += pin[u] * tokens
                  + pout[u] * O[u];

        tokens += O[u];

        res.violation += penalty(u, i);

        if (i + 1 < N) {
            res.gain += S[u][a[i + 1]];
            res.risk += Risk[u][a[i + 1]];
        }
    }

    return res;
}

bool valid(const vector<int>& a) {
    if ((int)a.size() != N)
        return false;

    vector<int> pos(N, -1);

    ll cost = 0;
    ll tokens = L0;

    for (int i = 0; i < N; i++) {
        int u = a[i];

        if (u < 0 || u >= N || pos[u] != -1)
            return false;

        pos[u] = i;

        if (i < L[u] || i > R[u])
            return false;

        cost += pin[u] * tokens + pout[u] * O[u];
        tokens += O[u];
    }

    if (cost > B)
        return false;

    for (int u = 0; u < N; u++) {
        for (int v : adj[u]) {
            if (pos[u] >= pos[v])
                return false;
        }
    }

    return true;
}

double objective(const Metrics& m) {
    double quality = max(1e-15, totalQ + m.gain);

    return log(quality)
         - (double)m.cost / B
         - 0.002 * m.risk;
}

bool feasible(const Metrics& m) {
    return m.violation == 0 && m.cost <= B;
}

void saveBest(const vector<int>& a, const Metrics& m) {
    if (!feasible(m))
        return;

    double score = objective(m);

    if (bestOrder.empty() || score > bestScore) {
        if (valid(a)) {
            bestScore = score;
            bestOrder = a;
        }
    }
}

void propagateWindows() {
    vector<int> deg(indegree, indegree + N);
    vector<int> topo;

    queue<int> q;

    for (int i = 0; i < N; i++) {
        if (deg[i] == 0)
            q.push(i);
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        topo.push_back(u);

        for (int v : adj[u]) {
            L[v] = max(L[v], L[u] + 1);

            if (--deg[v] == 0)
                q.push(v);
        }
    }

    reverse(topo.begin(), topo.end());

    for (int u : topo) {
        for (int v : adj[u]) {
            R[u] = min(R[u], R[v] - 1);
        }
    }
}

// Multiple randomized topological constructions.
vector<int> constructOrder(int mode) {
    vector<int> deg(indegree, indegree + N);
    vector<bool> used(N, false);

    vector<int> order;
    order.reserve(N);

    double costWeight = 0.1 + random01() * 10;
    double deadlineWeight = 0.1 + random01() * 10;
    double gainWeight = random01() * 2;

    for (int p = 0; p < N; p++) {
        int chosen = -1;
        double best = 1e100;

        for (int u = 0; u < N; u++) {
            if (used[u] || deg[u] != 0)
                continue;

            double ratio = (double)O[u] / pin[u];

            double metric = 0;

            // Strongly discourage invalid positions.
            if (p < L[u])
                metric += 1e9 * (L[u] - p);

            if (p > R[u])
                metric -= 1e8 * (p - R[u]);

            int slack = R[u] - p;

            if (slack == 0)
                metric -= 1e7;

            if (mode == 0) {
                // Earliest deadline first.
                metric += slack * 1000 + ratio;
            }
            else if (mode == 1) {
                // Minimum token-cost preference.
                metric += ratio;
                metric += slack * 0.001;
            }
            else {
                metric += deadlineWeight * slack;
                metric += costWeight * ratio;

                if (!order.empty()) {
                    int prev = order.back();

                    metric -= gainWeight * S[prev][u];
                    metric += gainWeight * 100 * Risk[prev][u];
                }

                metric += random01() * 20;
            }

            if (metric < best) {
                best = metric;
                chosen = u;
            }
        }

        if (chosen == -1)
            return {};

        order.push_back(chosen);
        used[chosen] = true;

        for (int v : adj[chosen])
            deg[v]--;
    }

    return order;
}

// Checks whether swapping two agents preserves precedence.
bool legalSwap(const vector<int>& a, int i, int j) {
    if (i > j)
        swap(i, j);

    int u = a[i];
    int v = a[j];

    if (edge[u][v])
        return false;

    for (int k = i + 1; k < j; k++) {
        int w = a[k];

        if (edge[u][w] || edge[w][v])
            return false;
    }

    return true;
}

// Checks whether an insertion preserves precedence.
bool legalInsert(const vector<int>& a, int i, int j) {
    int u = a[i];

    if (i < j) {
        for (int k = i + 1; k <= j; k++) {
            if (edge[u][a[k]])
                return false;
        }
    }
    else {
        for (int k = j; k < i; k++) {
            if (edge[a[k]][u])
                return false;
        }
    }

    return true;
}

void insertMove(vector<int>& a, int i, int j) {
    if (i < j) {
        rotate(a.begin() + i,
               a.begin() + i + 1,
               a.begin() + j + 1);
    }
    else {
        rotate(a.begin() + j,
               a.begin() + i,
               a.begin() + i + 1);
    }
}

double energy(const Metrics& m,
              double windowWeight,
              double budgetWeight) {

    double over = max(
        0.0,
        (double)(m.cost - B) / B
    );

    return objective(m)
         - windowWeight * m.violation
         - budgetWeight * over;
}

void anneal(vector<int> a, double deadline) {
    if ((int)a.size() != N)
        return;

    Metrics cur = evaluate(a);

    saveBest(a, cur);

    double begin = elapsed();
    double duration = max(0.001, deadline - begin);

    double temp = 0.1;
    double windowWeight = 2.0;
    double budgetWeight = 20.0;

    int iteration = 0;

    while (true) {
        if ((iteration++ & 255) == 0) {
            double now = elapsed();

            if (now >= deadline)
                break;

            double progress = min(
                1.0,
                (now - begin) / duration
            );

            temp = 0.1 * pow(0.001, progress);

            windowWeight = 2.0 + 100.0 * progress;
            budgetWeight = 20.0 + 1000.0 * progress;
        }

        int i = randomInt(0, N - 1);
        int j;

        // Mix local and long-distance moves.
        if (randomInt(0, 99) < 65) {
            j = i + randomInt(-12, 12);
            j = max(0, min(N - 1, j));
        }
        else {
            j = randomInt(0, N - 1);
        }

        if (i == j)
            continue;

        bool doSwap = randomInt(0, 99) < 45;

        if (doSwap) {
            if (!legalSwap(a, i, j))
                continue;

            swap(a[i], a[j]);
        }
        else {
            if (!legalInsert(a, i, j))
                continue;

            insertMove(a, i, j);
        }

        Metrics nxt = evaluate(a);

        // Save feasible candidates independently.
        saveBest(a, nxt);

        double delta =
            energy(nxt, windowWeight, budgetWeight)
            - energy(cur, windowWeight, budgetWeight);

        bool accept =
            delta >= 0 ||
            random01() < exp(delta / temp);

        if (accept) {
            cur = nxt;
        }
        else {
            // Undo the move.
            if (doSwap)
                swap(a[i], a[j]);
            else
                insertMove(a, j, i);
        }
    }
}

double seedPenalty(const Metrics& m) {
    double over = max(
        0.0,
        (double)(m.cost - B) / B
    );

    return 100.0 * m.violation
         + 1000.0 * over
         - objective(m);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> L0 >> B;

    for (int i = 0; i < N; i++) {
        cin >> Q[i] >> O[i] >> pin[i] >> pout[i];

        totalQ += Q[i];

        fixedCost += pin[i] * L0
                   + pout[i] * O[i];
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cin >> S[i][j];
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cin >> Risk[i][j];
    }

    cin >> M;

    for (int i = 0; i < M; i++) {
        int u, v;
        cin >> u >> v;

        --u;
        --v;

        adj[u].push_back(v);
        pred[v].push_back(u);

        edge[u][v] = true;
        indegree[v]++;
    }

    for (int i = 0; i < N; i++) {
        cin >> L[i] >> R[i];

        --L[i];
        --R[i];
    }

    if (N == 1) {
        cout << 1 << '\n';
        return 0;
    }

    propagateWindows();

    vector<int> fallback;
    double fallbackPenalty = 1e100;

    vector<pair<double, vector<int>>> seeds;

    // Phase 1: Generate diverse initial solutions.
    for (int attempt = 0;
         attempt < 200 && elapsed() < 0.65;
         attempt++) {

        vector<int> a = constructOrder(attempt % 5);

        if ((int)a.size() != N)
            continue;

        Metrics m = evaluate(a);

        saveBest(a, m);

        double p = seedPenalty(m);

        seeds.push_back({p, a});

        if (p < fallbackPenalty) {
            fallbackPenalty = p;
            fallback = a;
        }
    }

    sort(seeds.begin(), seeds.end(),
        [](const auto& a, const auto& b) {
            return a.first < b.first;
        });

    // Phase 2: Find feasible solutions and optimize.
    int restart = 0;

    while (elapsed() < TIME_LIMIT) {
        vector<int> a;

        if (!bestOrder.empty() && restart % 3 != 0) {
            a = bestOrder;
        }
        else if (!seeds.empty()) {
            int limit = min(10, (int)seeds.size());

            a = seeds[restart % limit].second;
        }
        else {
            a = constructOrder(restart % 5);
        }

        double deadline = min(
            TIME_LIMIT,
            elapsed() + 0.45
        );

        anneal(a, deadline);

        restart++;
    }

    // Phase 3: Output the best independently validated route.
    vector<int> answer;

    if (!bestOrder.empty() && valid(bestOrder)) {
        answer = bestOrder;
    }
    else {
        answer = fallback;
    }

    for (int i = 0; i < (int)answer.size(); i++) {
        if (i)
            cout << ' ';

        cout << answer[i] + 1;
    }

    cout << '\n';

    return 0;
}