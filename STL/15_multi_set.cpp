#include <iostream>
#include <set>
#include <string>
#include <vector>

// Utility function to print a multiset
template<typename T>
void printMultiset(const std::multiset<T>& s, const std::string& label = "Multiset") {
    std::cout << label << ": "; // Print the label for the multiset
    for (const auto& item : s) { // Iterate through multiset elements
        std::cout << item << " "; // Print each element
    }
    std::cout << std::endl; // New line after printing
}

// Custom struct for Point to demonstrate multiset with user-defined type
struct Point {
    int x, y;
    Point(int x_, int y_) : x(x_), y(y_) {} // Constructor for Point
    // Overload < operator for multiset ordering
    bool operator<(const Point& other) const {
        return x * x + y * y < other.x * other.x + other.y * other.y; // Compare by distance from origin
    }
    // Overload << operator for easy printing
    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        os << "(" << p.x << "," << p.y << ")"; // Print Point as (x,y)
        return os;
    }
};

// Overload printMultiset for Point type
template<>
void printMultiset(const std::multiset<Point>& s, const std::string& label) {
    std::cout << label << ": "; // Print the label for the multiset
    for (const auto& item : s) { // Iterate through multiset elements
        std::cout << item << " "; // Print each Point
    }
    std::cout << std::endl; // New line after printing
}

int main() {
    // 1. Basic Multiset Operations with int (default std::less comparator)
    std::multiset<int> s1; // Create empty multiset of integers
    s1.insert(10); // Insert 10 into the multiset
    s1.insert(20); // Insert 20 into the multiset
    s1.emplace(20); // Construct and insert another 20 in-place
    s1.insert(30); // Insert 30 into the multiset
    printMultiset(s1, "s1 (int)"); // Print multiset s1
    // Print size, empty status, and count of element 20
    std::cout << "s1 size: " << s1.size() << ", empty: " << (s1.empty() ? "true" : "false") 
              << ", count 20: " << s1.count(20) << std::endl;
    s1.erase(20); // Erase all occurrences of 20
    printMultiset(s1, "s1 after erase(20)"); // Print multiset after erase
    s1.clear(); // Clear all elements
    printMultiset(s1, "s1 after clear"); // Print empty multiset

    // 2. Multiset with string (custom comparator: std::greater)
    std::multiset<std::string, std::greater<std::string>> s2; // Create multiset with descending order
    s2.insert("Alice"); // Insert "Alice"
    s2.emplace("Alice"); // Construct and insert another "Alice" in-place
    s2.insert("Bob"); // Insert "Bob"
    s2.insert("Charlie"); // Insert "Charlie"
    printMultiset(s2, "s2 (string, greater)"); // Print multiset s2
    // Find element
    auto it = s2.find("Alice"); // Find iterator to first "Alice"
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

    // 3. Multiset with custom Point type
    std::multiset<Point> s3; // Create multiset with Point elements
    s3.emplace(1, 2); // Construct and insert Point(1,2) in-place
    s3.emplace(1, 2); // Construct and insert another Point(1,2)
    s3.emplace(3, 4); // Construct and insert Point(3,4)
    printMultiset(s3, "s3 (Point)"); // Print multiset s3
    // Access upper_bound
    auto ub = s3.upper_bound(Point(2, 2)); // Find first element greater than Point(2,2)
    if (ub != s3.end()) { // Check if found
        std::cout << "Upper bound for Point(2,2): " << *ub << std::endl;
    }

    // 4. DSA Example: Frequency Counter
    std::vector<int> numbers = {5, 2, 5, 1, 3, 2, 4}; // Input vector
    std::multiset<int> s4; // Create multiset for frequency counting
    for (const auto& num : numbers) { // Insert elements into multiset
        s4.insert(num); // Duplicates are allowed
    }
    printMultiset(s4, "s4 (frequencies)"); // Print multiset with frequencies
    // Print count of 2
    std::cout << "s4 count(2): " << s4.count(2) << std::endl;

    // 5. DSA Example: Range Queries
    std::multiset<std::string> s5; // Create multiset for range queries
    s5.insert("apple"); // Insert "apple"
    s5.insert("apple"); // Insert another "apple"
    s5.insert("banana"); // Insert "banana"
    s5.insert("cherry"); // Insert "cherry"
    printMultiset(s5, "s5 (string)"); // Print multiset s5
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