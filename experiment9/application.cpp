#include <iostream>
#include <vector>
#include <climits>
using namespace std;

#define INF 99999

int minDistance(vector<int>& dist, vector<bool>& visited, int V) {
    int min = INF, min_index = -1;
    for (int v = 0; v < V; v++)
        if (!visited[v] && dist[v] <= min)
            min = dist[v], min_index = v;
    return min_index;
}

void dijkstra(vector<vector<int>>& graph, int src, int V, vector<string>& places) {
    vector<int> dist(V, INF);
    vector<bool> visited(V, false);
    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = minDistance(dist, visited, V);
        visited[u] = true;

        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] && dist[u] != INF &&
                dist[u] + graph[u][v] < dist[v])
                dist[v] = dist[u] + graph[u][v];
        }
    }

    cout << "\n📍 Shortest distances from " << places[src] << ":\n";
    for (int i = 0; i < V; i++) {
        if (dist[i] == INF)
            cout << "→ " << places[i] << ": No direct route.\n";
        else
            cout << "→ " << places[i] << ": " << dist[i] << " km\n";
    }
}

int main() {
    int V = 5;
    vector<string> places = {"Home", "Mall", "School", "Office", "Park"};

    vector<vector<int>> graph = {
        {0, 10, 0, 0, 5},
        {0, 0, 3, 0, 2},
        {0, 0, 0, 4, 0},
        {7, 0, 6, 0, 0},
        {0, 3, 9, 2, 0}
    };

    cout << "🚦 Smart City Route Finder 🚦\n";
    cout << "----------------------------------\n";
    cout << "Available locations:\n";
    for (int i = 0; i < V; i++)
        cout << i << ". " << places[i] << endl;

    int src;
    cout << "\nEnter your current location (index): ";
    cin >> src;

    if (src < 0 || src >= V) {
        cout << "Invalid location index!\n";
        return 0;
    }

    dijkstra(graph, src, V, places);

    cout << "\n✅ Tip: Choose the lowest distance route for faster travel!\n";
    cout << "Thanks for using Smart City Route Finder!\n";

    return 0;
}
