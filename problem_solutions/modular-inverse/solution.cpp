#include <cassert>
#include <tuple>
#include <utility>
#include <vector>

using namespace std;
void test_solution();

tuple<long long, long long, long long> extended_gcd(long long a, long long b) {
    long long r0 = a, x0 = 1, y0 = 0;
    long long r1 = b, x1 = 0, y1 = 1;

    while (r1 != 0) {
        long long q = r0 / r1;
        long long r_next = r0 - q * r1;
        long long x_next = x0 - q * x1;
        long long y_next = y0 - q * y1;

        r0 = r1;
        x0 = x1;
        y0 = y1;

        r1 = r_next;
        x1 = x_next;
        y1 = y_next;
    }

    return {r0, x0, y0};
}

long long mod_inverse(long long value, long long mod) {
    if (mod <= 1) {
        return -1;
    }

    // Reduce value into [0, mod - 1] so extended_gcd only sees non-negative inputs
    long long reduced = ((value % mod) + mod) % mod;
    auto [g, x, y] = extended_gcd(reduced, mod);
    if (g != 1) {
        return -1;
    }

    return ((x % mod) + mod) % mod;
}


int main() {
    test_solution(); // Comment this out to run with custom inputs
    return 0;
}


// testing code
void test_solution() {
    assert(mod_inverse(3, 11) == 4);
    assert(mod_inverse(7, 26) == 15);
    assert(mod_inverse(10, 17) == 12);
    assert(mod_inverse(65536, 32677) == 22443);
    assert(mod_inverse(1, 5) == 1);
    assert(mod_inverse(18, 11) == 8);
    assert(mod_inverse(-4, 11) == 8);
    assert(mod_inverse(6, 9) == -1);
    assert(mod_inverse(0, 7) == -1);
    assert(mod_inverse(4, 1) == -1);

    for (auto [value, mod] : vector<pair<long long, long long>>{{3, 11}, {7, 26}, {10, 17}, {65536, 32677}, {18, 11}}) {
        long long inv = mod_inverse(value, mod);
        assert(inv >= 0 && inv < mod);
        assert(((value * inv) % mod + mod) % mod == 1);
    }
}
