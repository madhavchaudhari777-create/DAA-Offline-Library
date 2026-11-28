/*
INPUT / OUTPUT GUIDE - FRACTIONAL KNAPSACK
NO keyboard input is requested in the current code.
The items and capacity are hard-coded in main():

Item 1: value 60, weight 10
Item 2: value 100, weight 20
Item 3: value 120, weight 30
Knapsack capacity: 50

EXPECTED RESULT:
Items are considered by decreasing value/weight ratio.
The maximum value is 240 (items 1 and 2 completely, and
2/3 of item 3).

NOTE: To try different data, edit n, capacity, and the Item
initializer list in main(). Fractions of an item are allowed.
*/
#include <iostream>
#include <algorithm>
#include <iomanip>
using namespace std;
struct Item
{
    int itemNo;
    double value;
    double weight;
    double ratio;
};
// Compare items based on value-to-weight ratio
bool compare(Item a, Item b)
{
    return a.ratio > b.ratio;
}
int main()
{
    int n = 3;
    double capacity = 50;
    Item items[n] =
        {
            {1, 60, 10, 0},
            {2, 100, 20, 0},
            {3, 120, 30, 0}};
    // 1. Calculate value-to-weight ratio
    for (int i = 0; i < n; i++)
    {
        items[i].ratio = items[i].value / items[i].weight;
    }
    // 2. Sort in descending order of ratio
    sort(items, items + n, compare);
    cout << "===== Fractional Knapsack Using Greedy Approach =====\n\n";
    cout << "Knapsack Capacity: " << capacity << " kg\n\n";
    // Display calculated ratios
    cout << "Value-to-Weight Ratios:\n";
    cout << "------------------------------------------------\n";
    cout << "Item\tValue\tWeight(kg)\tRatio\n";
    cout << "------------------------------------------------\n";
    for (int i = 0; i < n; i++)
    {
        cout << "Item " << items[i].itemNo << "\t"
             << items[i].value << "\t"
             << items[i].weight << "\t\t"
             << fixed << setprecision(2)
             << items[i].ratio << endl;
    }
    cout << "\nItems sorted in descending order of ratio:\n";
    for (int i = 0; i < n; i++)
    {
        cout << "Item " << items[i].itemNo
             << " (Ratio = " << items[i].ratio << ")\n";
    }
    // 3 & 4. Select items greedily
    double totalValue = 0;
    double totalWeight = 0;
    cout << "\nGreedy Selection:\n";
    cout << "------------------------------------------------\n";
    for (int i = 0; i < n; i++)
    {
        if (capacity <= 0)
            break;
        if (items[i].weight <= capacity)
        {
            // Complete item
            capacity -= items[i].weight;
            totalWeight += items[i].weight;
            totalValue += items[i].value;
            cout << "Item " << items[i].itemNo
                 << ": Complete item selected"
                 << " | Weight = " << items[i].weight << " kg"
                 << " | Value = " << items[i].value << endl;
        }
        else
        {
            // Required fraction of item
            double fraction = capacity / items[i].weight;
            double weightTaken = capacity;
            double valueTaken = items[i].value * fraction;
            totalWeight += weightTaken;
            totalValue += valueTaken;
            cout << "Item " << items[i].itemNo
                 << ": Fraction selected = "
                 << fixed << setprecision(2)
                 << fraction * 100 << "%"
                 << " | Weight = " << weightTaken << " kg"
                 << " | Value = " << valueTaken << endl;
            capacity = 0;
        }
    }
    // 5. Display maximum value
    cout << "\n------------------------------------------------\n";
    cout << "Total Weight Used: "
         << fixed << setprecision(2)
         << totalWeight << " kg\n";
    cout << "Maximum Value Obtained: "
         << fixed << setprecision(2)
         << totalValue << endl;
    // 6. Time complexity
    cout << "\nTime Complexity: O(n log n)\n";
    return 0;
}
