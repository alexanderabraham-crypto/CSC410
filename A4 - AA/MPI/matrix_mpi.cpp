
#include <iostream>
#include <vector>
#include <mpi.h>

using namespace std;

#define MATRIX_SIZE 1000

int main(int argc, char* argv[])
{
    MPI_Init(&argc, &argv);

    int rank, size;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int n = MATRIX_SIZE;

    // Calculate how many rows each process receives
    int rowsPerProcess = n / size;
    int remainder = n % size;

    int localRows = rowsPerProcess +
                    (rank < remainder ? 1 : 0);

    int startRow = rank * rowsPerProcess +
                   (rank < remainder ? rank : remainder);

    // Allocate matrices
    vector<int> A, B(n * n), C;

    vector<int> localA(localRows * n);
    vector<int> localC(localRows * n, 0);

    if (rank == 0)
    {
        A.resize(n * n);
        C.resize(n * n);

        // Initialize matrices
        for (int i = 0; i < n * n; i++)
        {
            A[i] = 1;
            B[i] = 1;
        }
    }

    // Share matrix B with all processes
    MPI_Bcast(
        B.data(), n * n, MPI_INT,
        0, MPI_COMM_WORLD
    );

    // Set up row distribution
    vector<int> sendCounts(size);
    vector<int> displacements(size);

    for (int i = 0; i < size; i++)
    {
        int rows = rowsPerProcess +
                   (i < remainder ? 1 : 0);

        int firstRow = i * rowsPerProcess +
                       (i < remainder ? i : remainder);

        sendCounts[i] = rows * n;
        displacements[i] = firstRow * n;
    }

    MPI_Barrier(MPI_COMM_WORLD);

    double startTime = MPI_Wtime();

    // Distribute rows of matrix A
    MPI_Scatterv(
        rank == 0 ? A.data() : nullptr,
        sendCounts.data(),
        displacements.data(),
        MPI_INT,
        localA.data(),
        localRows * n,
        MPI_INT,
        0,
        MPI_COMM_WORLD
    );

    // Perform matrix multiplication
    for (int i = 0; i < localRows; i++)
    {
        for (int j = 0; j < n; j++)
        {
            int sum = 0;

            for (int k = 0; k < n; k++)
            {
                sum += localA[i * n + k] *
                       B[k * n + j];
            }

            localC[i * n + j] = sum;
        }
    }

    // Gather results
    MPI_Gatherv(
        localC.data(),
        localRows * n,
        MPI_INT,
        rank == 0 ? C.data() : nullptr,
        sendCounts.data(),
        displacements.data(),
        MPI_INT,
        0,
        MPI_COMM_WORLD
    );

    double endTime = MPI_Wtime();

    double localTime = endTime - startTime;
    double elapsedTime = 0;

    // Get the slowest process execution time
    MPI_Reduce(
        &localTime,
        &elapsedTime,
        1,
        MPI_DOUBLE,
        MPI_MAX,
        0,
        MPI_COMM_WORLD
    );

    if (rank == 0)
    {
        cout << "\nMATRIX MULTIPLICATION - MPI\n";
        cout << "Matrix Size: " << n << " x " << n << endl;
        cout << "Number of Processes: " << size << endl;

        cout << "C[0][0] = " << C[0] << endl;

        cout << "Elapsed Time: "
             << elapsedTime << " seconds\n";
    }

    MPI_Finalize();

    return 0;
}
