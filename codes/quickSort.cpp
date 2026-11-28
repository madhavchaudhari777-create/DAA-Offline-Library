/*
INPUT / OUTPUT GUIDE - QUICK SORT
NO keyboard input is requested in the current code.
The array is hard-coded as:
24 9 29 14 19 27

EXPECTED RESULT:
Sorted array: 9 14 19 24 27 29
The program also displays pivot positions, swaps, and
comparisons.

NOTE: The last element is selected as the pivot. To test
another array, edit A[] in main().
*/
#include <iostream>
using namespace std;
int swaps = 0;
int comparisons = 0;
// Function to print the array
void printArray(int A[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << A[i] << " ";
    }
    cout << endl;
}
// Partition function
int partition(int A[], int low, int high, int n)
{
    // Last element is chosen as pivot
    int pivot = A[high];
    int i = low - 1;
    for (int j = low; j < high; j++)
    {
        comparisons++;
        if (A[j] < pivot)
        {
            i++;
            swap(A[i], A[j]);
            swaps++;
        }
    }
    // Place pivot at its correct position
    swap(A[i + 1], A[high]);
    swaps++;
    int pivotPosition = i + 1;
    cout << "Pivot = " << pivot
         << ", position = " << pivotPosition << ": ";
    printArray(A, n);
    return pivotPosition;
}
// Quick Sort function
void quickSort(int A[], int low, int high, int n)
{
    if (low < high)
    {
        int pi = partition(A, low, high, n);
        // Sort left part
        quickSort(A, low, pi - 1, n);
        // Sort right part
        quickSort(A, pi + 1, high, n);
    }
}
int main()
{
    // Original array
    int A[] = {24, 9, 29, 14, 19, 27};
    int n = sizeof(A) / sizeof(A[0]);
    cout << "Original array: ";
    printArray(A, n);
    cout << endl;
    // Perform Quick Sort
    quickSort(A, 0, n - 1, n);
    cout << "\nSorted array: ";
    printArray(A, n);
    cout << "\nTotal swaps = " << swaps << endl;
    cout << "Total comparisons = " << comparisons << endl;
    return 0;
}