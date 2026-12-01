#include <cassert>
#include <iostream>

using namespace std;
void test_solution();

int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

int min_potion_steps(int k) {
    int common_divisor = gcd(k, 100);
    return 100 / common_divisor;
}


int main() {
    test_solution(); // Comment this out to run with custom inputs
    return 0;
}


// testing code
void test_solution() {
    assert(min_potion_steps(3) == 100);
    assert(min_potion_steps(100) == 1);
    assert(min_potion_steps(25) == 4);
    assert(min_potion_steps(50) == 2);
    assert(min_potion_steps(20) == 5);
    assert(min_potion_steps(75) == 4);
    assert(min_potion_steps(1) == 100);
}
