#include <bits/stdc++.h>
using namespace std;

/*
---------------------------------------------
🔹 Optimized Quick Sort Implementation
---------------------------------------------
Features:
✅ Randomized pivot selection (reduces worst-case)
✅ Tail recursion optimization
✅ Hybrid with Insertion Sort for small partitions
✅ Clean, modular, and well-documented code
---------------------------------------------
Time Complexity: O(n log n) average | O(n^2) worst-case (very rare due to randomization)
Space Complexity: O(log n) recursion stack
---------------------------------------------
*/

// 🧩 Threshold to switch to insertion sort
const int INSERTION_SORT_THRESHOLD = 10;

// ---------------------------------------------
// Insertion Sort (for small arrays)
// ---------------------------------------------
void insertionSort(vector<int>& arr, int left, int right) {
    for (int i = left + 1; i <= right; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= left && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

// ---------------------------------------------
// Partition Function (Lomuto scheme)
// ---------------------------------------------
int partitionL(vector<int>& arr, int left, int right) {
    // Randomized pivot selection
    int pivotIndex = left + rand() % (right - left + 1);
    swap(arr[pivotIndex], arr[right]);
    int pivot = arr[right];

    int i = left;
    for (int j = left; j < right; ++j) {
        if (arr[j] <= pivot)
            swap(arr[i++], arr[j]);
    }
    swap(arr[i], arr[right]);
    return i;
}

// ---------------------------------------------
// Optimized QuickSort (Tail Recursion Reduced)
// ---------------------------------------------
void quickSort(vector<int>& arr, int left, int right) {
    while (left < right) {
        // Use insertion sort for small subarrays
        if (right - left < INSERTION_SORT_THRESHOLD) {
            insertionSort(arr, left, right);
            break;
        }

        int pivotIndex = partitionL(arr, left, right);

        // Recurse on smaller half first (reduces recursion depth)
        if (pivotIndex - left < right - pivotIndex) {
            quickSort(arr, left, pivotIndex - 1);
            left = pivotIndex + 1;
        } else {
            quickSort(arr, pivotIndex + 1, right);
            right = pivotIndex - 1;
        }
    }
}

// ---------------------------------------------
// Utility to print array
// ---------------------------------------------
void printArray(const vector<int>& arr) {
    for (int x : arr) cout << x << " ";
    cout << "\n";
}

// ---------------------------------------------
// Main Function
// ---------------------------------------------
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    srand((unsigned)time(nullptr)); // Random seed

    vector<int> arr = {9, 3, 7, 1, 4, 8, 2};

    cout << "🧮 Original Array:\n";
    printArray(arr);

    quickSort(arr, 0, arr.size() - 1);

    cout << "\n✅ Sorted Array:\n";
    printArray(arr);

    return 0;
}
