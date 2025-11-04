#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int optimalBST(vector<int> freq, int n) {
    vector<vector<int>> cost(n, vector<int>(n, 0));

    for (int i = 0; i < n; i++)
        cost[i][i] = freq[i];

    for (int L = 2; L <= n; L++) {
        for (int i = 0; i <= n - L; i++) {
            int j = i + L - 1;
            cost[i][j] = INT_MAX;

            int sum = 0;
            for (int s = i; s <= j; s++) sum += freq[s];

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
    cout << "📘 Smart Dictionary Search Optimizer\n";
    cout << "------------------------------------\n";
    cout << "Enter number of words in dictionary: ";
    cin >> n;

    vector<string> words(n);
    vector<int> freq(n);

    cout << "\nEnter words in sorted order (like in a dictionary):\n";
    for (int i = 0; i < n; i++) cin >> words[i];

    cout << "\nEnter number of daily searches for each word:\n";
    for (int i = 0; i < n; i++) cin >> freq[i];

    int minCost = optimalBST(freq, n);

    cout << "\n✅ Minimum total search cost for your dictionary = " << minCost << endl;
    cout << "💡 Your app will now search most frequent words faster!\n";

    return 0;
}
