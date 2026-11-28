/*
INPUT / OUTPUT GUIDE - NAIVE STRING MATCHING
This program takes two lines of keyboard input:
1) Enter the complete text.
2) Enter the pattern to find inside the text.

SAMPLE INPUT:
AABAACAADAABAABA
AABA

EXPECTED OUTPUT:
Pattern found at index: 0
Pattern found at index: 9
Pattern found at index: 12

NOTE: Indexes start from 0. Matching is case-sensitive.
Enter a non-empty pattern; the pattern cannot be longer than
the text if you expect a match.
*/

#include <iostream>
#include <string>
using namespace std;

// Function to implement Naive String Matching
void naiveStringMatching(string text, string pattern)
{
    int n = text.length();
    int m = pattern.length();
    bool found = false;

    cout << "\nChecking pattern in the given text...\n";

    for (int i = 0; i <= n - m; i++)
    {
        int j;

        for (j = 0; j < m; j++)
        {
            if (text[i + j] != pattern[j])
            {
                break;
            }
        }

        if (j == m)
        {
            cout << "Pattern found at index: "
                 << i << endl;

            found = true;
        }
    }

    if (!found)
    {
        cout << "Pattern not found in the text!"
             << endl;
    }
}

int main()
{
    string text, pattern;

    cout << "========== STRING MATCHING ALGORITHM ==========\n";

    cout << "\nEnter the text: ";
    getline(cin, text);

    cout << "Enter the pattern: ";
    getline(cin, pattern);

    if (pattern.empty())
    {
        cout << "\nPattern cannot be empty!\n";
        return 0;
    }

    if (pattern.length() > text.length())
    {
        cout << "\nPattern is longer than the text. No match found.\n";
        return 0;
    }

    naiveStringMatching(text, pattern);

    cout << "\nProgram executed successfully!\n";

    return 0;
}
