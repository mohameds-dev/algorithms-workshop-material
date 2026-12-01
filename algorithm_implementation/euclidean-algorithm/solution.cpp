#include <cassert>
#include <tuple>
#include <utility>

using namespace std;
void test_solution();

long long gcd(long long a, long long b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

tuple<long long, long long, long long> extended_gcd(long long a, long long b) {
    if (b == 0) {
        return {a, 1, 0};
    }
    auto [g, prev_x, prev_y] = extended_gcd(b, a % b);
    long long x = prev_y;
    long long y = prev_x - (a / b) * prev_y;
    return {g, x, y};
}

tuple<long long, long long, long long> extended_gcd_table(long long a, long long b) {
    long long r_prev = a, x_prev = 1, y_prev = 0;
    long long r_curr = b, x_curr = 0, y_curr = 1;

    while (r_curr != 0) {
        long long q = r_prev / r_curr;
        long long r_next = r_prev - q * r_curr;
        long long x_next = x_prev - q * x_curr;
        long long y_next = y_prev - q * y_curr;

        r_prev = r_curr;
        x_prev = x_curr;
        y_prev = y_curr;

        r_curr = r_next;
        x_curr = x_next;
        y_curr = y_next;
    }

    return {r_prev, x_prev, y_prev};
}


int main() {
    test_solution();
    return 0;
}


// testing code
void test_solution() {
    assert(gcd(12, 8) == 4);
    assert(gcd(8, 12) == 4);
    assert(gcd(240, 46) == 2);
    assert(gcd(17, 13) == 1);
    assert(gcd(0, 5) == 5);
    assert(gcd(5, 0) == 5);
    assert(gcd(100, 100) == 100);

    const tuple<long long, long long, long long> cases[] = {
        {240, 46, 2},
        {46, 240, 2},
        {65536, 32677, 1},
        {12, 8, 4},
        {17, 13, 1},
        {100, 35, 5},
        {5, 0, 5},
        {0, 5, 5},
    };

    for (auto [a, b, expected_g] : cases) {
        auto [g_rec, x_rec, y_rec] = extended_gcd(a, b);
        assert(g_rec == expected_g);
        assert(a * x_rec + b * y_rec == expected_g);

        auto [g_tab, x_tab, y_tab] = extended_gcd_table(a, b);
        assert(g_tab == expected_g);
        assert(a * x_tab + b * y_tab == expected_g);
    }
}
