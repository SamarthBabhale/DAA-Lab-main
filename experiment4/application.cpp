#include <iostream>
#include <vector>
#include <queue>
#include <functional>
using namespace std;

int optimalMerge(vector<int>& files) {
    priority_queue<int, vector<int>, greater<int>> minHeap(files.begin(), files.end());
    int totalCost = 0;

    while (minHeap.size() > 1) {
        int first = minHeap.top(); minHeap.pop();
        int second = minHeap.top(); minHeap.pop();

        int cost = first + second;
        totalCost += cost;
        minHeap.push(cost);
    }
    return totalCost;
}

int main() {
    int n;
    cout << "=== Smart File Merger ===\n";
    cout << "Enter number of files to merge: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid input. Number of files must be positive.\n";
        return 0;
    }

    vector<int> files(n);
    cout << "\nEnter the size of each file (in MB):\n";
    for (int i = 0; i < n; i++) {
        cout << "File " << i + 1 << ": ";
        cin >> files[i];
    }

    int result = optimalMerge(files);
    cout << "\n💾 Minimum total cost of merging all files = " << result << " MB operations\n";
    cout << "✅ This represents the least total data processed while merging efficiently.\n";

    cout << "\nTip: Always merge smaller files first for minimal processing time!\n";
    return 0;
}
