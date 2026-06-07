#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>
#include <iomanip>
int knapsack(int W, const std::vector<int>& wt, const std::vector<int>& val, int n) {
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(W + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int w = 1; w <= W; w++) {
            if (wt[i - 1] <= w) {
                // Maximum of including the item vs excluding it
                dp[i][w] = std::max(val[i - 1] + dp[i - 1][w - wt[i - 1]], dp[i - 1][w]);
            } else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }
    return dp[n][W];
}
std::vector<int> generateRandomVector(size_t size) {
    std::vector<int> vec(size);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 1000000);

    for (size_t i = 0; i < size; ++i) {
        vec[i] = dis(gen);
    }
    return vec;
}
int main() {
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "\n=========================================\n";
    std::cout << "3. BENCHMARKING 0/1 KNAPSACK (DP)\n";
    std::cout << "=========================================\n";
    struct KnapsackTestCase {
        int capacity;
        std::vector<int> weights;
        std::vector<int> values;
    };
    std::vector<KnapsackTestCase> kpTests = {
        {50, {10, 20, 30}, {60, 100, 120}},
        {100, {10, 20, 30, 40, 50, 15, 25, 35, 45, 55}, {50, 60, 70, 80, 90, 100, 110, 120, 130, 140}}
    };
    for (size_t i = 0; i < kpTests.size(); i++) {
        int n = kpTests[i].weights.size();
        int W = kpTests[i].capacity;
        auto start = std::chrono::high_resolution_clock::now();
        int maxValue = knapsack(W, kpTests[i].weights, kpTests[i].values, n);
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;
        std::cout << "Items (N): " << std::setw(2) << n 
                  << " | Capacity (W): " << std::setw(3) << W 
                  << " | Max Value Obtained: " << std::setw(4) << maxValue 
                  << " | Runtime: " << std::setw(8) << duration.count() << " ms\n";
    }
    return 0;
}