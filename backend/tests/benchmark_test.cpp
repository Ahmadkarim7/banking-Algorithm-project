#include <iostream>
#include <exception>
#include "Benchmark.h"

using namespace std;

int main()
{
    cout << "Banking DSA Performance Benchmark\n";

    try
    {
        Benchmark::run();
    }
    catch (const exception& error)
    {
        cerr << error.what() << "\n";

        return 1;
    }

    return 0;
}