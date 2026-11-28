/*
INPUT / OUTPUT GUIDE - MEDIAN OF TWO SORTED ARRAYS
NO keyboard input is requested in the current code.
Two sorted arrays are hard-coded:
A = 1 3 8 9 15
B = 7 11 18 19 21

EXPECTED RESULT:
Median using Merge: 9
Median using Divide and Conquer: 9

NOTE: Both arrays must be sorted in ascending order and must
have the same number of elements for the current divide-and-
conquer implementation. To test other values, edit A and B
in main().
*/
#include <iostream>
#include <vector>
using namespace std;

// --------------------------------------------------
// Approach 1: Merge Two Sorted Arrays
// Time: O(m + n)
// Space: O(m + n)
// --------------------------------------------------
double medianUsingMerge(const vector<int>& A, const vector<int>& B) {

    int m = A.size();
    int n = B.size();

    vector<int> merged;

    int i = 0, j = 0;

    // Merge both sorted arrays
    while (i < m && j < n) {

        if (A[i] <= B[j]) {
            merged.push_back(A[i]);
            i++;
        }
        else {
            merged.push_back(B[j]);
            j++;
        }
    }

    // Add remaining elements of A
    while (i < m) {
        merged.push_back(A[i]);
        i++;
    }

    // Add remaining elements of B
    while (j < n) {
        merged.push_back(B[j]);
        j++;
    }

    int total = m + n;

    // If total number of elements is even
    if (total % 2 == 0) {
        return (merged[total / 2 - 1] +
                merged[total / 2]) / 2.0;
    }

    // If total number of elements is odd
    return merged[total / 2];
}


// --------------------------------------------------
// Approach 2: Divide and Conquer
// Time: O(log n)
// Space: O(log n) due to recursion
// --------------------------------------------------
double medianDivideConquer(
    const vector<int>& A,
    const vector<int>& B,
    int startA,
    int endA,
    int startB,
    int endB
) {

    int n = endA - startA + 1;

    // Base case: two elements in each array
    if (n == 2) {

        int left = max(A[startA], B[startB]);
        int right = min(A[endA], B[endB]);

        return (left + right) / 2.0;
    }

    int midA = startA + (endA - startA) / 2;
    int midB = startB + (endB - startB) / 2;

    int medianA = A[midA];
    int medianB = B[midB];

    // If medians are equal
    if (medianA == medianB) {
        return medianA;
    }

    // If median of A is smaller
    if (medianA < medianB) {

        return medianDivideConquer(
            A, B,
            midA,
            endA,
            startB,
            midB
        );
    }

    // If median of B is smaller
    return medianDivideConquer(
        A, B,
        startA,
        midA,
        midB,
        endB
    );
}


// --------------------------------------------------
// Main Function
// --------------------------------------------------
int main() {

    vector<int> A = {1, 3, 8, 9, 15};
    vector<int> B = {7, 11, 18, 19, 21};

    // Approach 1
    double median1 = medianUsingMerge(A, B);

    cout << "Median using Merge: "
         << median1 << endl;

    // Approach 2
    double median2 = medianDivideConquer(
        A, B,
        0, A.size() - 1,
        0, B.size() - 1
    );

    cout << "Median using Divide and Conquer: "
         << median2 << endl;

    return 0;
}
