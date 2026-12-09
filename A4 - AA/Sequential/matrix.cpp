
#include <iostream>
#include <chrono>

using namespace std;
using namespace chrono;

#define MATRIX_SIZE 1000

void matrixMultiply(int** A, int** B, int** C, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            C[i][j] = 0;

            for (int k = 0; k < n; k++)
            {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

int main()
{
    int** A = new int*[MATRIX_SIZE];
    int** B = new int*[MATRIX_SIZE];
    int** C = new int*[MATRIX_SIZE];

    for (int i = 0; i < MATRIX_SIZE; i++)
    {
        A[i] = new int[MATRIX_SIZE];
        B[i] = new int[MATRIX_SIZE];
        C[i] = new int[MATRIX_SIZE];
    }

    for (int i = 0; i < MATRIX_SIZE; i++)
    {
        for (int j = 0; j < MATRIX_SIZE; j++)
        {
            A[i][j] = 1;
            B[i][j] = 1;
            C[i][j] = 0;
        }
    }

    auto start = high_resolution_clock::now();

    matrixMultiply(A, B, C, MATRIX_SIZE);

    auto end = high_resolution_clock::now();

    duration<double> elapsed = end - start;

    cout << "MATRIX MULTIPLICATION - SEQUENTIAL\n";
    cout << "Matrix Size: " << MATRIX_SIZE
         << " x " << MATRIX_SIZE << endl;

    cout << "C[0][0] = " << C[0][0] << endl;

    cout << "Elapsed Time: "
         << elapsed.count() << " seconds\n";

    for (int i = 0; i < MATRIX_SIZE; i++)
    {
        delete[] A[i];
        delete[] B[i];
        delete[] C[i];
    }

    delete[] A;
    delete[] B;
    delete[] C;

    return 0;
}
