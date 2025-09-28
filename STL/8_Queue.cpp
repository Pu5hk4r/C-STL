#include <iostream>
#include <queue>
#include <vector>
#include <list>
#include <deque>
#include <string>

// Utility function to print a queue (non-destructive, for demo purposes)
template<typename T, typename Container>
void printQueue(std::queue<T, Container> q, const std::string& label = "Queue") {
    std::cout << label << ": "; // Print the label for the queue
    while (!q.empty()) { // Loop until queue is empty
        std::cout << q.front() << " "; // Print front element
        q.pop(); // Remove front element
    }
    std::cout << std::endl; // New line after printing
}

// Custom struct for Point to demonstrate queue with user-defined type
struct Point {
    int x, y;
    Point(int x_, int y_) : x(x_), y(y_) {} // Constructor for Point
    // Overload << operator for easy printing of Point
    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        os << "(" << p.x << "," << p.y << ")"; // Print Point as (x,y)
        return os;
    }
};

// Overload printQueue for Point type
template<typename Container>
void printQueue(std::queue<Point, Container> q, const std::string& label = "Queue") {
    std::cout << label << ": "; // Print the label for the queue
    while (!q.empty()) { // Loop until queue is empty
        std::cout << q.front() << " "; // Print front Point element
        q.pop(); // Remove front element
    }
    std::cout << std::endl; // New line after printing
}

int main() {
    // 1. Basic Queue Operations with int (default deque container)
    std::queue<int> q1; // Create empty queue of integers
    q1.push(10); // Add 10 to the back of the queue
    q1.push(20); // Add 20 to the back of the queue
    q1.emplace(30); // Construct and add 30 in-place
    printQueue(q1, "q1 (int, deque)"); // Print queue q1
    // Print front, back, size, and empty status
    std::cout << "q1 front: " << q1.front() << ", back: " << q1.back() 
              << ", size: " << q1.size() << ", empty: " << (q1.empty() ? "true" : "false") << std::endl;
    q1.pop(); // Remove front element
    printQueue(q1, "q1 after pop"); // Print queue after pop

    // 2. Queue with string (vector container)
    std::queue<std::string, std::vector<std::string>> q2; // Create queue with vector as underlying container
    q2.push("Alice"); // Add "Alice" to the back
    q2.emplace("Bob"); // Construct and add "Bob" in-place
    printQueue(q2, "q2 (string, vector)"); // Print queue q2
    std::cout << "q2 front: " << q2.front() << std::endl; // Print front element

    // 3. Queue with custom Point type (list container)
    std::queue<Point, std::list<Point>> q3; // Create queue with list as underlying container
    q3.emplace(1, 2); // Construct and add Point(1,2) in-place
    q3.emplace(3, 4); // Construct and add Point(3,4) in-place
    printQueue(q3, "q3 (Point, list)"); // Print queue q3

    // 4. Comparison Operations
    std::queue<int, std::deque<int>> q4; // Create queue q4
    q4.push(1); // Add 1 to q4
    q4.push(2); // Add 2 to q4
    std::queue<int, std::deque<int>> q5; // Create queue q5
    q5.push(1); // Add 1 to q5
    q5.push(2); // Add 2 to q5
    // Compare q4 and q5 for equality
    std::cout << "q4 == q5: " << (q4 == q5 ? "true" : "false") << std::endl;
    q5.push(3); // Add 3 to q5
    // Compare q4 and q5 for less-than
    std::cout << "q4 < q5: " << (q4 < q5 ? "true" : "false") << std::endl;

    // 5. DSA Example: Process a Sequence
    std::vector<int> input = {1, 2, 3, 4, 5}; // Input vector for processing
    std::queue<int, std::deque<int>> q6; // Create queue q6
    for (const auto& x : input) { // Push each input element to q6
        q6.push(x);
    }
    printQueue(q6, "q6 (input sequence)"); // Print queue q6
    std::vector<int> result; // Vector to store processed elements
    while (!q6.empty()) { // Process queue elements
        result.push_back(q6.front()); // Add front element to result
        q6.pop(); // Remove front element
    }
    std::cout << "Processed sequence: "; // Print processed sequence
    for (const auto& x : result) std::cout << x << " "; // Print each element
    std::cout << std::endl; // New line

    return 0; // End program
}