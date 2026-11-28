/*
INPUT / OUTPUT GUIDE - JOB SEQUENCING WITH DEADLINES
NO keyboard input is requested in the current code.
Five jobs are hard-coded as {job ID, deadline, profit}:
J1: deadline 2, profit 100
J2: deadline 1, profit 50
J3: deadline 2, profit 80
J4: deadline 3, profit 70
J5: deadline 1, profit 60

EXPECTED RESULT:
Selected Jobs: J3 J1 J4
Maximum Profit: 250

NOTE: Edit the jobs[] list and n to test other data.
Each job takes exactly one time slot; deadlines are positive.
The slot array size must be large enough for the maximum deadline.
*/
#include <iostream>
#include <algorithm>
using namespace std;
struct Job
{
    string id;
    int deadline;
    int profit;
};
bool compare(Job a, Job b)
{
    return a.profit > b.profit;
}
int main()
{
    Job jobs[] = {
        {"J1", 2, 100},
        {"J2", 1, 50},
        {"J3", 2, 80},
        {"J4", 3, 70},
        {"J5", 1, 60}};
    int n = 5;
    sort(jobs, jobs + n, compare);
    string slot[4] = {"", "", "", ""};
    int totalProfit = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = jobs[i].deadline; j >= 1; j--)
        {
            if (slot[j] == "")
            {
                slot[j] = jobs[i].id;
                totalProfit += jobs[i].profit;
                break;
            }
        }
    }
    cout << "Selected Jobs: ";
    for (int i = 1; i <= 3; i++)
    {
        if (slot[i] != "")
            cout << slot[i] << " ";
    }
    cout << endl;
    cout << "Maximum Profit: " << totalProfit << endl;
    return 0;
}