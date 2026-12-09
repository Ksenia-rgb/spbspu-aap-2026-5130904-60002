#include <iostream>

namespace student {

bool isTriple(long long x, long long y, long long z) {
    const long long a2 = x * x;
    const long long b2 = y * y;
    const long long c2 = z * z;
    return (a2 + b2 == c2) || (a2 + c2 == b2) || (b2 + c2 == a2);
}

}

int main() {
    using namespace student;

    int value = 0; // Исправлено: добавлена инициализация
    int a = 0, b = 0;
    int have = 0;
    size_t pyth_count = 0;

    bool have_min = false;
    int min_val = 0;
    size_t min_count = 0;

    while (std::cin >> value) {
        if (value == 0) break;

        if (have >= 2) {
            if (isTriple(a, b, value)) {
                ++pyth_count;
            }
        }
        a = b;
        b = value;
        if (have < 2) ++have;

        if (!have_min) {
            min_val = value;
            min_count = 1;
            have_min = true;
        } else if (value < min_val) {
            min_val = value;
            min_count = 1;
        } else if (value == min_val) {
            ++min_count;
        }
    }

    if (std::cin.fail() && !std::cin.eof()) {
        std::cerr << "Error: invalid input\n";
        return 1;
    }

    int rc = 0;

    if (have < 3) {
        std::cerr << "Error [PTH-TRP]: too few elements for a Pythagorean triple\n";
        rc = 2;
    } else {
        std::cout << pyth_count << "\n";
    }

    if (!have_min) {
        std::cerr << "Error [CNT-MIN]: empty sequence\n";
        rc = 2;
    } else {
        std::cout << min_count << "\n";
    }

    return rc;
}
