#include <iostream>

namespace ivanov {

bool isTriple(long long x, long long y, long long z) {
    return x * x + y * y == z * z ||
           x * x + z * z == y * y ||
           y * y + z * z == x * x;
}

}

int main() {
    using namespace ivanov;

    int value = 0;
    int a = 0, b = 0;
    size_t count = 0;
    size_t pyth = 0;
    int min_val = 0;
    size_t min_cnt = 0;

    while (std::cin >> value && value != 0) {
        if (count >= 2 && isTriple(a, b, value)) {
            ++pyth;
        }
        a = b;
        b = value;

        if (count == 0 || value < min_val) {
            min_val = value;
            min_cnt = 1;
        } else if (value == min_val) {
            ++min_cnt;
        }
        ++count;
    }

    if (std::cin.fail() && !std::cin.eof()) {
        std::cerr << "Error: invalid input\n";
        return 1;
    }

    std::cout << pyth << "\n" << min_cnt << "\n";
    return 0;
}
