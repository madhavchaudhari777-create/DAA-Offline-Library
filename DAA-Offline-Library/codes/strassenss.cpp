#include <iostream>
using namespace std;
void strassen(int A[2][2], int B[2][2], int C[2][2])
{
    // Seven Strassen products
    int M1 = A[0][0] * (B[0][1] - B[1][1]);
    int M2 = (A[0][0] + A[0][1]) * B[1][1];
    int M3 = (A[1][0] + A[1][1]) * B[0][0];
    int M4 = A[1][1] * (B[1][0] - B[0][0]);
    int M5 = (A[0][0] + A[1][1]) *
             (B[0][0] + B[1][1]);
    int M6 = (A[0][1] - A[1][1]) *
             (B[1][0] + B[1][1]);
    int M7 = (A[0][0] - A[1][0]) *
             (B[0][0] + B[0][1]);
    // Assemble result matrix
    C[0][0] = M5 + M4 - M2 + M6;
    C[0][1] = M1 + M2;
    C[1][0] = M3 + M4;
    C[1][1] = M5 + M1 - M3 - M7;
    // Display M1 to M7
    cout << "M1 = " << M1 << endl;
    cout << "M2 = " << M2 << endl;
    cout << "M3 = " << M3 << endl;
    cout << "M4 = " << M4 << endl;
    cout << "M5 = " << M5 << endl;
    cout << "M6 = " << M6 << endl;
    cout << "M7 = " << M7 << endl;
}
int main()
{
    int A[2][2] = {
        {1, 2},
        {3, 4}};
    int B[2][2] = {
        {5, 6},
        {7, 8}};
    int C[2][2];
    strassen(A, B, C);
    cout << "\nResult Matrix C:\n";
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            cout << C[i][j] << " ";
        }
        cout << endl;
    }
    return 0;
}