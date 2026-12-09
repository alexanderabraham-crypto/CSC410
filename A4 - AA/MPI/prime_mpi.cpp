
#include <iostream>
#include <vector>
#include <cmath>
#include <mpi.h>

using namespace std;

// Generate the small primes needed to mark multiples
vector<int> generateBasePrimes(int limit)
{
    vector<bool> isPrime(limit + 1, true);

    isPrime[0] = false;
    isPrime[1] = false;

    for (int p = 2; p * p <= limit; p++)
    {
        if (isPrime[p])
        {
            for (int i = p * p; i <= limit; i += p)
            {
                isPrime[i] = false;
            }
        }
    }

    vector<int> primes;

    for (int i = 2; i <= limit; i++)
    {
        if (isPrime[i])
            primes.push_back(i);
    }

    return primes;
}

int main(int argc, char* argv[])
{
    MPI_Init(&argc, &argv);

    int rank, size;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const int n = 10000000;

    // Generate base primes on process 0
    vector<int> basePrimes;
    int baseCount = 0;

    if (rank == 0)
    {
        basePrimes = generateBasePrimes(
            static_cast<int>(sqrt(n))
        );

        baseCount = static_cast<int>(basePrimes.size());
    }

    // Divide odd numbers among processes
    int totalOdds = (n - 1) / 2;

    int numbersPerProcess = totalOdds / size;
    int remainder = totalOdds % size;

    int localCount = numbersPerProcess +
                     (rank < remainder ? 1 : 0);

    int startIndex = rank * numbersPerProcess +
                     (rank < remainder ? rank : remainder);

    // First odd number assigned to this process
    long long low = 3 + 2LL * startIndex;

    long long high = low + 2LL * (localCount - 1);

    vector<bool> isPrime(localCount, true);

    MPI_Barrier(MPI_COMM_WORLD);

    double startTime = MPI_Wtime();

    // Share the base primes
    MPI_Bcast(
        &baseCount, 1, MPI_INT,
        0, MPI_COMM_WORLD
    );

    if (rank != 0)
        basePrimes.resize(baseCount);

    MPI_Bcast(
        basePrimes.data(), baseCount, MPI_INT,
        0, MPI_COMM_WORLD
    );

    // Sieve the assigned odd-number range
    for (int p : basePrimes)
    {
        if (p == 2)
            continue;

        long long firstMultiple =
            ((low + p - 1) / p) * p;

        if (firstMultiple < 1LL * p * p)
            firstMultiple = 1LL * p * p;

        // Only mark odd multiples
        if (firstMultiple % 2 == 0)
            firstMultiple += p;

        for (long long j = firstMultiple;
             j <= high;
             j += 2LL * p)
        {
            int index = static_cast<int>((j - low) / 2);

            isPrime[index] = false;
        }
    }

    // Count local prime numbers
    long long localPrimeCount = 0;

    for (int i = 0; i < localCount; i++)
    {
        if (isPrime[i])
            localPrimeCount++;
    }

    // Combine counts from all processes
    long long totalPrimeCount = 0;

    MPI_Reduce(
        &localPrimeCount,
        &totalPrimeCount,
        1,
        MPI_LONG_LONG,
        MPI_SUM,
        0,
        MPI_COMM_WORLD
    );

    double localElapsed = MPI_Wtime() - startTime;

    double elapsedTime = 0;

    MPI_Reduce(
        &localElapsed,
        &elapsedTime,
        1,
        MPI_DOUBLE,
        MPI_MAX,
        0,
        MPI_COMM_WORLD
    );

    if (rank == 0)
    {
        // Include prime number 2
        totalPrimeCount++;

        cout << "\nSIEVE OF ERATOSTHENES - MPI\n";

        cout << "Maximum Number: " << n << endl;

        cout << "Number of Processes: "
             << size << endl;

        cout << "Total Prime Numbers: "
             << totalPrimeCount << endl;

        cout << "Elapsed Time: "
             << elapsedTime << " seconds\n";
    }

    MPI_Finalize();

    return 0;
}
