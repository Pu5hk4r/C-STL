#include <iostream>
#include <unordered_set>
#include <string>
#include <vector>
#include <functional>

// Utility function to print an unordered_set
template<typename T>
void printUnorderedSet(const std::unordered_set<T>& s, const std::string& label = "Unordered Set") {
    std::cout << label << ": "; // Print the label for the unordered_set
    for (const auto& item : s) { // Iterate through unordered_set elements
        std::cout << item << " "; // Print each element
    }
    std::cout << std::endl; // New line after printing
}

// Custom struct for Point to demonstrate unordered_set with user-defined type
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

// Hash function for Point to use in unordered_set
namespace std {
    template<>
    struct hash<Point> {
        size_t operator()(const Point& p) const {
            return std::hash<int>()(p.x) ^ (std::hash<int>()(p.y) << 1); // Combine x and y hashes
        }
    };
}

// Overload printUnorderedSet for Point type
template<>
void printUnorderedSet(const std::unordered_set<Point>& s, const std::string& label) {
    std::cout << label << ": "; // Print the label for the unordered_set
    for (const auto& item : s) { // Iterate through unordered_set elements
        std::cout << item << " "; // Print each Point
    }
    std::cout << std::endl; // New line after printing
}

int main() {
    // 1. Basic Unordered Set Operations with int
    std::unordered_set<int> s1; // Create empty unordered_set of integers
    s1.insert(10); // Insert 10 into the set
    s1.insert(20); // Insert 20 into the set
    s1.emplace(30); // Construct and insert 30 in-place
    s1.insert(20); // Attempt to insert duplicate 20 (ignored)
    printUnorderedSet(s1, "s1 (int)"); // Print unordered_set s1
    // Print size, empty status, and check for element
    std::cout << "s1 size: " << s1.size() << ", empty: " << (s1.empty() ? "true" : "false") 
              << ", contains 20: " << (s1.count(20) ? "true" : "false") << std::endl;
    s1.erase(20); // Erase element 20
    printUnorderedSet(s1, "s1 after erase(20)"); // Print set after erase
    s1.clear(); // Clear all elements
    printUnorderedSet(s1, "s1 after clear"); // Print empty set

    // 2. Unordered Set with string
    std::unordered_set<std::string> s2; // Create unordered_set of strings
    s2.insert("Alice"); // Insert "Alice"
    s2.emplace("Bob"); // Construct and insert "Bob" in-place
    s2.insert("Charlie"); // Insert "Charlie"
    printUnorderedSet(s2, "s2 (string)"); // Print unordered_set s2
    // Find element
    auto it = s2.find("Bob"); // Find iterator to "Bob"
    if (it != s2.end()) { // Check if found
        std::cout << "Found: " << *it << std::endl; // Print found element
    }
    // Print count of "Alice"
    std::cout << "s2 count('Alice'): " << s2.count("Alice") << std::endl;
    // Print bucket-related information
    std::cout << "s2 bucket_count: " << s2.bucket_count() 
              << ", load_factor: " << s2.load_factor() << std::endl;

    // 3. Unordered Set with custom Point type
    std::unordered_set<Point> s3; // Create unordered_set with Point elements
    s3.emplace(1, 2); // Construct and insert Point(1,2) in-place
    s3.emplace(3, 4); // Construct and insert Point(3,4) in-place
    s3.insert(Point(1, 2)); // Attempt to insert duplicate Point(1,2) (ignored)
    printUnorderedSet(s3, "s3 (Point)"); // Print unordered_set s3
    // Access bucket for a Point
    Point p(1, 2);
    std::cout << "Bucket for Point(1,2): " << s3.bucket(p) << std::endl;

    // 4. DSA Example: Unique Elements
    std::vector<int> numbers = {5, 2, 5, 1, 3, 2, 4}; // Input vector
    std::unordered_set<int> s4; // Create unordered_set for unique elements
    for (const auto& num : numbers) { // Insert elements into set
        s4.insert(num); // Duplicates are automatically ignored
    }
    printUnorderedSet(s4, "s4 (unique elements)"); // Print unique elements

    // 5. DSA Example: Optimize with Reserve
    std::unordered_set<std::string> s5; // Create unordered_set for strings
    s5.reserve(10); // Reserve space for 10 elements to avoid rehashing
    s5.insert("apple"); // Insert "apple"
    s5.emplace("banana"); // Construct and insert "banana" in-place
    s5.insert("cherry"); // Insert "cherry"
    printUnorderedSet(s5, "s5 (string)"); // Print unordered_set s5
    // Set max load factor and rehash
    s5.max_load_factor(0.5); // Set max load factor to 0.5
    s5.rehash(20); // Set minimum 20 buckets
    std::cout << "s5 after rehash: bucket_count: " << s5.bucket_count() 
              << ", load_factor: " << s5.load_factor() << std::endl;

    return 0; // End program
}