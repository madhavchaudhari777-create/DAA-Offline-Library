/*
INPUT / OUTPUT GUIDE - FIND MAXIMUM AND MINIMUM
NO keyboard input is requested in the current code.
The array is hard-coded as:
70 250 50 80 140 12 14

EXPECTED RESULT:
Maximum = 250
Minimum = 12
The program also displays divide/combine steps and comparison
counts.

NOTE: To test another array, edit A[] in main(). The number
of elements is calculated automatically from the array.
*/
#include <iostream>
using namespace std;
int comparisons = 0;
// Structure to store minimum and maximum
struct MinMax
{
    int min;
    int max;
};
// Divide and Conquer function
MinMax findMinMax(int A[], int low, int high)
{
    MinMax result, leftResult, rightResult;
    // Case 1: Only one element
    if (low == high)
    {
        result.min = A[low];
        result.max = A[low];
        cout << "Single element: " << A[low] << endl;
        return result;
    }
    // Case 2: Two elements
    if (high == low + 1)
    {
        comparisons++;
        cout << "Compare: " << A[low]
             << " and " << A[high] << endl;
        if (A[low] < A[high])
        {
            result.min = A[low];
            result.max = A[high];
        }
        else
        {
            result.min = A[high];
            result.max = A[low];
        }
        return result;
    }
    // Divide the array into two halves
    int mid = low + (high - low) / 2;
    cout << "Divide: [";
    for (int i = low; i <= mid; i++)
        cout << A[i] << " ";
    cout << "] and [";
    for (int i = mid + 1; i <= high; i++)
        cout << A[i] << " ";
    cout << "]" << endl;
    // Find min and max in left half
    leftResult = findMinMax(A, low, mid);
    // Find min and max in right half
    rightResult = findMinMax(A, mid + 1, high);
    // Compare minimum values
    comparisons++;
    if (leftResult.min < rightResult.min)
        result.min = leftResult.min;
    else
        result.min = rightResult.min;
    // Compare maximum values
    comparisons++;
    if (leftResult.max > rightResult.max)
        result.max = leftResult.max;
    else
        result.max = rightResult.max;
    cout << "Combine: Min = " << result.min
         << ", Max = " << result.max << endl;
    return result;
}
int main()
{
    int A[] = {70, 250, 50, 80, 140, 12, 14};
    int n = sizeof(A) / sizeof(A[0]);
    cout << "Original Array: [ ";
    for (int i = 0; i < n; i++)
        cout << A[i] << " ";
    cout << "]" << endl
         << endl;
    // Find minimum and maximum
    MinMax result = findMinMax(A, 0, n - 1);
    cout << endl;
    cout << "Maximum = " << result.max << endl;
    cout << "Minimum = " << result.min << endl;
    cout << "Total Comparisons = "
         << comparisons << endl;
    cout << "Straightforward Scan Comparisons = "
         << 2 * (n - 1) << endl;
    return 0;
}
