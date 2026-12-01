#include <cassert>
#include <vector>
#include <algorithm>

using namespace std;
void test_solution();

long long solve_knapsack(const vector<int>& weights, const vector<int>& values, int capacity) {
    int n = weights.size();
    vector<vector<long long>> dp(n + 1, vector<long long>(capacity + 1, 0));

    for (int i = 1; i <= n; ++i) {
        for (int w = 0; w <= capacity; ++w) {
            dp[i][w] = dp[i - 1][w];
            if (weights[i - 1] <= w) {
                dp[i][w] = max(dp[i][w], (long long)values[i - 1] + dp[i - 1][w - weights[i - 1]]);
            }
        }
    }

    return dp[n][capacity];
}

#include <iostream>


int main() {
    test_solution(); // Comment this out to run with custom inputs
    return 0;
}


// testing code
void test_solution() {
    vector<int> weights = {3, 4, 5};
    vector<int> values = {30, 50, 60};
    assert(solve_knapsack(weights, values, 8) == 90);
    assert(solve_knapsack({1}, {10}, 1) == 10);
    assert(solve_knapsack({5}, {10}, 3) == 0);
}
