/*
INPUT / OUTPUT GUIDE - RANDOMIZED QUICK SORT
This program takes keyboard input in this order:
1) Number of elements (n)
2) n integer elements separated by spaces

SAMPLE INPUT:
6
24 9 29 14 19 27

EXPECTED OUTPUT:
Randomized Quick Sort: 9 14 19 24 27 29
Ordinary Quick Sort: 9 14 19 24 27 29

NOTE: The randomized version may choose different pivots on
different runs, but both methods should produce the same sorted
array. Enter a non-negative number for n.
*/

#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
using namespace std;

// Partition function
int partitionArray(vector<int> &a, int low, int high)
{
    int pivot = a[high];
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (a[j] <= pivot)
        {
            i++;
            swap(a[i], a[j]);
        }
    }

    swap(a[i + 1], a[high]);
    return i + 1;
}

// Randomized Quick Sort
void randomizedQuickSort(vector<int> &a, int low,
                         int high, mt19937 &rng)
{
    if (low < high)
    {
        uniform_int_distribution<int> dist(low, high);

        int randomIndex = dist(rng);

        // Place random pivot at the end
        swap(a[randomIndex], a[high]);

        int pivotIndex = partitionArray(a, low, high);

        randomizedQuickSort(a, low, pivotIndex - 1, rng);
        randomizedQuickSort(a, pivotIndex + 1, high, rng);
    }
}

// Ordinary Quick Sort
void ordinaryQuickSort(vector<int> &a, int low, int high)
{
    if (low < high)
    {
        // Last element is always the pivot
        int pivotIndex = partitionArray(a, low, high);

        ordinaryQuickSort(a, low, pivotIndex - 1);
        ordinaryQuickSort(a, pivotIndex + 1, high);
    }
}

// Print array
void printArray(const vector<int> &a)
{
    for (int x : a)
    {
        cout << x << " ";
    }
    cout << '\n';
}

int main()
{
    int n;

    cout << "Enter number of elements: ";
    if (!(cin >> n) || n < 0)
    {
        cout << "Invalid size.\n";
        return 1;
    }

    vector<int> original(n);

    cout << "Enter " << n << " elements: ";

    for (int i = 0; i < n; i++)
    {
        cin >> original[i];
    }

    random_device rd;
    mt19937 rng(rd());

    // Randomized Quick Sort
    vector<int> randomized = original;

    randomizedQuickSort(randomized, 0, n - 1, rng);

    cout << "Randomized Quick Sort: ";
    printArray(randomized);

    // Ordinary Quick Sort
    vector<int> ordinary = original;

    ordinaryQuickSort(ordinary, 0, n - 1);

    cout << "Ordinary Quick Sort: ";
    printArray(ordinary);

    return 0;
}
