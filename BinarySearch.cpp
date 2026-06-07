#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>
#include <iomanip>
int binarySearch(const std::vector<int>& arr, const int target) {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return mid;
        if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}
std::vector<int> generateRandomVector(const size_t size) {
    std::vector<int> vec(size);
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 1000000);
    for (size_t i = 0; i < size; ++i) {
        vec[i] = dis(gen);
    }
    return vec;
}
int main() {
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "\n=========================================\n";
    std::cout << "2. BENCHMARKING BINARY SEARCH\n";
    std::cout << "=========================================\n";
    const std::vector<size_t> searchSizes = {10000, 100000, 1000000};
    for (const size_t size : searchSizes) {
        std::vector<int> data = generateRandomVector(size);
        std::sort(data.begin(), data.end());
        const int target = data[size / 2];
        const auto start = std::chrono::high_resolution_clock::now();
        const int result = binarySearch(data, target);
        const auto end = std::chrono::high_resolution_clock::now();
        const std::chrono::duration<double, std::micro> duration = end - start;
        std::cout << "Input Size: " << std::setw(7) << size 
                  << " | Found at Index: " << std::setw(6) << result 
                  << " | Runtime: " << std::setw(8) << duration.count() << " microseconds\n";
    }
    return 0;
}