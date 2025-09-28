#include <iostream>
#include <map>
#include <string>
#include <vector>

// Utility function to print a map
template<typename Key, typename T>
void printMap(const std::map<Key, T>& m, const std::string& label = "Map") {
    std::cout << label << ": "; // Print the label for the map
    for (const auto& pair : m) { // Iterate through map entries
        std::cout << "{" << pair.first << ": " << pair.second << "} "; // Print key-value pair
    }
    std::cout << std::endl; // New line after printing
}

// Custom struct for Point to demonstrate map with user-defined key type
struct Point {
    int x, y;
    Point(int x_, int y_) : x(x_), y(y_) {} // Constructor for Point
    // Overload < operator for map key comparison
    bool operator<(const Point& other) const {
        return x * x + y * y < other.x * other.x + other.y * other.y; // Compare by distance from origin
    }
    // Overload << operator for easy printing
    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        os << "(" << p.x << "," << p.y << ")"; // Print Point as (x,y)
        return os;
    }
};

// Overload printMap for Point key type
template<typename T>
void printMap(const std::map<Point, T>& m, const std::string& label = "Map") {
    std::cout << label << ": "; // Print the label for the map
    for (const auto& pair : m) { // Iterate through map entries
        std::cout << "{" << pair.first << ": " << pair.second << "} "; // Print Point key and value
    }
    std::cout << std::endl; // New line after printing
}

int main() {
    // 1. Basic Map Operations with string-int (default std::less comparator)
    std::map<std::string, int> m1; // Create empty map of string to int
    m1.insert({"Alice", 100}); // Insert key-value pair
    m1.emplace("Bob", 200); // Construct and insert key-value pair in-place
    m1["Charlie"] = 300; // Insert or update using operator[]
    printMap(m1, "m1 (string, int)"); // Print map m1
    std::cout << "m1 size: " << m1.size() << ", empty: " << (m1.empty() ? "true" : "false") 
              << ", m1['Alice']: " << m1["Alice"] << std::endl; // Print size, empty status, and value
    m1.erase("Bob"); // Erase by key
    printMap(m1, "m1 after erase('Bob')"); // Print map after erase
    m1.clear(); // Clear all entries
    printMap(m1, "m1 after clear"); // Print empty map

    // 2. Map with int-double (custom comparator: std::greater)
    std::map<int, double, std::greater<int>> m2; // Create map with descending key order
    m2.insert({1, 1.5}); // Insert key-value pair
    m2.emplace(2, 2.5); // Construct and insert in-place
    m2[3] = 3.5; // Insert or update using operator[]
    printMap(m2, "m2 (int, double, greater)"); // Print map m2
    // Find key and access value
    auto it = m2.find(2); // Find iterator to key 2
    if (it != m2.end()) { // Check if key exists
        std::cout << "Found key 2: " << it->second << std::endl; // Print value
    }
    std::cout << "m2 count(1): " << m2.count(1) << std::endl; // Print count of key 1

    // 3. Map with custom Point key type
    std::map<Point, std::string> m3; // Create map with Point keys
    m3.emplace(Point(1, 2), "PointA"); // Insert Point(1,2) -> "PointA"
    m3.emplace(Point(3, 4), "PointB"); // Insert Point(3,4) -> "PointB"
    printMap(m3, "m3 (Point, string)"); // Print map m3
    // Access lower_bound
    auto lb = m3.lower_bound(Point(2, 2)); // Find first key not less than Point(2,2)
    if (lb != m3.end()) { // Check if found
        std::cout << "Lower bound for Point(2,2): {" << lb->first << ": " << lb->second << "}" << std::endl;
    }

    // 4. DSA Example: Frequency Counter
    std::vector<std::string> words = {"apple", "banana", "apple", "cherry", "banana"}; // Input vector
    std::map<std::string, int> m4; // Create map for frequency counting
    for (const auto& word : words) { // Count frequency of each word
        m4[word]++; // Increment count using operator[]
    }
    printMap(m4, "m4 (word frequencies)"); // Print frequency map

    // 5. DSA Example: Range Queries
    std::map<int, std::string> m5; // Create map for range queries
    m5.insert({1, "one"}); // Insert key-value pairs
    m5.insert({3, "three"});
    m5.insert({5, "five"});
    printMap(m5, "m5 (int, string)"); // Print map m5
    // Range query: keys in [2, 4]
    auto range_start = m5.lower_bound(2); // Find first key >= 2
    auto range_end = m5.upper_bound(4); // Find first key > 4
    std::cout << "Keys in range [2, 4]: "; // Print range query results
    for (auto it = range_start; it != range_end; ++it) { // Iterate over range
        std::cout << "{" << it->first << ": " << it->second << "} ";
    }
    std::cout << std::endl; // New line

    return 0; // End program
}