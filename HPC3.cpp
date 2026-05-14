#include <iostream>
#include <vector>
#include <omp.h>
#include <climits>
using namespace std;

int main() {
    int n;
    cout << "enter total no of elements=>";
    cin >> n;
    
    vector<int> arr(n);
    cout << "enter elements=>\n";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    
    int minVal = INT_MAX;
    int maxVal = INT_MIN;
    int sum = 0;
    float avg;
    
    // Parallel reduction for min, max, and sum
    #pragma omp parallel for reduction(min: minVal) reduction(max: maxVal) reduction(+: sum)
    for (int i = 0; i < n; i++) {
        if (arr[i] < minVal) minVal = arr[i];
        if (arr[i] > maxVal) maxVal = arr[i];
        sum += arr[i];
    }
    
    avg = (float)sum / n;
    
    cout << "\nMinimum value: " << minVal << endl;
    cout << "Maximum value: " << maxVal << endl;
    cout << "Sum: " << sum << endl;
    cout << "Average: " << avg << endl;
    
    return 0;
}
/*
Word/Token	    Meaning
#	            Preprocessor directive marker
pragma			"Practical Magic" / Implementation-specific instruction
omp	OpenMP - 	Open Multi-Processing library
parallel		Create multiple threads to execute in parallel
for				Apply this to the following for-loop
reduction		Combine partial results from all threads into a single final value
(min:			Perform minimum operation
minVal)			Store the minimum in variable 'minVal'
reduction(max:	Perform maximum operation
maxVal)			Store the maximum in variable 'maxVal'
reduction(+:	Perform addition/sum operation
sum)			Store the sum in variable 'sum'
*/
