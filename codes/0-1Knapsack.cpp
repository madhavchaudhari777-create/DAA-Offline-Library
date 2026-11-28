/*
INPUT / OUTPUT GUIDE - 0/1 KNAPSACK
This program takes input from the keyboard.
Enter in this order:
1) Number of items
2) All item weights (space-separated)
3) All item profits (space-separated)
4) Knapsack capacity

SAMPLE INPUT:
3
10 20 30
60 100 120
50

EXPECTED RESULT:
Maximum Profit = 220
The selected items are item 2 and item 3 (total weight 50).
The DP table is also printed.

NOTE: Each item can be selected completely or not selected;
fractions of items are not allowed.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
    int n, capacity;

    // Take input
    cout << "Enter number of items: ";
    cin >> n;

    vector<int> weight(n);
    vector<int> profit(n);

    cout << "Enter weights of items:\n";
    for (int i = 0; i < n; i++)
    {
        cin >> weight[i];
    }

    cout << "Enter profits of items:\n";
    for (int i = 0; i < n; i++)
    {
        cin >> profit[i];
    }

    cout << "Enter knapsack capacity: ";
    cin >> capacity;

    vector<vector<int>> dp(n + 1,
                           vector<int>(capacity + 1, 0));

    // Fill DP table
    for (int i = 1; i <= n; i++)
    {
        for (int w = 1; w <= capacity; w++)
        {
            if (weight[i - 1] > w)
            {
                dp[i][w] = dp[i - 1][w];
            }
            else
            {
                int dontTake = dp[i - 1][w];

                int take = profit[i - 1] +
                           dp[i - 1][w - weight[i - 1]];

                dp[i][w] = max(dontTake, take);
            }
        }
    }

    // Display DP table
    cout << "\nDP Table:\n";

    for (int i = 0; i <= n; i++)
    {
        for (int w = 0; w <= capacity; w++)
        {
            cout << dp[i][w] << "\t";
        }
        cout << endl;
    }

    // Maximum profit
    int maxProfit = dp[n][capacity];

    cout << "\nMaximum Profit = " << maxProfit << endl;

    // Backtracking
    int w = capacity;
    int totalWeight = 0;

    vector<int> selectedItems;

    for (int i = n; i > 0; i--)
    {
        if (dp[i][w] != dp[i - 1][w])
        {
            selectedItems.push_back(i);
            totalWeight += weight[i - 1];
            w = w - weight[i - 1];
        }
    }

    // Display selected items
    cout << "Selected Items: ";

    reverse(selectedItems.begin(), selectedItems.end());

    for (int item : selectedItems)
    {
        cout << item << " ";
    }

    cout << "\nTotal Weight = " << totalWeight << " kg";
    cout << "\nTotal Profit = " << maxProfit << endl;

    return 0;
}
