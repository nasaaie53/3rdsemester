#include <iostream>
using namespace std;

// Function to swap two elements
void swap(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

// Function to partition the array around a pivot
int partition(int array[], int first, int last) {
    int pivot = array[first];
    int bottom = first + 1;
    int top = last;

    while (true) {

        // Move top pointer left
        while (top >= bottom && array[top] > pivot) {
            top--;
        }

        // Move bottom pointer right
        while (bottom <= top && array[bottom] < pivot) {
            bottom++;
        }

        // Check if pointers have crossed
        if (bottom >= top) {
            break;
        }

        // Swap elements
        swap(array[bottom], array[top]);
    }

    // Place pivot in correct position
    swap(array[first], array[top]);

    // Print current state after partitioning
    cout << "After partitioning with pivot " << pivot << ":\n";

    for (int i = first; i <= last; i++) {
        if (i == top) {
            cout << "[" << array[i] << "] ";
        }
        else {
            cout << array[i] << " ";
        }
    }

    cout << "\n\n";

    return top;
}

// Recursive function to apply Quick Sort
void quickSort(int array[], int first, int last) {
    if (first < last) {

        int cut = partition(array, first, last);

        cout << "Subarray sorting: ["
             << first << ", " << cut - 1
             << "] and ["
             << cut + 1 << ", " << last
             << "]\n\n";

        // Sort left half
        quickSort(array, first, cut - 1);

        // Sort right half
        quickSort(array, cut + 1, last);
    }
}

// Helper function to display the array
void displayArray(int array[], int size) {
    for (int i = 0; i < size; i++) {
        cout << array[i] << " ";
    }
    cout << endl;
}

int main() {
    int arrayT[] = {
        12, 9, 20, 18, 7, 5,
        15, 17, 11, 25, 30, 35
    };

    int size = sizeof(arrayT) / sizeof(arrayT[0]);

    cout << "Original array:\n";
    displayArray(arrayT, size);

    quickSort(arrayT, 0, size - 1);

    cout << "\nSorted array:\n";
    displayArray(arrayT, size);

    system("pause");

    return 0;
}