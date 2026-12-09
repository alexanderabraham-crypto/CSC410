
#include <iostream>
#include <chrono>

using namespace std;
using namespace chrono;

double f(double x)
{
    return 4.0 / (1.0 + x * x);
}

int main()
{
    const long long intervals = 1000000000LL;

    double a = 0.0;
    double b = 1.0;

    double h = (b - a) / intervals;

    auto start = high_resolution_clock::now();

    double sum = (f(a) + f(b)) / 2.0;

    for (long long i = 1; i < intervals; i++)
    {
        double x = a + i * h;
        sum += f(x);
    }

    double pi = h * sum;

    auto end = high_resolution_clock::now();

    duration<double> elapsed = end - start;

    cout << "\nTRAPEZOIDAL RULE - SEQUENTIAL\n";
    cout << "Intervals: " << intervals << endl;
    cout << "Estimated Pi: " << pi << endl;
    cout << "Elapsed Time: "
         << elapsed.count() << " seconds\n";

    return 0;
}
