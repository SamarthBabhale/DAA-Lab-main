#include <iostream>
#include <string>
#include <limits>
using namespace std;

struct Student {
    int rollNo;
    string name;
    string studentClass;
};

int binarySearch(Student arr[], int n, int roll) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid].rollNo == roll) return mid;
        else if (arr[mid].rollNo < roll) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

int main() {
    int n;

    cout << "=== Smart Student Finder ===\n";

    while (true) {
        cout << "Enter number of students: ";
        if (cin >> n && n > 0) break;
        else {
            cout << "Invalid input! Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    Student* s = new Student[n];

    cout << "\nEnter student details (sorted by Roll No):\n";
    for (int i = 0; i < n; i++) {
        while (true) {
            cout << "Roll No: ";
            if (cin >> s[i].rollNo) break;
            else {
                cout << "Please enter a valid number for Roll No.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }

        cout << "Name: ";
        cin >> s[i].name;
        cout << "Class: ";
        cin >> s[i].studentClass;
    }

    int roll;
    while (true) {
        cout << "\nEnter roll number to search: ";
        if (cin >> roll) break;
        else {
            cout << "Invalid input! Please enter a numeric roll number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    int pos = binarySearch(s, n, roll);

    if (pos == -1)
        cout << "\nStudent not found!\n";
    else
        cout << "\nStudent Found!\nName: " << s[pos].name
             << "\nClass: " << s[pos].studentClass << endl;

    delete[] s;
    cout << "\nThank you for using Smart Student Finder!\n";
    return 0;
}
