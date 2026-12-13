#include <bits/stdc++.h>
using namespace std;

/**
 * Shortest Path in Directed Acyclic Graph (DAG)
 * 
 * Algorithm:
 * 1. Build an adjacency list: node -> {neighbor, weight}.
 * 2. Find Topological Ordering using DFS (or Kahn's BFS).
 * 3. Initialize distance array with INF (1e9) and set dist[src] = 0.
 * 4. Relax edges for each vertex in topological order.
 *    Because nodes are processed in topological order, by the time we process node 'u',
 *    all incoming paths to 'u' have already been evaluated and dist[u] is optimal.
 * 5. Convert any unreachable vertices (dist[i] == INF) to -1.
 * 
 * Time Complexity:  O(V + E)
 * Space Complexity: O(V + E)
 */
class Solution
{
private:
    // Helper function to perform DFS and record topological order in a stack
    static void dfs(int node, const vector<vector<pair<int, int>>> &adj, vector<int> &visited, stack<int> &topo)
    {
        visited[node] = 1;

        for (const auto &edge : adj[node])
        {
            int nextNode = edge.first;
            if (!visited[nextNode])
            {
                dfs(nextNode, adj, visited, topo);
            }
        }

        // Push current node to stack after all its descendants are processed
        topo.push(node);
    }

public:
    /**
     * Computes shortest path from 'src' to all other vertices in a weighted DAG.
     * @param V     Number of vertices (0 to V - 1)
     * @param E     Number of edges
     * @param edges Directed weighted edges: {u, v, weight}
     * @param src   Source vertex (default = 0)
     * @return      Array of shortest distances (-1 for unreachable nodes)
     */
    static vector<int> shortestPath(int V, int E, const vector<vector<int>> &edges, int src = 0)
    {
        // Step 1: Construct adjacency list
        vector<vector<pair<int, int>>> adj(V);
        for (const auto &edge : edges)
        {
            int from = edge[0];
            int to = edge[1];
            int weight = edge[2];
            adj[from].push_back({to, weight});
        }

        // Step 2: Compute Topological Sort of the DAG
        vector<int> visited(V, 0);
        stack<int> topo;
        for (int node = 0; node < V; node++)
        {
            if (!visited[node])
            {
                dfs(node, adj, visited, topo);
            }
        }

        // Step 3: Initialize distance array
        const int INF = 1e9;
        vector<int> dist(V, INF);
        dist[src] = 0;

        // Step 4: Relax edges according to topological order
        while (!topo.empty())
        {
            int node = topo.top();
            topo.pop();

            // Skip nodes that cannot be reached from the source
            if (dist[node] == INF)
            {
                continue;
            }

            for (const auto &edge : adj[node])
            {
                int nextNode = edge.first;
                int weight = edge.second;

                if (dist[node] + weight < dist[nextNode])
                {
                    dist[nextNode] = dist[node] + weight;
                }
            }
        }

        // Step 5: Mark unreachable vertices as -1
        for (int node = 0; node < V; node++)
        {
            if (dist[node] == INF)
            {
                dist[node] = -1;
            }
        }

        return dist;
    }
};

int main()
{
    int V = 6;
    int E = 7;
    vector<vector<int>> edges = {
        {0, 1, 2},
        {0, 4, 1},
        {4, 5, 4},
        {4, 2, 2},
        {1, 2, 3},
        {2, 3, 6},
        {5, 3, 1}
    };

    int src = 0;
    // Calling the static method directly via class name
    vector<int> distances = Solution::shortestPath(V, E, edges, src);

    cout << "Shortest distances from source node " << src << ":\n";
    for (int i = 0; i < V; i++)
    {
        cout << "Node " << i << ": " << distances[i] << "\n";
    }

    return 0;
}
