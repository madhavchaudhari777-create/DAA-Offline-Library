#include <iostream>
using namespace std;
int comparisons = 0;
// Binary Search function
int binarySearch(int A[], int n, int key)
{
    int low = 0;
    int high = n - 1;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        cout << "Low = " << low
             << ", Mid = " << mid
             << ", High = " << high << endl;
        comparisons++;
        if (A[mid] == key)
        {
            return mid;
        }
        else if (A[mid] < key)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return -1;
}
int main()
{
    int A[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int n = sizeof(A) / sizeof(A[0]);
    // Search for 23
    cout << "Searching for 23:" << endl;
    comparisons = 0;
    int result = binarySearch(A, n, 23);
    if (result != -1)
        cout << "23 found at index " << result << endl;
    else
        cout << "23 not found" << endl;
    cout << "Comparisons = " << comparisons << endl;
    cout << endl;
    // Search for 40
    cout << "Searching for 40:" << endl;
    comparisons = 0;
    result = binarySearch(A, n, 40);
    if (result != -1)
        cout << "40 found at index " << result << endl;
    else
        cout << "40 not found" << endl;
    cout << "Comparisons = " << comparisons << endl;
    return 0;
}
