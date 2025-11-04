#include <iostream>
#include <vector>
using namespace std;

#define INF 99999  // A large number representing no direct path

void floydWarshall(vector<vector<int>>& dist, int V) {
    for (int k = 0; k < V; k++) {         // Pick all vertices as intermediate
        for (int i = 0; i < V; i++) {     // Pick all source vertices
            for (int j = 0; j < V; j++) { // Pick all destination vertices
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];
            }
        }
    }
}

int main() {
    int V = 4;
    vector<vector<int>> dist = {
        {0,   5,  INF, 10},
        {INF, 0,   3,  INF},
        {INF, INF, 0,   1},
        {INF, INF, INF, 0}
    };

    cout << "🚗 Smart City Route Optimizer\n";
    cout << "----------------------------------\n";

    floydWarshall(dist, V);

    cout << "📍Shortest distances between every pair of cities:\n";
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (dist[i][j] == INF)
                cout << "INF\t";
            else
                cout << dist[i][j] << "\t";
        }
        cout << endl;
    }

    return 0;
}
