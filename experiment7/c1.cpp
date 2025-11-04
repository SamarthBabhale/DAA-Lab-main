#include <iostream>
#include <vector>
#include <climits>
using namespace std;

// Function to find cost of Optimal BST
int optimalBST(vector<int> keys, vector<int> freq, int n) {
    vector<vector<int>> cost(n, vector<int>(n, 0));

    // Cost when tree contains only one key
    for (int i = 0; i < n; i++)
        cost[i][i] = freq[i];

    // L is chain length
    for (int L = 2; L <= n; L++) {
        for (int i = 0; i <= n - L + 1; i++) {
            int j = i + L - 1;
            cost[i][j] = INT_MAX;

            int sum = 0;
            for (int s = i; s <= j; s++) sum += freq[s];

            // Try making each key root
            for (int r = i; r <= j; r++) {
                int c = ((r > i) ? cost[i][r - 1] : 0) +
                        ((r < j) ? cost[r + 1][j] : 0) + sum;
                if (c < cost[i][j])
                    cost[i][j] = c;
            }
        }
    }
    return cost[0][n - 1];
}

int main() {
    int n;
    cout << "Enter number of keys (e.g., 4): ";
    cin >> n;

    vector<int> keys(n), freq(n);
    cout << "Enter keys (sorted order): ";
    for (int i = 0; i < n; i++) cin >> keys[i];

    cout << "Enter frequency of searches for each key: ";
    for (int i = 0; i < n; i++) cin >> freq[i];

    int cost = optimalBST(keys, freq, n);
    cout << "\nMinimum cost of Optimal BST = " << cost << endl;

    return 0;
}
