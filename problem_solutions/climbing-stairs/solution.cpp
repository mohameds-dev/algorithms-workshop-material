#include <bits/stdc++.h>
#include <cassert>
using namespace std;
void test_solution();

class Solution {
public:
    // Pull DP: look backward to previous steps
    int climbStairs(int n) {
        vector<int> mem(n + 2, 0);
        mem[0] = 1;
        mem[1] = 1;

        for (int i = 2; i <= n; ++i) {
            mem[i] = mem[i - 1] + mem[i - 2];
        }

        return mem[n];
    }

    // Push DP: look forward and distribute ways to reachable steps
    int climbStairsPush(int n) {
        vector<int> mem(n + 2, 0);
        mem[0] = 1;

        for (int i = 0; i < n; ++i) {
            mem[i + 1] += mem[i];
            mem[i + 2] += mem[i];
        }

        return mem[n];
    }
};


int main() {
    test_solution(); // Comment this out to run with custom inputs
    return 0;
}


// testing code
void test_solution() {
    Solution sol;
    assert(sol.climbStairs(2) == 2);
    assert(sol.climbStairs(3) == 3);
    assert(sol.climbStairs(5) == 8);
    assert(sol.climbStairsPush(5) == 8);
}
