#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
using namespace std;

struct Item {
    string name;
    int weight;
    int value;
};

// Function to calculate the maximum value using Dynamic Programming
int knapsackDP(int W, vector<Item> &items, vector<int> &chosen) {
    int n = items.size();
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    // Fill DP table
    for (int i = 1; i <= n; i++) {
        for (int w = 1; w <= W; w++) {
            if (items[i - 1].weight <= w)
                dp[i][w] = max(items[i - 1].value + dp[i - 1][w - items[i - 1].weight],
                               dp[i - 1][w]);
            else
                dp[i][w] = dp[i - 1][w];
        }
    }

    // Find which items are selected
    int w = W;
    for (int i = n; i > 0 && w > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            chosen.push_back(i - 1);
            w -= items[i - 1].weight;
        }
    }

    return dp[n][W];
}

int main() {
    cout << "=== Smart Travel Bag Optimizer ===\n";

    int W, n;
    cout << "Enter the maximum weight your bag can carry (in kg): ";
    cin >> W;

    cout << "Enter the number of items available: ";
    cin >> n;

    vector<Item> items(n);
    cout << "\nEnter item details:\n";
    cin.ignore(); // clear buffer

    for (int i = 0; i < n; i++) {
        cout << "\nItem " << i + 1 << " name: ";
        getline(cin, items[i].name);
        cout << "Weight (kg): ";
        cin >> items[i].weight;
        cout << "Value (₹): ";
        cin >> items[i].value;
        cin.ignore();
    }

    vector<int> chosen;
    int maxValue = knapsackDP(W, items, chosen);

    cout << "\n🎒 Maximum total value you can carry: ₹" << maxValue << endl;

    cout << "\nYou should pack these items:\n";
    cout << left << setw(20) << "Item Name" << setw(10) << "Weight" << setw(10) << "Value" << endl;
    cout << "------------------------------------------\n";

    for (int i : chosen)
        cout << left << setw(20) << items[i].name << setw(10) << items[i].weight << setw(10) << items[i].value << endl;

    cout << "\n💡 Tip: Pack lighter items with higher value first for best results!\n";
    cout << "Thanks for using Smart Travel Bag Optimizer!\n";

    return 0;
}
