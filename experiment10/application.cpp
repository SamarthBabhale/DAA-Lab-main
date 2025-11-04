#include <iostream>
#include <vector>
using namespace std;

// Check if the current subject can be assigned to a given time slot
bool isSafe(int subject, int slot, vector<vector<int>>& conflict, vector<int>& schedule) {
    for (int i = 0; i < subject; i++) {
        // If both subjects share students and have same time slot → conflict
        if (conflict[subject][i] && schedule[i] == slot)
            return false;
    }
    return true;
}

// Backtracking function to assign time slots
bool solveSchedule(int subject, int totalSubjects, int totalSlots,
                   vector<vector<int>>& conflict, vector<int>& schedule) {
    // If all subjects are scheduled successfully
    if (subject == totalSubjects)
        return true;

    // Try assigning each slot
    for (int slot = 1; slot <= totalSlots; slot++) {
        if (isSafe(subject, slot, conflict, schedule)) {
            schedule[subject] = slot;
            if (solveSchedule(subject + 1, totalSubjects, totalSlots, conflict, schedule))
                return true;
            schedule[subject] = 0; // backtrack
        }
    }
    return false;
}

int main() {
    int totalSubjects = 4; // Like 4 queens
    int totalSlots = 3;    // Number of available time slots

    // Conflict matrix: 1 means both subjects share common students
    vector<vector<int>> conflict = {
        {0, 1, 1, 0},
        {1, 0, 0, 1},
        {1, 0, 0, 1},
        {0, 1, 1, 0}
    };

    vector<int> schedule(totalSubjects, 0);

    if (solveSchedule(0, totalSubjects, totalSlots, conflict, schedule)) {
        cout << "✅ Exam Schedule (Subject → Slot):\n";
        for (int i = 0; i < totalSubjects; i++)
            cout << "Subject " << i + 1 << " → Slot " << schedule[i] << endl;
    } else {
        cout << "❌ No valid scheduling possible!\n";
    }

    return 0;
}
