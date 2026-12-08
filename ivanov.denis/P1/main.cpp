#include <iostream>

int main() {
    long long pth_count = 0;

    long long min_val = 0;
    long long min_count = 0;
    bool has_min = false;

    long long a = 0;
    long long b = 0;
    int seen = 0;

    bool terminated = false;
    int value;

    while (std::cin >> value) {
        if (value == 0) {
            terminated = true;
            break;
        }

        if (!has_min) {
            min_val = value;
            min_count = 1;
            has_min = true;
        } else {
            if (value < min_val) {
                min_val = value;
                min_count = 1;
            } else if (value == min_val) {
                ++min_count;
            }
        }

        long long c = value;

        if (seen == 0) {
            a = c;
            ++seen;
        } else if (seen == 1) {
            b = c;
            ++seen;
        } else {
            long long a2 = a * a;
            long long b2 = b * b;
            long long c2 = c * c;
            if (a2 + b2 == c2) {
                ++pth_count;
            }
            a = b;
            b = c;
        }
    }

    if (!terminated) {
        std::cerr << "Invalid input\n";
        return 1;
    }

    std::cout << pth_count << '\n';
    std::cout << min_count << '\n';

    return 0;
}
