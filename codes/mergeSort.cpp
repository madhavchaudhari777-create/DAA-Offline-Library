/*
INPUT / OUTPUT GUIDE - MERGE SORT
NO keyboard input is requested in the current code.
The array is hard-coded as:
38 27 43 3 9 82 10

EXPECTED RESULT:
Sorted Array: [ 3 9 10 27 38 43 82 ]
The program also prints split/merge steps and total comparisons.

NOTE: To test another array, edit arr[] in main(). The size is
calculated automatically.
*/
#include <iostream>
using namespace std;
int comparisons = 0;
// Function to print an array
void printArray(int arr[], int left, int right)
{
    cout << "[ ";
    for (int i = left; i <= right; i++)
    {
        cout << arr[i] << " ";
    }
    cout << "]";
}
// Function to merge two sorted subarrays
void merge(int arr[], int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int L[n1], R[n2];
    // Copy elements into temporary arrays
    for (int i = 0; i < n1; i++)
    {
        L[i] = arr[left + i];
    }
    for (int j = 0; j < n2; j++)
    {
        R[j] = arr[mid + 1 + j];
    }
    cout << "Merge: ";
    printArray(L, 0, n1 - 1);
    cout << " and ";
    printArray(R, 0, n2 - 1);
    cout << endl;
    int i = 0;
    int j = 0;
    int k = left;
    // Compare and merge elements
    while (i < n1 && j < n2)
    {
        comparisons++;
        if (L[i] <= R[j])
        {
            arr[k] = L[i];
            i++;
        }
        else
        {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    // Copy remaining elements of L[]
    while (i < n1)
    {
        arr[k] = L[i];
        i++;
        k++;
    }
    // Copy remaining elements of R[]
    while (j < n2)
    {
        arr[k] = R[j];
        j++;
        k++;
    }
    cout << "After merge: ";
    printArray(arr, left, right);
    cout << endl
         << endl;
}
// Merge Sort function
void mergeSort(int arr[], int left, int right)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;
        // Display split
        cout << "Split: ";
        printArray(arr, left, mid);
        cout << " | ";
        printArray(arr, mid + 1, right);
        cout << endl;
        // Sort left half
        mergeSort(arr, left, mid);
        // Sort right half
        mergeSort(arr, mid + 1, right);
        // Merge both halves
        merge(arr, left, mid, right);
    }
}
int main()
{
    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    int size = sizeof(arr) / sizeof(arr[0]);
    cout << "Original Array: ";
    printArray(arr, 0, size - 1);
    cout << endl
         << endl;
    // Call Merge Sort
    mergeSort(arr, 0, size - 1);
    // Display sorted array
    cout << "Sorted Array: ";
    printArray(arr, 0, size - 1);
    cout << endl;
    // Display total comparisons
    cout << "Total Comparisons: " << comparisons << endl;
    return 0;
}