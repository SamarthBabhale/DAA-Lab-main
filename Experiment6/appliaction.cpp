#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <unordered_map>
using namespace std;

typedef pair<int, int> pii; // (vertex, weight)

// Dijkstra's Algorithm
void dijkstra(int V, vector<vector<pii>> &adj, int src, int dest, vector<string> &cityNames) {
    vector<int> dist(V, INT_MAX);
    priority_queue<pii, vector<pii>, greater<pii>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();

        if (d > dist[u]) continue;

        for (auto edge : adj[u]) {
            int v = edge.first;
            int weight = edge.second;

            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.push({dist[v], v});
            }
        }
    }

    cout << "\n🚦 Shortest distance from " << cityNames[src] << " to " 
         << cityNames[dest] << " is: " << dist[dest] << " km\n";
}

int main() {
    int V = 5;
    vector<string> cityNames = {"Pune", "Mumbai", "Nashik", "Nagpur", "Aurangabad"};

    // Map city name to index
    unordered_map<string, int> cityIndex;
    for (int i = 0; i < V; i++) cityIndex[cityNames[i]] = i;

    vector<vector<pii>> adj(V);

    // Example roads (u, v, distance in km)
    adj[cityIndex["Pune"]].push_back({cityIndex["Mumbai"], 150});
    adj[cityIndex["Pune"]].push_back({cityIndex["Nashik"], 210});
    adj[cityIndex["Mumbai"]].push_back({cityIndex["Aurangabad"], 330});
    adj[cityIndex["Nashik"]].push_back({cityIndex["Aurangabad"], 190});
    adj[cityIndex["Aurangabad"]].push_back({cityIndex["Nagpur"], 470});

    cout << "Available Cities:\n";
    for (auto city : cityNames) cout << " - " << city << endl;

    string startCity, endCity;
    cout << "\nEnter your current location: ";
    getline(cin, startCity);
    cout << "Enter your destination: ";
    getline(cin, endCity);

    if (cityIndex.find(startCity) == cityIndex.end() || cityIndex.find(endCity) == cityIndex.end()) {
        cout << "❌ Invalid city name entered!\n";
        return 0;
    }

    int src = cityIndex[startCity];
    int dest = cityIndex[endCity];

    dijkstra(V, adj, src, dest, cityNames);

    return 0;
}
