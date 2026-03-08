#include <iostream>
using namespace std;

struct DynArray {
    int* data;     // pointer to heap-allocated buffer
    int size;      // number of elements in use
    int capacity;  // total allocated slots
};

void initArray(DynArray& a) {
    a.capacity = 2;
    a.size = 0;
    a.data = new int[a.capacity];
}

void freeArray(DynArray& a) {
    delete[] a.data;
    a.data = nullptr;
    a.size = 0;
    a.capacity = 0;
}

void pushBack(DynArray& a, int value) {
    if (a.size == a.capacity) {
        int newCap = a.capacity * 2;
        int* newData = new int[newCap];

        for (int i = 0; i < a.size; i++) {
            newData[i] = a.data[i];
        }

        delete[] a.data;
        a.data = newData;
        a.capacity = newCap;
    }

    a.data[a.size] = value;
    a.size++;
}

void insertAt(DynArray& a, int index, int value) {
    if (a.size == a.capacity) {
        int newCap = a.capacity * 2;
        int* newData = new int[newCap];

        for (int i = 0; i < a.size; i++) {
            newData[i] = a.data[i];
        }

        delete[] a.data;
        a.data = newData;
        a.capacity = newCap;
    }

    for (int i = a.size; i > index; i--) {
        a.data[i] = a.data[i - 1];
    }

    a.data[index] = value;
    a.size++;
}

void removeAt(DynArray& a, int index) {
    for (int i = index; i < a.size - 1; i++) {
        a.data[i] = a.data[i + 1];
    }

    a.size--;
}

int getAt(const DynArray& a, int index) {
    return a.data[index];
}

void setAt(DynArray& a, int index, int value) {
    a.data[index] = value;
}

void printDynArr(const DynArray& a) {
    cout << "[";

    for (int i = 0; i < a.size; i++) {
        cout << a.data[i];
        if (i < a.size - 1) cout << ", ";
    }

    cout << "] (size=" << a.size << ", cap=" << a.capacity << ")\n";
}

int main() {
    DynArray arr;
    initArray(arr);

    // 1. pushBack until resize happens
    for (int i = 1; i <= 5; i++)
        pushBack(arr, i * 10);

    printDynArr(arr); 
    // [10, 20, 30, 40, 50] (size=5, cap=8)

    // 2. insertAt
    insertAt(arr, 2, 25);
    printDynArr(arr);
    // [10, 20, 25, 30, 40, 50] (size=6, cap=8)

    // 3. removeAt
    removeAt(arr, 0);
    printDynArr(arr);
    // [20, 25, 30, 40, 50] (size=5, cap=8)

    // 4. getAt / setAt
    cout << "Element at index 2: " << getAt(arr, 2) << "\n";

    setAt(arr, 2, 99);
    printDynArr(arr);
    // [20, 25, 99, 40, 50] (size=5, cap=8)

    freeArray(arr);

    return 0;
}
