#include <cassert>

using namespace std;
void test_solution();

long long gcd(long long a, long long b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

long long largest_square_tile(long long length, long long width) {
    return gcd(length, width);
}


int main() {
    test_solution();
    return 0;
}


// testing code
void test_solution() {
    assert(largest_square_tile(12, 8) == 4);
    assert(largest_square_tile(8, 12) == 4);
    assert(largest_square_tile(35, 15) == 5);
    assert(largest_square_tile(89, 17) == 1);
    assert(largest_square_tile(1680, 640) == 80);
    assert(largest_square_tile(100, 25) == 25);
    assert(largest_square_tile(7, 5) == 1);
    assert(largest_square_tile(10, 10) == 10);
    assert(largest_square_tile(1, 7) == 1);
    assert(largest_square_tile(1, 1) == 1);
    assert(largest_square_tile(240, 46) == 2);
}
