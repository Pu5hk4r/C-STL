#include <iostream>
#include <map>
#include <string>
#include <vector>

// Utility function to print a multimap
template<typename Key, typename T>
void printMultimap(const std::multimap<Key, T>& m, const std::string& label = "Multimap") {
    std::cout << label << ": "; // Print the label for the multimap
    for (const auto& pair : m) { // Iterate through multimap entries
        std::cout << "{" << pair.first << ": " << pair.second << "} "; // Print key-value pair
    }
    std::cout << std::endl; // New line after printing
}

// Custom struct for Point to demonstrate multimap with user-defined key type
struct Point {
    int x, y;
    Point(int x_, int y_) : x(x_), y(y_) {} // Constructor for Point
    // Overload < operator for multimap key comparison
    bool operator<(const Point& other) const {
        return x * x + y * y < other.x * other.x + other.y * other.y; // Compare by distance from origin
    }
    // Overload << operator for easy printing
    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        os << "(" << p.x << "," << p.y << ")"; // Print Point as (x,y)
        return os;
    }
};

// Overload printMultimap for Point key type
template<typename T>
void printMultimap(const std::multimap<Point, T>& m, const std::string& label = "Multimap") {
    std::cout << label << ": "; // Print the label for the multimap
    for (const auto& pair : m) { // Iterate through multimap entries
        std::cout << "{" << pair.first << ": " << pair.second << "} "; // Print Point key and value
    }
    std::cout << std::endl; // New line after printing
}

int main() {
    // 1. Basic Multimap Operations with string-int (default std::less comparator)
    std::multimap<std::string, int> m1; // Create empty multimap of string to int
    m1.insert({"Alice", 100}); // Insert key-value pair
    m1.emplace("Alice", 150); // Construct and insert another value for key "Alice"
    m1.insert({"Bob", 200}); // Insert key-value pair
    m1.emplace("Bob", 250); // Construct and insert another value for key "Bob"
    printMultimap(m1, "m1 (string, int)"); // Print multimap m1
    // Print size and empty status
    std::cout << "m1 size: " << m1.size() << ", empty: " << (m1.empty() ? "true" : "false") << std::endl;
    m1.erase("Alice"); // Erase all entries with key "Alice"
    printMultimap(m1, "m1 after erase('Alice')"); // Print multimap after erase
    m1.clear(); // Clear all entries
    printMultimap(m1, "m1 after clear"); // Print empty multimap

    // 2. Multimap with int-double (custom comparator: std::greater)
    std::multimap<int, double, std::greater<int>> m2; // Create multimap with descending key order
    m2.insert({1, 1.5}); // Insert key-value pair
    m2.emplace(1, 1.7); // Construct and insert another value for key 1
    m2.insert({2, 2.5}); // Insert key-value pair
    m2.emplace(2, 2.7); // Construct and insert another value for key 2
    printMultimap(m2, "m2 (int, double, greater)"); // Print multimap m2
    // Find all values for key 1
    auto range = m2.equal_range(1); // Get range of values for key 1
    std::cout << "Values for key 1: "; // Print values for key 1
    for (auto it = range.first; it != range.second; ++it) { // Iterate over range
        std::cout << it->second << " "; // Print each value
    }
    std::cout << std::endl;
    // Print count of key 1
    std::cout << "m2 count(1): " << m2.count(1) << std::endl;

    // 3. Multimap with custom Point key type
    std::multimap<Point, std::string> m3; // Create multimap with Point keys
    m3.emplace(Point(1, 2), "PointA"); // Insert Point(1,2) -> "PointA"
    m3.emplace(Point(1, 2), "PointA2"); // Insert another value for Point(1,2)
    m3.emplace(Point(3, 4), "PointB"); // Insert Point(3,4) -> "PointB"
    printMultimap(m3, "m3 (Point, string)"); // Print multimap m3
    // Access lower_bound
    auto lb = m3.lower_bound(Point(2, 2)); // Find first key not less than Point(2,2)
    if (lb != m3.end()) { // Check if found
        std::cout << "Lower bound for Point(2,2): {" << lb->first << ": " << lb->second << "}" << std::endl;
    }

    // 4. DSA Example: Group Elements by Category
    std::vector<std::pair<std::string, int>> items = {{"fruit", 10}, {"vegetable", 20}, {"fruit", 15}, {"vegetable", 25}}; // Input vector
    std::multimap<std::string, int> m4; // Create multimap for grouping
    for (const auto& item : items) { // Insert items into multimap
        m4.insert(item);
    }
    printMultimap(m4, "m4 (category counts)"); // Print grouped multimap
    // Print all values for key "fruit"
    auto fruit_range = m4.equal_range("fruit"); // Get range for key "fruit"
    std::cout << "Values for key 'fruit': "; // Print values for key "fruit"
    for (auto it = fruit_range.first; it != fruit_range.second; ++it) { // Iterate over range
        std::cout << it->second << " "; // Print each value
    }
    std::cout << std::endl;

    // 5. DSA Example: Range Queries
    std::multimap<int, std::string> m5; // Create multimap for range queries
    m5.insert({1, "one"}); // Insert key-value pairs
    m5.insert({1, "one_again"}); // Insert another value for key 1
    m5.insert({3, "three"}); // Insert key-value pair
    m5.insert({5, "five"}); // Insert key-value pair
    printMultimap(m5, "m5 (int, string)"); // Print multimap m5
    // Range query: keys in [2, 4]
    auto range_start = m5.lower_bound(2); // Find first key >= 2
    auto range_end = m5.upper_bound(4); // Find first key > 4
    std::cout << "Keys in range [2, 4]: "; // Print range query results
    for (auto it = range_start; it != range_end; ++it) { // Iterate over range
        std::cout << "{" << it->first << ": " << it->second << "} "; // Print key-value pair
    }
    std::cout << std::endl; // New line

    return 0; // End program
}