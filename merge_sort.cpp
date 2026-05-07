#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

// ---------------- MERGE HELPER ----------------
void merge(vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<int> L(n1), R(n2);

    for(int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for(int i = 0; i < n2; i++)
        R[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = left;
    while(i < n1 && j < n2) {
        if(L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    while(i < n1) arr[k++] = L[i++];
    while(j < n2) arr[k++] = R[j++];
}

// ---------------- SEQUENTIAL MERGE SORT ----------------
void sequentialMergeSort(vector<int>& arr, int left, int right) {
    if(left < right) {
        int mid = (left + right) / 2;
        sequentialMergeSort(arr, left, mid);
        sequentialMergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// ---------------- PARALLEL MERGE SORT ----------------
void parallelMergeSort(vector<int>& arr, int left, int right, int depth = 0) {
    if(left < right) {
        int mid = (left + right) / 2;

        if(depth < 4) {
            // Spawn tasks for left and right halves
            #pragma omp task shared(arr)
            parallelMergeSort(arr, left, mid, depth + 1);

            #pragma omp task shared(arr)
            parallelMergeSort(arr, mid + 1, right, depth + 1);

            #pragma omp taskwait  // Wait for both halves before merging
        } else {
            // Fall back to sequential beyond depth limit
            sequentialMergeSort(arr, left, mid);
            sequentialMergeSort(arr, mid + 1, right);
        }

        merge(arr, left, mid, right);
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
    cout << "        MERGE SORT            " << endl;
    cout << "==============================" << endl;
    cout << "Threads available: " << omp_get_max_threads() << endl;
    printArray(data, "Original Array");
    cout << endl;

    // Sequential Merge Sort
    t_start = omp_get_wtime();
    sequentialMergeSort(arr1, 0, arr1.size() - 1);
    t_end = omp_get_wtime();
    cout << "Sequential Merge Sort Time: " << (t_end - t_start) << " seconds" << endl;
    printArray(arr1, "Sorted Array ");

    cout << endl;

    // Parallel Merge Sort
    t_start = omp_get_wtime();
    #pragma omp parallel
    {
        #pragma omp single  // Only one thread initiates the task tree
        parallelMergeSort(arr2, 0, arr2.size() - 1);
    }
    t_end = omp_get_wtime();
    cout << "Parallel Merge Sort Time:   " << (t_end - t_start) << " seconds" << endl;
    printArray(arr2, "Sorted Array ");

    return 0;
}
