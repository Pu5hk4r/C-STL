#include <iostream>
#include <set>
#include <string>
#include <vector>

// Utility function to print a set
template<typename T>
void printSet(const std::set<T>& s, const std::string& label = "Set") {
    std::cout << label << ": "; // Print the label for the set
    for (const auto& item : s) { // Iterate through set elements
        std::cout << item << " "; // Print each element
    }
    std::cout << std::endl; // New line after printing
}

// Custom struct for Point to demonstrate set with user-defined type
struct Point {
    int x, y;
    Point(int x_, int y_) : x(x_), y(y_) {} // Constructor for Point
    // Overload < operator for set ordering
    bool operator<(const Point& other) const {
        return x * x + y * y < other.x * other.x + other.y * other.y; // Compare by distance from origin
    }
    // Overload << operator for easy printing
    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        os << "(" << p.x << "," << p.y << ")"; // Print Point as (x,y)
        return os;
    }
};

// Overload printSet for Point type
template<>
void printSet(const std::set<Point>& s, const std::string& label) {
    std::cout << label << ": "; // Print the label for the set
    for (const auto& item : s) { // Iterate through set elements
        std::cout << item << " "; // Print each Point
    }
    std::cout << std::endl; // New line after printing
}

int main() {
    // 1. Basic Set Operations with int (default std::less comparator)
    std::set<int> s1; // Create empty set of integers
    s1.insert(10); // Insert 10 into the set
    s1.insert(20); // Insert 20 into the set
    s1.emplace(30); // Construct and insert 30 in-place
    s1.insert(20); // Attempt to insert duplicate 20 (ignored)
    printSet(s1, "s1 (int)"); // Print set s1
    // Print size, empty status, and check for element
    std::cout << "s1 size: " << s1.size() << ", empty: " << (s1.empty() ? "true" : "false") 
              << ", contains 20: " << (s1.count(20) ? "true" : "false") << std::endl;
    s1.erase(20); // Erase element 20
    printSet(s1, "s1 after erase(20)"); // Print set after erase
    s1.clear(); // Clear all elements
    printSet(s1, "s1 after clear"); // Print empty set

    // 2. Set with string (custom comparator: std::greater)
    std::set<std::string, std::greater<std::string>> s2; // Create set with descending order
    s2.insert("Alice"); // Insert "Alice"
    s2.emplace("Bob"); // Construct and insert "Bob" in-place
    s2.insert("Charlie"); // Insert "Charlie"
    printSet(s2, "s2 (string, greater)"); // Print set s2
    // Find element
    auto it = s2.find("Bob"); // Find iterator to "Bob"
    if (it != s2.end()) { // Check if found
        std::cout << "Found: " << *it << std::endl; // Print found element
    }
    // Print count of "Alice"
    std::cout << "s2 count('Alice'): " << s2.count("Alice") << std::endl;
    // Access lower_bound
    auto lb = s2.lower_bound("Bob"); // Find first element not less than "Bob"
    if (lb != s2.end()) { // Check if found
        std::cout << "Lower bound for 'Bob': " << *lb << std::endl;
    }

    // 3. Set with custom Point type
    std::set<Point> s3; // Create set with Point elements
    s3.emplace(1, 2); // Construct and insert Point(1,2) in-place
    s3.emplace(3, 4); // Construct and insert Point(3,4) in-place
    s3.insert(Point(1, 2)); // Attempt to insert duplicate Point(1,2) (ignored)
    printSet(s3, "s3 (Point)"); // Print set s3
    // Access upper_bound
    auto ub = s3.upper_bound(Point(2, 2)); // Find first element greater than Point(2,2)
    if (ub != s3.end()) { // Check if found
        std::cout << "Upper bound for Point(2,2): " << *ub << std::endl;
    }

    // 4. DSA Example: Unique Elements
    std::vector<int> numbers = {5, 2, 5, 1, 3, 2, 4}; // Input vector
    std::set<int> s4; // Create set for unique elements
    for (const auto& num : numbers) { // Insert elements into set
        s4.insert(num); // Duplicates are automatically ignored
    }
    printSet(s4, "s4 (unique elements)"); // Print unique elements

    // 5. DSA Example: Range Queries
    std::set<std::string> s5; // Create set for range queries
    s5.insert("apple"); // Insert "apple"
    s5.insert("banana"); // Insert "banana"
    s5.insert("cherry"); // Insert "cherry"
    printSet(s5, "s5 (string)"); // Print set s5
    // Range query: elements in ["b", "d")
    auto range_start = s5.lower_bound("b"); // Find first element >= "b"
    auto range_end = s5.upper_bound("d"); // Find first element > "d"
    std::cout << "Elements in range ['b', 'd'): "; // Print range query results
    for (auto it = range_start; it != range_end; ++it) { // Iterate over range
        std::cout << *it << " "; // Print each element
    }
    std::cout << std::endl; // New line

    return 0; // End program
}