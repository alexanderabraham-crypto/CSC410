
#include <iostream>
#include <mpi.h>

using namespace std;

double f(double x)
{
    return 4.0 / (1.0 + x * x);
}

int main(int argc, char* argv[])
{
    MPI_Init(&argc, &argv);

    int rank, size;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const long long intervals = 1000000000LL;

    double a = 0.0;
    double b = 1.0;

    double h = (b - a) / intervals;

    long long baseCount = intervals / size;
    long long remainder = intervals % size;

    long long localCount = baseCount +
                           (rank < remainder ? 1 : 0);

    long long startIndex = rank * baseCount +
                           (rank < remainder ? rank : remainder);

    MPI_Barrier(MPI_COMM_WORLD);

    double startTime = MPI_Wtime();

    double localSum = 0.0;

    for (long long i = startIndex;
         i < startIndex + localCount;
         i++)
    {
        double x = a + i * h;

        localSum += f(x);
    }

    double totalSum = 0.0;

    MPI_Reduce(
        &localSum,
        &totalSum,
        1,
        MPI_DOUBLE,
        MPI_SUM,
        0,
        MPI_COMM_WORLD
    );

    double elapsed = MPI_Wtime() - startTime;

    double maxElapsed = 0.0;

    MPI_Reduce(
        &elapsed,
        &maxElapsed,
        1,
        MPI_DOUBLE,
        MPI_MAX,
        0,
        MPI_COMM_WORLD
    );

    if (rank == 0)
    {
        double result = h *
            ((f(a) + f(b)) / 2.0 + totalSum);

        cout << "\nTRAPEZOIDAL RULE - MPI\n";

        cout << "Intervals: "
             << intervals << endl;

        cout << "Number of Processes: "
             << size << endl;

        cout << "Estimated Pi: "
             << result << endl;

        cout << "Elapsed Time: "
             << maxElapsed << " seconds\n";
    }

    MPI_Finalize();

    return 0;
}
