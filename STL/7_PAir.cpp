#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <string>

// Utility function to print a pair (templated)
template<typename T1, typename T2>
void printPair(const std::pair<T1, T2>& p, const std::string& label = "Pair") {
    std::cout << label << ": (" << p.first << ", " << p.second << ")" << std::endl;
}

// Utility function to print a vector of pairs
template<typename T1, typename T2>
void printVectorPairs(const std::vector<std::pair<T1, T2>>& vec, const std::string& label = "Vector of Pairs") {
    std::cout << label << ": ";
    for (const auto& p : vec) {
        std::cout << "(" << p.first << ", " << p.second << ") ";
    }
    std::cout << std::endl;
}

// DSA Example 1: Find min and max in an array using pair
template<typename T>
std::pair<T, T> findMinMax(const std::vector<T>& arr) {
    if (arr.empty()) {
        return std::make_pair(T{}, T{});
    }
    T min_val = arr[0];
    T max_val = arr[0];
    for (const auto& x : arr) {
        min_val = std::min(min_val, x);
        max_val = std::max(max_val, x);
    }
    return std::make_pair(min_val, max_val);
}

int main() {
    // 1. Basic Pair Operations (Different Types)
    std::cout << "=== Basic Pair Operations ===" << std::endl;
    // Pair with int and string
    std::pair<int, std::string> p1 = std::make_pair(1, "Alice");
    printPair(p1, "p1 (int, string)");

    // Pair with double and int
    std::pair<double, int> p2 = {3.14, 42};
    printPair(p2, "p2 (double, int)");

    // Accessing elements
    std::cout << "p1.first: " << p1.first << ", p1.second: " << p1.second << std::endl;

    // Comparison
    std::pair<int, int> p3 = {1, 2};
    std::pair<int, int> p4 = {1, 3};
    std::cout << "p3 < p4: " << (p3 < p4 ? "true" : "false") << std::endl; // Lexicographical comparison

    // 2. DSA Example: Sorting Pairs (Leaderboard)
    std::cout << "\n=== Sorting Pairs (Leaderboard) ===" << std::endl;
    std::vector<std::pair<std::string, int>> leaderboard = {
        {"Alice", 100},
        {"Bob", 150},
        {"Charlie", 120}
    };
    printVectorPairs(leaderboard, "Before sorting");
    
    // Sort by score (descending)
    std::sort(leaderboard.begin(), leaderboard.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });
    printVectorPairs(leaderboard, "After sorting by score (descending)");

    // 3. DSA Example: Graph Representation (Adjacency List with Vertex-Weight Pairs)
    std::cout << "\n=== Graph Representation (Vertex-Weight Pairs) ===" << std::endl;
    // Adjacency list: vector of pairs (vertex, weight)
    std::vector<std::vector<std::pair<int, double>>> adj_list(3); // 3 vertices
    adj_list[0].push_back({1, 2.5}); // Edge 0->1 with weight 2.5
    adj_list[0].push_back({2, 1.5}); // Edge 0->2 with weight 1.5
    adj_list[1].push_back({2, 3.0}); // Edge 1->2 with weight 3.0

    for (size_t i = 0; i < adj_list.size(); ++i) {
        std::cout << "Vertex " << i << " edges: ";
        for (const auto& edge : adj_list[i]) {
            std::cout << "(to " << edge.first << ", weight " << edge.second << ") ";
        }
        std::cout << std::endl;
    }

    // 4. DSA Example: Min-Max Pair in Array
    std::cout << "\n=== Min-Max Pair in Array ===" << std::endl;
    std::vector<int> arr = {4, 2, 7, 1, 9, 3};
    auto min_max = findMinMax(arr);
    printPair(min_max, "Min-Max of array");

    // 5. DSA Example: Key-Value Store with Map of Pairs
    std::cout << "\n=== Key-Value Store with Map ===" << std::endl;
    std::map<std::string, std::pair<int, std::string>> student_records;
    student_records["Alice"] = {101, "A+"};
    student_records["Bob"] = {102, "B"};
    for (const auto& record : student_records) {
        std::cout << "Student: " << record.first 
                  << ", ID: " << record.second.first 
                  << ", Grade: " << record.second.second << std::endl;
    }

    return 0;
}