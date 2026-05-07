#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

// ---------------- SEQUENTIAL BUBBLE SORT ----------------
void sequentialBubbleSort(vector<int>& arr) {
    int n = arr.size();
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n - i - 1; j++) {
            if(arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// ---------------- PARALLEL BUBBLE SORT (Odd-Even) ----------------
void parallelBubbleSort(vector<int>& arr) {
    int n = arr.size();
    for(int i = 0; i < n; i++) {
        // Even phase
        #pragma omp parallel for shared(arr)
        for(int j = 0; j < n - 1; j += 2) {
            if(arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
        // Odd phase
        #pragma omp parallel for shared(arr)
        for(int j = 1; j < n - 1; j += 2) {
            if(arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// ---------------- UTILITY ----------------
void printArray(const vector<int>& arr, const string& label) {
    cout << label << ": ";
    for(int x : arr)
        cout << x << " ";
    cout << endl;
}

// ---------------- MAIN ----------------
int main() {
    vector<int> data = {45, 23, 89, 12, 78, 34, 56, 90, 11, 67};

    vector<int> arr1 = data;
    vector<int> arr2 = data;

    double t_start, t_end;

    cout << "==============================" << endl;
    cout << "       BUBBLE SORT            " << endl;
    cout << "==============================" << endl;
    cout << "Threads available: " << omp_get_max_threads() << endl;
    printArray(data, "Original Array");
    cout << endl;

    // Sequential Bubble Sort
    t_start = omp_get_wtime();
    sequentialBubbleSort(arr1);
    t_end = omp_get_wtime();
    cout << "Sequential Bubble Sort Time: " << (t_end - t_start) << " seconds" << endl;
    printArray(arr1, "Sorted Array ");

    cout << endl;

    // Parallel Bubble Sort
    t_start = omp_get_wtime();
    parallelBubbleSort(arr2);
    t_end = omp_get_wtime();
    cout << "Parallel Bubble Sort Time:   " << (t_end - t_start) << " seconds" << endl;
    printArray(arr2, "Sorted Array ");

    return 0;
}
