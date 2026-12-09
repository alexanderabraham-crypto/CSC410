
#include <iostream>
#include <vector>
#include <cmath>
#include <chrono>

using namespace std;
using namespace chrono;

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
                isPrime[i] = false;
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

int main()
{
    const int n = 10000000;

    auto start = high_resolution_clock::now();

    vector<int> basePrimes =
        generateBasePrimes(static_cast<int>(sqrt(n)));

    int totalOdds = (n - 1) / 2;

    vector<bool> isPrime(totalOdds, true);

    long long low = 3;
    long long high = 3 + 2LL * (totalOdds - 1);

    for (int p : basePrimes)
    {
        if (p == 2)
            continue;

        long long firstMultiple =
            ((low + p - 1) / p) * p;

        if (firstMultiple < 1LL * p * p)
            firstMultiple = 1LL * p * p;

        if (firstMultiple % 2 == 0)
            firstMultiple += p;

        for (long long j = firstMultiple;
             j <= high; j += 2LL * p)
        {
            isPrime[(j - low) / 2] = false;
        }
    }

    long long primeCount = 1; // Include prime number 2

    for (bool prime : isPrime)
    {
        if (prime)
            primeCount++;
    }

    auto end = high_resolution_clock::now();

    duration<double> elapsed = end - start;

    cout << "\nSIEVE OF ERATOSTHENES - SEQUENTIAL\n";
    cout << "Maximum Number: " << n << endl;
    cout << "Total Prime Numbers: " << primeCount << endl;

    cout << "Elapsed Time: "
         << elapsed.count() << " seconds\n";

    return 0;
}

