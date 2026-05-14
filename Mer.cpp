#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

void simpleMerge(vector<int>& arr, int left, int mid, int right) {
    vector<int> temp(right - left + 1);
    
    int i = left, j = mid + 1, k = 0;
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j])
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }
    
    while (i <= mid) 
        temp[k++] = arr[i++];
    while (j <= right) 
        temp[k++] = arr[j++];
    
    for (int p = 0; p < temp.size(); p++)
        arr[left + p] = temp[p];
}

void parallelMergeSort(vector<int>& arr, int left, int right) {
    if (left >= right) return;
    
    int mid = (left + right) / 2;
    
    #pragma omp parallel sections
    {
        #pragma omp section
        parallelMergeSort(arr, left, mid);
        
        #pragma omp section
        parallelMergeSort(arr, mid + 1, right);
    }
    
    simpleMerge(arr, left, mid, right);
}

void sequentialMergeSort(vector<int>& arr, int left, int right) {
    if (left >= right) return;
    
    int mid = (left + right) / 2;
    
    sequentialMergeSort(arr, left, mid);
    sequentialMergeSort(arr, mid + 1, right);
    
    simpleMerge(arr, left, mid, right);
}

int main() {
    int n;
    cout << "enter total no of elements=>";
    cin >> n;
    
    vector<int> arr(n);
    cout << "enter elements=>\n";
    for (int i = 0; i < n; i++) cin >> arr[i];
    
    vector<int> arrParallel = arr;
    vector<int> arrSequential = arr;
    
    double start;
    
    // Parallel Merge Sort
    start = omp_get_wtime();
    parallelMergeSort(arrParallel, 0, n - 1);
    double parallelTime = omp_get_wtime() - start;
    
    // Sequential Merge Sort
    start = omp_get_wtime();
    sequentialMergeSort(arrSequential, 0, n - 1);
    double sequentialTime = omp_get_wtime() - start;
    
    // Print sorted array
    cout << "\nsorted array is=>\n";
    for (int i = 0; i < n; i++) cout << arrParallel[i] << "\n";
    
    // Performance analysis
    cout << "\nPerformance Analysis:\n";
    cout << "Sequential Time: " << sequentialTime << " seconds\n";
    cout << "Parallel Time: " << parallelTime << " seconds\n";
    cout << "Speedup/Slowdown: " << sequentialTime / parallelTime << "x\n";
    
    return 0;
}
