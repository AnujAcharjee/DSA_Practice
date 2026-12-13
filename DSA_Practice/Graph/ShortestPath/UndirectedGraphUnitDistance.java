package DSA_Practice.Graph.ShortestPath;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Queue;

/**
 * Shortest Path in an Undirected Graph with Unit Weights (Unit Distance)
 * 
 * Algorithm: Breadth-First Search (BFS)
 * 
 * Why BFS works:
 * Since all edges have an equal unit weight (1), BFS naturally explores the graph
 * in increasing order of distance (level-by-level). The first time a node is visited,
 * the distance to it is guaranteed to be the shortest path.
 * 
 * Time Complexity:  O(V + 2E) = O(V + E)
 * Space Complexity: O(V + 2E) for adjacency list + O(V) for queue and distance array
 */
public class UndirectedGraphUnitDistance {

    /**
     * Finds shortest distance from source vertex 'src' to all vertices.
     * 
     * @param edges 2D array of undirected edges where each edge is [u, v]
     * @param n     Number of vertices (0 to n - 1)
     * @param m     Number of edges
     * @param src   Source vertex
     * @return int[] array of size n with shortest distances (-1 if unreachable)
     */
    public static int[] shortestPath(int[][] edges, int n, int m, int src) {
        // Step 1: Create adjacency list for the undirected graph
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            adj.add(new ArrayList<>());
        }

        for (int i = 0; i < m; i++) {
            int u = edges[i][0];
            int v = edges[i][1];
            adj.get(u).add(v);
            adj.get(v).add(u);
        }

        // Step 2: Initialize distance array with -1 (representing unreachable/unvisited)
        int[] dist = new int[n];
        Arrays.fill(dist, -1);

        // Step 3: BFS queue initialization
        Queue<Integer> queue = new ArrayDeque<>();
        dist[src] = 0;
        queue.offer(src);

        // Step 4: BFS traversal (level-by-level)
        while (!queue.isEmpty()) {
            int node = queue.poll();

            for (int neighbor : adj.get(node)) {
                // If the neighbor hasn't been visited yet
                if (dist[neighbor] == -1) {
                    dist[neighbor] = dist[node] + 1;
                    queue.offer(neighbor);
                }
            }
        }

        return dist;
    }

    public static void main(String[] args) {
        int n = 9; // Vertices 0 to 8
        int m = 10; // 10 edges

        int[][] edges = {
            {0, 1},
            {0, 3},
            {3, 4},
            {4, 5},
            {5, 6},
            {1, 2},
            {2, 6},
            {6, 7},
            {7, 8},
            {6, 8}
        };

        int src = 0;
        int[] result = shortestPath(edges, n, m, src);

        System.out.println("Shortest distances from source node " + src + ":");
        for (int i = 0; i < n; i++) {
            System.out.println("Node " + i + " -> " + result[i]);
        }
    }
}
