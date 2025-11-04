#include <iostream>
using namespace std;

#define INF 9999999

int main() {
    int n;
    cout << "=== Electric Grid Cost Planner ===\n";
    cout << "Enter number of areas (nodes): ";
    cin >> n;

    int cost[10][10];
    cout << "\nEnter cost matrix (0 if no connection):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> cost[i][j];
            if (cost[i][j] == 0)
                cost[i][j] = INF;
        }
    }

    int visited[10] = {0};
    visited[0] = 1;
    int edges = 0, totalCost = 0;

    cout << "\nSelected Power Lines:\n";
    cout << "Area1 - Area2 : Cost\n";
    cout << "--------------------------------\n";

    while (edges < n - 1) {
        int min = INF, a = -1, b = -1;
        for (int i = 0; i < n; i++) {
            if (visited[i]) {
                for (int j = 0; j < n; j++) {
                    if (!visited[j] && cost[i][j] < min) {
                        min = cost[i][j];
                        a = i;
                        b = j;
                    }
                }
            }
        }

        cout << a << " - " << b << " : " << min << endl;
        totalCost += min;
        visited[b] = 1;
        edges++;
    }

    cout << "\n⚡ Minimum Total Grid Cost = " << totalCost << endl;
    cout << "✅ Power lines connected all areas efficiently.\n";
    return 0;
}
