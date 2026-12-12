// Sanitizers lesson. This program has TWO real bugs.
// Build with the debug preset, run ./build/debug/00-setup/hello/buggy,
// and read what AddressSanitizer / UBSan print. Then fix both bugs.
#include <iostream>
#include <vector>

int sum_first_n(const std::vector<int>& values, int n)
{
    const int* p = values.data();    // raw pointer access, like a lot of older C++ code
    int sum = 0;
    for (int i = 0; i <= n; ++i) {   // look carefully at this loop condition
        sum += p[i];
    }
    return sum;
}

int main()
{
    std::vector<int> data{1, 2, 3, 4, 5};
    std::cout << "sum = " << sum_first_n(data, 5) << '\n';

    int big = 2'147'483'647;   // largest 32-bit int
    big = big + 1;             // what does UBSan say about this?
    std::cout << "big = " << big << '\n';
}
