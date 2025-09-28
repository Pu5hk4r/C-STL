#include <iostream>
#include <queue>
#include <vector>
#include <string>

// Utility function to print a priority queue (non-destructive, for demo purposes)
template<typename T, typename Container, typename Compare>
void printPriorityQueue(std::priority_queue<T, Container, Compare> pq, const std::string& label = "Priority Queue") {
    std::cout << label << ": "; // Print the label for the priority queue
    while (!pq.empty()) { // Loop until priority queue is empty
        std::cout << pq.top() << " "; // Print top element
        pq.pop(); // Remove top element
    }
    std::cout << std::endl; // New line after printing
}

// Custom struct for Point to demonstrate priority queue with user-defined type
struct Point {
    int x, y;
    Point(int x_, int y_) : x(x_), y(y_) {} // Constructor for Point
    // Overload < operator for max-heap comparison
    bool operator<(const Point& other) const {
        return x * x + y * y < other.x * other.x + other.y * other.y; // Compare by distance from origin
    }
    // Overload << operator for easy printing of Point
    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        os << "(" << p.x << "," << p.y << ")"; // Print Point as (x,y)
        return os;
    }
};

// Overload printPriorityQueue for Point type
template<typename Container, typename Compare>
void printPriorityQueue(std::priority_queue<Point, Container, Compare> pq, const std::string& label = "Priority Queue") {
    std::cout << label << ": "; // Print the label for the priority queue
    while (!pq.empty()) { // Loop until priority queue is empty
        std::cout << pq.top() << " "; // Print top Point element
        pq.pop(); // Remove top element
    }
    std::cout << std::endl; // New line after printing
};

int main() {
    // 1. Basic Priority Queue Operations with int (default max-heap, vector container)
    std::priority_queue<int> pq1; // Create empty max-heap priority queue of integers
    pq1.push(10); // Add 10 to the priority queue
    pq1.push(20); // Add 20 to the priority queue
    pq1.emplace(30); // Construct and add 30 in-place
    printPriorityQueue(pq1, "pq1 (int, vector, max-heap)"); // Print priority queue pq1
    // Print top, size, and empty status
    std::cout << "pq1 top: " << pq1.top() << ", size: " << pq1.size() 
              << ", empty: " << (pq1.empty() ? "true" : "false") << std::endl;
    pq1.pop(); // Remove top element
    printPriorityQueue(pq1, "pq1 after pop"); // Print priority queue after pop

    // 2. Priority Queue with string (min-heap, deque container)
    std::priority_queue<std::string, std::deque<std::string>, std::greater<std::string>> pq2; // Create min-heap priority queue
    pq2.push("Alice"); // Add "Alice" to the priority queue
    pq2.emplace("Bob"); // Construct and add "Bob" in-place
    printPriorityQueue(pq2, "pq2 (string, deque, min-heap)"); // Print priority queue pq2
    std::cout << "pq2 top: " << pq2.top() << std::endl; // Print top element

    // 3. Priority Queue with custom Point type (max-heap, vector container)
    std::priority_queue<Point, std::vector<Point>> pq3; // Create max-heap priority queue for Points
    pq3.emplace(1, 2); // Construct and add Point(1,2) in-place
    pq3.emplace(3, 4); // Construct and add Point(3,4) in-place
    printPriorityQueue(pq3, "pq3 (Point, vector, max-heap)"); // Print priority queue pq3

    // 4. DSA Example: Process a Sequence (Top K Elements)
    std::vector<int> input = {5, 2, 9, 1, 5, 6}; // Input vector for processing
    std::priority_queue<int, std::vector<int>, std::greater<int>> pq4; // Create min-heap priority queue
    int k = 3; // Parameter for top K elements
    for (const auto& x : input) { // Process each input element
        pq4.push(x); // Add element to priority queue
        if (pq4.size() > k) { // Maintain size <= k
            pq4.pop(); // Remove smallest element
        }
    }
    printPriorityQueue(pq4, "pq4 (Top 3 elements, min-heap)"); // Print top K elements

    // 5. DSA Example: Custom Comparator (Max Distance Points)
    std::vector<Point> points = {{1, 1}, {2, 2}, {0, 3}, {4, 0}}; // Input vector of Points
    std::priority_queue<Point, std::vector<Point>> pq5; // Create max-heap priority queue
    for (const auto& p : points) { // Push each Point to priority queue
        pq5.push(p);
    }
    printPriorityQueue(pq5, "pq5 (Points by max distance, max-heap)"); // Print Points sorted by distance

    return 0; // End program
}