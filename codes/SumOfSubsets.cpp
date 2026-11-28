/*
INPUT / OUTPUT GUIDE - SUM OF SUBSETS
This program takes keyboard input in this order:
1) Number of elements
2) The elements (space-separated)
3) Target sum

SAMPLE INPUT:
5
2 3 5 6 8
8

EXPECTED OUTPUT:
Subsets with sum 8:
{ 2 3  }
{ 8  }

NOTE: The program sorts the values before searching. This
implementation is intended for non-negative elements because
its pruning checks assume non-negative values.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n, target, solutions = 0;

vector<int> a, subset;

// i = current index
// sum = sum of selected elements
// remaining = sum of remaining elements

void subsetSum(int i, int sum, int remaining)
{
    // Solution found
    if (sum == target)
    {
        cout << "{ ";

        for (int x : subset)
        {
            cout << x << " ";
        }

        cout << "}\n";

        solutions++;
        return;
    }

    // Bounding conditions (pruning)
    if (i == n)
        return;

    if (sum > target)
        return;

    if (sum + remaining < target)
        return;

    // Branch 1: Include current element
    subset.push_back(a[i]);

    subsetSum(i + 1, sum + a[i],
              remaining - a[i]);

    // Backtracking
    subset.pop_back();

    // Branch 2: Exclude current element
    subsetSum(i + 1, sum,
              remaining - a[i]);
}

int main()
{
    cout << "Enter number of elements: ";
    cin >> n;

    a.resize(n);

    cout << "Enter the elements: ";

    for (int &x : a)
    {
        cin >> x;
    }

    cout << "Enter target sum: ";
    cin >> target;

    sort(a.begin(), a.end());

    int total = 0;

    for (int x : a)
    {
        total += x;
    }

    cout << "\nSubsets with sum "
         << target << ":\n";

    subsetSum(0, 0, total);

    if (solutions == 0)
    {
        cout << "No subset found.\n";
    }

    return 0;
}
