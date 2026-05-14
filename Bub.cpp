#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

void parallelBubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0) {
            #pragma omp parallel for
            for (int j = 0; j < n - 1; j += 2)
                if (arr[j] > arr[j + 1]) 
                    swap(arr[j], arr[j + 1]);
        }
        else {
            #pragma omp parallel for
            for (int j = 1; j < n - 1; j += 2)
                if (arr[j] > arr[j + 1]) 
                    swap(arr[j], arr[j + 1]);
        }
    }
}

void sequentialBubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {  //outer pass
        for (int j = 0; j < n - i - 1; j++) {   // inner comparison
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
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
    
    // Parallel Bubble Sort
    start = omp_get_wtime();
    parallelBubbleSort(arrParallel);
    double parallelTime = omp_get_wtime() - start;
    
    // Sequential Bubble Sort
    start = omp_get_wtime();
    sequentialBubbleSort(arrSequential);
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

/*

Compare pairs starting at odd indices (1,3,5...)


Pass 1 - ODD Phase:
                Compare      Compare      Compare 
Indices:  [0]    [1] - [2]    [3] - [4]    [5] - [6]    [7]
             
                Pair 0         Pair 1         Pair 2
                
Pairs:            (1,2)         (3,4)         (5,6)
Note: First and last elements (0 and 7) are NOT compared in odd phase
*/










