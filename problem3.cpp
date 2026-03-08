#include <iostream>
using namespace std;

// O(n)
int linearSearch(int* arr, int n, int target) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == target)
            return i;
    }
    return -1;
}

// O(log n)
int binarySearch(int* arr, int n, int target) {
    int lo = 0;
    int hi = n - 1;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;

        if (arr[mid] == target)
            return mid;
        else if (arr[mid] < target)
            lo = mid + 1;
        else
            hi = mid - 1;
    }

    return -1;
}

// O(n)
int* generateSortedArray(int n) {
    int* arr = new int[n];

    for (int i = 0; i < n; i++) {
        arr[i] = 2 * i;   // distinct sorted values
    }

    return arr;
}

int main() {

    int sizes[3] = {10, 100, 1000};

    for (int s = 0; s < 3; s++) {

        int n = sizes[s];
        cout << "Array size: " << n << endl;

        int* arr = generateSortedArray(n);

        // existing value (middle element)
        int existing = arr[n / 2];

        int linIndex = linearSearch(arr, n, existing);
        int binIndex = binarySearch(arr, n, existing);

        cout << "Search existing value (" << existing << ")" << endl;
        cout << "Linear Search index: " << linIndex << endl;
        cout << "Binary Search index: " << binIndex << endl;

        // value that does not exist
        int notExist = -1;

        linIndex = linearSearch(arr, n, notExist);
        binIndex = binarySearch(arr, n, notExist);

        cout << "Search non-existing value (" << notExist << ")" << endl;
        cout << "Linear Search index: " << linIndex << endl;
        cout << "Binary Search index: " << binIndex << endl;

        delete[] arr;
    }

    return 0;
}