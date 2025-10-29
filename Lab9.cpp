/*
EECS 348 - Lab 9: C++ Programming
Author: Rami Gharib
Date: October 28, 2025
Sources: None
Objective: Practice C++ basics, file I/O, loops, functions, and matrix operations.
*/

#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
using namespace std;

// Function prototypes
void printMatrix(const vector<vector<int>> &matrix);
vector<vector<int>> readMatrix(ifstream &file, int N);
vector<vector<int>> addMatrix(const vector<vector<int>> &A, const vector<vector<int>> &B);
vector<vector<int>> multiplyMatrix(const vector<vector<int>> &A, const vector<vector<int>> &B);
int diagonalSum(const vector<vector<int>> &matrix);
void swapRows(vector<vector<int>> &matrix, int r1, int r2);
void swapCols(vector<vector<int>> &matrix, int c1, int c2);
void updateElement(vector<vector<int>> &matrix, int r, int c, int value);

int main() {
    string filename;
    cout << "Enter input file name: ";
    cin >> filename;
    ifstream infile(filename);
    if (!infile) {
        cerr << "Error: Cannot open file." << endl;
        return 1;
    }
    int N;
    infile >> N;
    vector<vector<int>> A = readMatrix(infile, N);
    vector<vector<int>> B = readMatrix(infile, N);
    cout << "\nMatrix A:\n";
    printMatrix(A);
    cout << "\nMatrix B:\n";
    printMatrix(B);
    cout << "\nMatrix Addition Result:\n";
    vector<vector<int>> C = addMatrix(A, B);
    printMatrix(C);
    cout << "\nMatrix Multiplication Result:\n";
    vector<vector<int>> D = multiplyMatrix(A, B);
    printMatrix(D);
    cout << "\nSum of diagonals (Matrix A): " << diagonalSum(A) << endl;
    cout << "\nSwapping rows 0 and 1 in Matrix A:\n";
    swapRows(A, 0, 1);
    printMatrix(A);
    cout << "\nSwapping columns 0 and 1 in Matrix A:\n";
    swapCols(A, 0, 1);
    printMatrix(A);
    cout << "\nUpdating element (1,1) in Matrix A to 99:\n";
    updateElement(A, 1, 1, 99);
    printMatrix(A);
    infile.close();
    return 0;
}

// ---------- FUNCTIONS ----------

void printMatrix(const vector<vector<int>> &matrix) {
    for (const auto &row : matrix) {
        for (int val : row) {
            cout << setw(4) << val;
        }
        cout << endl;
    }
}
vector<vector<int>> readMatrix(ifstream &file, int N) {
    vector<vector<int>> matrix(N, vector<int>(N));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            file >> matrix[i][j];
    return matrix;
}
vector<vector<int>> addMatrix(const vector<vector<int>> &A, const vector<vector<int>> &B) {
    int N = A.size();
    vector<vector<int>> C(N, vector<int>(N));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}
vector<vector<int>> multiplyMatrix(const vector<vector<int>> &A, const vector<vector<int>> &B) {
    int N = A.size();
    vector<vector<int>> result(N, vector<int>(N, 0));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            for (int k = 0; k < N; ++k)
                result[i][j] += A[i][k] * B[k][j];
    return result;
}
int diagonalSum(const vector<vector<int>> &matrix) {
    int N = matrix.size();
    int sum = 0;
    for (int i = 0; i < N; ++i)
        sum += matrix[i][i] + matrix[i][N - i - 1];
    if (N % 2 == 1) sum -= matrix[N/2][N/2]; // avoid double-counting center
    return sum;
}
void swapRows(vector<vector<int>> &matrix, int r1, int r2) {
    if (r1 >= 0 && r2 >= 0 && r1 < matrix.size() && r2 < matrix.size())
        swap(matrix[r1], matrix[r2]);
    else
        cout << "Invalid row indices!\n";
}
void swapCols(vector<vector<int>> &matrix, int c1, int c2) {
    int N = matrix.size();
    if (c1 >= 0 && c2 >= 0 && c1 < N && c2 < N) {
        for (int i = 0; i < N; ++i)
            swap(matrix[i][c1], matrix[i][c2]);
    } else {
        cout << "Invalid column indices!\n";
    }
}
void updateElement(vector<vector<int>> &matrix, int r, int c, int value) {
    if (r >= 0 && r < matrix.size() && c >= 0 && c < matrix.size())
        matrix[r][c] = value;
    else
        cout << "Invalid indices!\n";
}
