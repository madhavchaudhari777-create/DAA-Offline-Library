/*
INPUT / OUTPUT GUIDE - RABIN-KARP STRING MATCHING
This program takes two lines of keyboard input:
1) Enter the complete text string.
2) Enter the pattern to search for in that text.

SAMPLE INPUT:
ABCCDDAEFG
CDD

EXPECTED OUTPUT:
Pattern found at position: 2

NOTE: Positions are zero-based (the first character is index 0).
Enter the pattern exactly as it appears; matching is case-sensitive.
Do not leave the pattern empty.
*/

#include <iostream>
#include <string>
using namespace std;

#define PRIME 101
#define BASE 256

void searchPattern(string txt, string pat)
{
    int n = txt.length();
    int m = pat.length();

    if (m == 0)
    {
        cout << "Pattern cannot be empty." << endl;
        return;
    }

    if (m > n)
    {
        cout << "Pattern not found!" << endl;
        return;
    }

    int patternHash = 0;
    int windowHash = 0;
    int power = 1;
    bool matchFound = false;

    for (int i = 0; i < m - 1; i++)
    {
        power = (power * BASE) % PRIME;
    }

    for (int i = 0; i < m; i++)
    {
        patternHash =
            (BASE * patternHash + pat[i]) % PRIME;

        windowHash =
            (BASE * windowHash + txt[i]) % PRIME;
    }

    for (int start = 0; start <= n - m; start++)
    {
        if (patternHash == windowHash)
        {
            int k = 0;

            while (k < m && txt[start + k] == pat[k])
            {
                k++;
            }

            if (k == m)
            {
                cout << "Pattern found at position: "
                     << start << endl;

                matchFound = true;
            }
        }

        if (start < n - m)
        {
            windowHash =
                (BASE * (windowHash -
                txt[start] * power) +
                txt[start + m]) % PRIME;

            if (windowHash < 0)
            {
                windowHash += PRIME;
            }
        }
    }

    if (!matchFound)
    {
        cout << "Pattern not found!" << endl;
    }
}

int main()
{
    string txt, pat;

    cout << "Enter the text string: ";
    getline(cin, txt);

    cout << "Enter the pattern string: ";
    getline(cin, pat);

    searchPattern(txt, pat);

    return 0;
}
