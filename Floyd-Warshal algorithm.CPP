#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int INF = 1e9; // Large value representing infinity (avoids overflow)

void floydWarshall(int V, vector<vector<int>>& dist) {
    // k is the intermediate vertex
    for (int k = 0; k < V; ++k) {
        // i is the source vertex
        for (int i = 0; i < V; ++i) {
            // j is the destination vertex
            for (int j = 0; j < V; ++j) {
                // Only update if both intermediate paths are reachable
                if (dist[i][k] < INF && dist[k][j] < INF) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }

    // Optional: Check for negative weight cycles
    for (int i = 0; i < V; ++i) {
        if (dist[i][i] < 0) {
            cout << "Graph contains a negative weight cycle!\n";
            return;
        }
    }
}

int main() {
    int V = 4;
    // Initialize adjacency matrix (0 on diagonal, INF where no direct edge exists)
    vector<vector<int>> dist = {
        {0,   3,   INF, 5},
        {2,   0,   INF, 4},
        {INF, 1,   0,   INF},
        {INF, INF, 2,   0}
    };

    floydWarshall(V, dist);

    // Print the resulting shortest distance matrix
    cout << "Shortest distances between every pair of vertices:\n";
    for (int i = 0; i < V; ++i) {
        for (int j = 0; j < V; ++j) {
            if (dist[i][j] == INF)
                cout << "INF\t";
            else
                cout << dist[i][j] << "\t";
        }
        cout << "\n";
    }

    return 0;
}
