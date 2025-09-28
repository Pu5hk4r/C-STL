#include <iostream>
#include <vector>
#include <map>
#include <tuple>
#include <algorithm>
#include <string>

// Utility function to print a nested pair
template<typename T1, typename T2, typename T3>
void printNestedPair(const std::pair<T1, std::pair<T2, T3>>& p, const std::string& label = "Nested Pair") {
    std::cout << label << ": (" << p.first << ", (" << p.second.first << ", " << p.second.second << "))" << std::endl;
}

// Utility function to print a vector of nested pairs
template<typename T1, typename T2, typename T3>
void printVectorNestedPairs(const std::vector<std::pair<T1, std::pair<T2, T3>>>& vec, const std::string& label = "Vector of Nested Pairs") {
    std::cout << label << ": ";
    for (const auto& p : vec) {
        std::cout << "(" << p.first << ", (" << p.second.first << ", " << p.second.second << ")) ";
    }
    std::cout << std::endl;
}

// Utility function to print a tuple (3 elements)
template<typename T1, typename T2, typename T3>
void printTuple(const std::tuple<T1, T2, T3>& t, const std::string& label = "Tuple") {
    std::cout << label << ": (" << std::get<0>(t) << ", " << std::get<1>(t) << ", " << std::get<2>(t) << ")" << std::endl;
}

// Utility function to print a vector of tuples
template<typename T1, typename T2, typename T3>
void printVectorTuples(const std::vector<std::tuple<T1, T2, T3>>& vec, const std::string& label = "Vector of Tuples") {
    std::cout << label << ": ";
    for (const auto& t : vec) {
        std::cout << "(" << std::get<0>(t) << ", " << std::get<1>(t) << ", " << std::get<2>(t) << ") ";
    }
    std::cout << std::endl;
}

// DSA Example: Create a nested pair dynamically
template<typename T1, typename T2, typename T3>
std::pair<T1, std::pair<T2, T3>> createNestedPair(T1 first, T2 second_first, T3 second_second) {
    return std::make_pair(first, std::make_pair(second_first, second_second));
}

// DSA Example: Create a tuple dynamically
template<typename T1, typename T2, typename T3>
std::tuple<T1, T2, T3> createTuple(T1 first, T2 second, T3 third) {
    return std::make_tuple(first, second, third);
}

