#include <iostream>
#include <unordered_map>
#include <string>
#include <vector>
#include <functional>

// Utility function to print an unordered_map
template<typename Key, typename T>
void printUnorderedMap(const std::unordered_map<Key, T>& m, const std::string& label = "Unordered Map") {
    std::cout << label << ": "; // Print the label for the unordered_map
    for (const auto& pair : m) { // Iterate through unordered_map entries
        std::cout << "{" << pair.first << ": " << pair.second << "} "; // Print key-value pair
    }
    std::cout << std::endl; // New line after printing
}

// Custom struct for Point to demonstrate unordered_map with user-defined key type
struct Point {
    int x, y;
    Point(int x_, int y_) : x(x_), y(y_) {} // Constructor for Point
    // Overload == operator for equality comparison
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y; // Compare x and y for equality
    }
    // Overload << operator for easy printing
    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        os << "(" << p.x << "," << p.y << ")"; // Print Point as (x,y)
        return os;
    }
};

// Hash function for Point to use as key in unordered_map
namespace std {
    template<>
    struct hash<Point> {
        size_t operator()(const Point& p) const {
            return std::hash<int>()(p.x) ^ (std::hash<int>()(p.y) << 1); // Combine x and y hashes
        }
    };
}

// Overload printUnorderedMap for Point key type
template<typename T>
void printUnorderedMap(const std::unordered_map<Point, T>& m, const std::string& label = "Unordered Map") {
    std::cout << label << ": "; // Print the label for the unordered_map
    for (const auto& pair : m) { // Iterate through unordered_map entries
        std::cout << "{" << pair.first << ": " << pair.second << "} "; // Print Point key and value
    }
    std::cout << std::endl; // New line after printing
}

int main() {
    // 1. Basic Unordered Map Operations with string-int
    std::unordered_map<std::string, int> m1; // Create empty unordered_map of string to int
    m1.insert({"Alice", 100}); // Insert key-value pair
    m1.emplace("Bob", 200); // Construct and insert key-value pair in-place
    m1["Charlie"] = 300; // Insert or update using operator[]
    printUnorderedMap(m1, "m1 (string, int)"); // Print unordered_map m1
    // Print size, empty status, and value for key "Alice"
    std::cout << "m1 size: " << m1.size() << ", empty: " << (m1.empty() ? "true" : "false") 
              << ", m1['Alice']: " << m1["Alice"] << std::endl;
    m1.erase("Bob"); // Erase by key
    printUnorderedMap(m1, "m1 after erase('Bob')"); // Print unordered_map after erase
    m1.clear(); // Clear all entries
    printUnorderedMap(m1, "m1 after clear"); // Print empty unordered_map

    // 2. Unordered Map with int-double
    std::unordered_map<int, double> m2; // Create unordered_map with int keys and double values
    m2.insert({1, 1.5}); // Insert key-value pair
    m2.emplace(2, 2.5); // Construct and insert in-place
    m2[3] = 3.5; // Insert or update using operator[]
    printUnorderedMap(m2, "m2 (int, double)"); // Print unordered_map m2
    // Find key and access value
    auto it = m2.find(2); // Find iterator to key 2
    if (it != m2.end()) { // Check if key exists
        std::cout << "Found key 2: " << it->second << std::endl; // Print value
    }
    // Print count of key 1
    std::cout << "m2 count(1): " << m2.count(1) << std::endl;
    // Print bucket-related information
    std::cout << "m2 bucket_count: " << m2.bucket_count() 
              << ", load_factor: " << m2.load_factor() << std::endl;

    // 3. Unordered Map with custom Point key type
    std::unordered_map<Point, std::string> m3; // Create unordered_map with Point keys
    m3.emplace(Point(1, 2), "PointA"); // Insert Point(1,2) -> "PointA"
    m3.emplace(Point(3, 4), "PointB"); // Insert Point(3,4) -> "PointB"
    printUnorderedMap(m3, "m3 (Point, string)"); // Print unordered_map m3
    // Access bucket for a key
    Point p(1, 2);
    std::cout << "Bucket for Point(1,2): " << m3.bucket(p) << std::endl;

    // 4. DSA Example: Frequency Counter
    std::vector<std::string> words = {"apple", "banana", "apple", "cherry", "banana"}; // Input vector
    std::unordered_map<std::string, int> m4; // Create unordered_map for frequency counting
    for (const auto& word : words) { // Count frequency of each word
        m4[word]++; // Increment count using operator[]
    }
    printUnorderedMap(m4, "m4 (word frequencies)"); // Print frequency unordered_map

    // 5. DSA Example: Key-Value Store with Optimization
    std::unordered_map<std::string, std::string> m5; // Create unordered_map for key-value store
    m5.reserve(10); // Reserve space for 10 elements to avoid rehashing
    m5.emplace("key1", "value1"); // Insert key-value pair
    m5.emplace("key2", "value2"); // Insert key-value pair
    m5["key3"] = "value3"; // Insert or update using operator[]
    printUnorderedMap(m5, "m5 (string, string)"); // Print unordered_map m5
    // Set max load factor and rehash
    m5.max_load_factor(0.5); // Set max load factor to 0.5
    m5.rehash(20); // Set minimum 20 buckets
    std::cout << "m5 after rehash: bucket_count: " << m5.bucket_count() 
              << ", load_factor: " << m5.load_factor() << std::endl;

    return 0; // End program
}