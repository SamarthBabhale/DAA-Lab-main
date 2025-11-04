#include <iostream>
#include <string>
using namespace std;

struct Product {
    int id;
    string name;
    float price;
};

void swap(Product* a, Product* b) {
    Product temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Product arr[], int low, int high) {
    float pivot = arr[high].price;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j].price <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(Product arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    int n;
    cout << "=== Product Price Sorter ===\n";
    cout << "Enter number of products: ";
    cin >> n;

    Product* p = new Product[n];

    cout << "\nEnter product details:\n";
    for (int i = 0; i < n; i++) {
        cout << "Product ID: ";
        cin >> p[i].id;
        cout << "Name: ";
        cin >> p[i].name;
        cout << "Price (₹): ";
        cin >> p[i].price;
    }

    quickSort(p, 0, n - 1);

    cout << "\n=== Products Sorted by Price (Low to High) ===\n";
    for (int i = 0; i < n; i++)
        cout << "ID: " << p[i].id << " | " << p[i].name << " | ₹" << p[i].price << endl;

    cout << "\nMost Expensive: " << p[n - 1].name << " - ₹" << p[n - 1].price << endl;
    delete[] p;
    return 0;
}