int main() {
    // 1. Basic Operations: Nested Pair and Tuple
    std::cout << "=== Basic Nested Pair and Tuple Operations ===" << std::endl;
    // Nested pair: int, (string, double)
    std::pair<int, std::pair<std::string, double>> p1 = createNestedPair(1, std::string("Alice"), 95.5);
    printNestedPair(p1, "p1 (int, (string, double))");

    // Tuple: int, string, double
    std::tuple<int, std::string, double> t1 = createTuple(1, std::string("Alice"), 95.5);
    printTuple(t1, "t1 (int, string, double)");

    // Accessing elements
    std::cout << "p1.first: " << p1.first << ", p1.second.first: " << p1.second.first 
              << ", p1.second.second: " << p1.second.second << std::endl;
    std::cout << "t1 elements: " << std::get<0>(t1) << ", " << std::get<1>(t1) 
              << ", " << std::get<2>(t1) << std::endl;

    // Comparison (lexicographical)
    std::pair<int, std::pair<int, int>> p2 = createNestedPair(1, 2, 3);
    std::pair<int, std::pair<int, int>> p3 = createNestedPair(1, 2, 4);
    std::cout << "p2 < p3: " << (p2 < p3 ? "true" : "false") << std::endl;

    std::tuple<int, int, int> t2 = createTuple(1, 2, 3);
    std::tuple<int, int, int> t3 = createTuple(1, 2, 4);
    std::cout << "t2 < t3: " << (t2 < t3 ? "true" : "false") << std::endl;

    // 2. DSA Example: Sorting Nested Pairs and Tuples (Leaderboard)
    std::cout << "\n=== Sorting Nested Pairs and Tuples (Leaderboard) ===" << std::endl;
    // Nested pair: name, (score, rank)
    std::vector<std::pair<std::string, std::pair<double, int>>> leaderboard_pairs = {
        createNestedPair(std::string("Alice"), 95.5, 1),
        createNestedPair(std::string("Bob"), 88.0, 3),
        createNestedPair(std::string("Charlie"), 92.5, 2)
    };
    printVectorNestedPairs(leaderboard_pairs, "Pairs before sorting");

    // Sort pairs by score (descending), then rank (ascending)
    std::sort(leaderboard_pairs.begin(), leaderboard_pairs.end(),
              [](const auto& a, const auto& b) {
                  if (a.second.first != b.second.first) {
                      return a.second.first > b.second.first; // Sort by score
                  }
                  return a.second.second < b.second.second; // Break ties by rank
              });
    printVectorNestedPairs(leaderboard_pairs, "Pairs after sorting by score, then rank");

    // Tuple: name, score, rank
    std::vector<std::tuple<std::string, double, int>> leaderboard_tuples = {
        createTuple(std::string("Alice"), 95.5, 1),
        createTuple(std::string("Bob"), 88.0, 3),
        createTuple(std::string("Charlie"), 92.5, 2)
    };
    printVectorTuples(leaderboard_tuples, "Tuples before sorting");

    // Sort tuples by score (descending), then rank (ascending)
    std::sort(leaderboard_tuples.begin(), leaderboard_tuples.end(),
              [](const auto& a, const auto& b) {
                  if (std::get<1>(a) != std::get<1>(b)) {
                      return std::get<1>(a) > std::get<1>(b); // Sort by score
                  }
                  return std::get<2>(a) < std::get<2>(b); // Break ties by rank
              });
    printVectorTuples(leaderboard_tuples, "Tuples after sorting by score, then rank");

    // 3. DSA Example: Graph Representation
    std::cout << "\n=== Graph Representation ===" << std::endl;
    // Nested pair: source, (destination, weight)
    std::vector<std::vector<std::pair<int, std::pair<int, double>>>> adj_list_pairs(3);
    adj_list_pairs[0].push_back(createNestedPair(0, 1, 2.5)); // Edge 0->1, weight 2.5
    adj_list_pairs[0].push_back(createNestedPair(0, 2, 1.5)); // Edge 0->2, weight 1.5
    adj_list_pairs[1].push_back(createNestedPair(1, 2, 3.0)); // Edge 1->2, weight 3.0

    for (size_t i = 0; i < adj_list_pairs.size(); ++i) {
        std::cout << "Vertex " << i << " edges (pairs): ";
        for (const auto& edge : adj_list_pairs[i]) {
            std::cout << "(" << edge.first << " -> " << edge.second.first 
                      << ", weight " << edge.second.second << ") ";
        }
        std::cout << std::endl;
    }

    // Tuple: source, destination, weight, priority
    std::vector<std::vector<std::tuple<int, int, double, int>>> adj_list_tuples(3);
    adj_list_tuples[0].push_back(createTuple(0, 1, 2.5, 1)); // Edge 0->1, weight 2.5, priority 1
    adj_list_tuples[0].push_back(createTuple(0, 2, 1.5, 2)); // Edge 0->2, weight 1.5, priority 2
    adj_list_tuples[1].push_back(createTuple(1, 2, 3.0, 1)); // Edge 1->2, weight 3.0, priority 1

    for (size_t i = 0; i < adj_list_tuples.size(); ++i) {
        std::cout << "Vertex " << i << " edges (tuples): ";
        for (const auto& edge : adj_list_tuples[i]) {
            std::cout << "(" << std::get<0>(edge) << " -> " << std::get<1>(edge) 
                      << ", weight " << std::get<2>(edge) << ", priority " << std::get<3>(edge) << ") ";
        }
        std::cout << std::endl;
    }

    // 4. DSA Example: Key-Value Store with Map
    std::cout << "\n=== Key-Value Store with Map ===" << std::endl;
    // Nested pair: ID, (grade, status)
    std::map<std::string, std::pair<int, std::string>> student_records_pairs;
    student_records_pairs["Alice"] = createNestedPair(101, std::string("A+")).second;
    student_records_pairs["Bob"] = createNestedPair(102, std::string("B")).second;
    for (const auto& record : student_records_pairs) {
        std::cout << "Student: " << record.first 
                  << ", ID: " << record.second.first 
                  << ", Grade: " << record.second.second << std::endl;
    }

    // Tuple: ID, grade, status