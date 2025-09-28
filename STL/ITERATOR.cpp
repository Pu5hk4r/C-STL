#include <iostream>
#include <vector>
#include <deque>
#include <list>
#include <forward_list>
#include <array>
#include <set>
#include <multiset>
#include <map>
#include <multimap>
#include <unordered_set>
#include <unordered_multiset>
#include <unordered_map>
#include <unordered_multimap>
#include <stack>
#include <queue>
#include <string>
#include <algorithm>

// Custom struct for Point to demonstrate user-defined types
struct Point {
    int x, y;
    Point(int x_, int y_) : x(x_), y(y_) {} // Constructor for Point
    bool operator<(const Point& other) const { // For ordered containers
        return x * x + y * y < other.x * other.x + other.y * other.y;
    }
    bool operator==(const Point& other) const { // For unordered containers
        return x == other.x && y == other.y;
    }
    friend std::ostream& operator<<(std::ostream& os, const Point& p) { // For printing
        os << "(" << p.x << "," << p.y << ")";
        return os;
    }
};

// Hash function for Point in unordered containers
namespace std {
    template<>
    struct hash<Point> {
        size_t operator()(const Point& p) const {
            return std::hash<int>()(p.x) ^ (std::hash<int>()(p.y) << 1); // Combine x and y hashes
        }
    };
}

// Utility function to print any container using iterators
template<typename Container>
void printContainer(const Container& c, const std::string& label = "Container") {
    std::cout << label << ": "; // Print container label
    for (auto it = c.begin(); it != c.end(); ++it) { // Iterate using begin() and end()
        std::cout << *it << " "; // Dereference iterator to print element
    }
    std::cout << std::endl; // New line
}

// Overload for key-value containers (e.g., map, multimap)
template<typename Key, typename T>
void printContainer(const std::map<Key, T>& c, const std::string& label = "Map") {
    std::cout << label << ": "; // Print container label
    for (auto it = c.begin(); it != c.end(); ++it) { // Iterate using begin() and end()
        std::cout << "{" << it->first << ": " << it->second << "} "; // Access key and value
    }
    std::cout << std::endl; // New line
}

template<typename Key, typename T>
void printContainer(const std::multimap<Key, T>& c, const std::string& label = "Multimap") {
    std::cout << label << ": "; // Print container label
    for (auto it = c.begin(); it != c.end(); ++it) { // Iterate using begin() and end()
        std::cout << "{" << it->first << ": " << it->second << "} "; // Access key and value
    }
    std::cout << std::endl; // New line
}

template<typename Key, typename T>
void printContainer(const std::unordered_map<Key, T>& c, const std::string& label = "Unordered Map") {
    std::cout << label << ": "; // Print container label
    for (auto it = c.begin(); it != c.end(); ++it) { // Iterate using begin() and end()
        std::cout << "{" << it->first << ": " << it->second << "} "; // Access key and value
    }
    std::cout << std::endl; // New line
}

template<typename Key, typename T>
void printContainer(const std::unordered_multimap<Key, T>& c, const std::string& label = "Unordered Multimap") {
    std::cout << label << ": "; // Print container label
    for (auto it = c.begin(); it != c.end(); ++it) { // Iterate using begin() and end()
        std::cout << "{" << it->first << ": " << it->second << "} "; // Access key and value
    }
    std::cout << std::endl; // New line
}

int main() {
    // 1. Sequence Containers
    // std::vector (Random Access Iterators)
    std::vector<int> vec = {1, 2, 3, 4, 5}; // Initialize vector
    std::cout << "=== Vector ===" << std::endl;
    printContainer(vec, "vec"); // Print using iterators
    auto vec_it = vec.begin() + 2; // Random access: jump to 3rd element
    *vec_it = 10; // Modify element via iterator
    printContainer(vec, "vec after modifying 3rd element"); // Print modified vector
    std::sort(vec.begin(), vec.end()); // Sort using iterators
    printContainer(vec, "vec after sorting"); // Print sorted vector

    // std::deque (Random Access Iterators)
    std::deque<std::string> deq = {"apple", "banana", "cherry"}; // Initialize deque
    std::cout << "\n=== Deque ===" << std::endl;
    printContainer(deq, "deq"); // Print using iterators
    auto deq_it = deq.begin(); // Get iterator to front
    deq.insert(deq_it, "orange"); // Insert at front via iterator
    printContainer(deq, "deq after inserting 'orange'"); // Print modified deque

    // std::list (Bidirectional Iterators)
    std::list<int> lst = {10, 20, 30, 40}; // Initialize list
    std::cout << "\n=== List ===" << std::endl;
    printContainer(lst, "lst"); // Print using iterators
    auto lst_it = lst.begin(); ++lst_it; // Move to 2nd element
    lst.erase(lst_it); // Erase 2nd element via iterator
    printContainer(lst, "lst after erasing 2nd element"); // Print modified list

    // std::forward_list (Forward Iterators)
    std::forward_list<Point> flst = {{1, 2}, {3, 4}, {0, 0}}; // Initialize forward_list
    std::cout << "\n=== Forward List ===" << std::endl;
    printContainer(flst, "flst"); // Print using iterators
    auto flst_it = flst.begin(); // Get iterator to front
    flst.insert_after(flst_it, Point(5, 6)); // Insert after 1st element
    printContainer(flst, "flst after inserting Point(5,6)"); // Print modified forward_list

    // std::array (Random Access Iterators)
    std::array<int, 4> arr = {1, 2, 3, 4}; // Initialize array
    std::cout << "\n=== Array ===" << std::endl;
    printContainer(arr, "arr"); // Print using iterators
    auto arr_it = arr.begin() + 1; // Random access to 2nd element
    *arr_it = 20; // Modify 2nd element
    printContainer(arr, "arr after modifying 2nd element"); // Print modified array

    // 2. Associative Containers
    // std::set (Bidirectional Iterators)
    std::set<int> set = {5, 2, 8, 1}; // Initialize set
    std::cout << "\n=== Set ===" << std::endl;
    printContainer(set, "set"); // Print using iterators (sorted order)
    auto set_it = set.find(2); // Find iterator to element 2
    if (set_it != set.end()) { // Check if found
        std::cout << "Found in set: " << *set_it << std::endl; // Print found element
    }
    auto set_lb = set.lower_bound(3); // Find first element >= 3
    if (set_lb != set.end()) { // Check if found
        std::cout << "Lower bound for 3: " << *set_lb << std::endl; // Print lower bound
    }

    // std::multiset (Bidirectional Iterators)
    std::multiset<std::string> mset = {"apple", "apple", "banana"}; // Initialize multiset
    std::cout << "\n=== Multiset ===" << std::endl;
    printContainer(mset, "mset"); // Print using iterators (sorted, duplicates)
    auto mset_range = mset.equal_range("apple"); // Get range of "apple"
    std::cout << "Range for 'apple': "; // Print range
    for (auto it = mset_range.first; it != mset_range.second; ++it) {
        std::cout << *it << " "; // Print each occurrence
    }
    std::cout << std::endl;

    // std::map (Bidirectional Iterators)
    std::map<std::string, int> mp = {{"Alice", 100}, {"Bob", 200}}; // Initialize map
    std::cout << "\n=== Map ===" << std::endl;
    printContainer(mp, "mp"); // Print using iterators (sorted by key)
    auto mp_it = mp.find("Alice"); // Find iterator to key "Alice"
    if (mp_it != mp.end()) { // Check if found
        mp_it->second = 150; // Modify value via iterator
    }
    printContainer(mp, "mp after modifying 'Alice'"); // Print modified map

    // std::multimap (Bidirectional Iterators)
    std::multimap<int, std::string> mmap = {{1, "one"}, {1, "one_again"}, {2, "two"}}; // Initialize multimap
    std::cout << "\n=== Multimap ===" << std::endl;
    printContainer(mmap, "mmap"); // Print using iterators (sorted, duplicates)
    auto mmap_range = mmap.equal_range(1); // Get range of key 1
    std::cout << "Range for key 1: "; // Print range
    for (auto it = mmap_range.first; it != mmap_range.second; ++it) {
        std::cout << "{" << it->first << ": " << it->second << "} "; // Print each key-value pair
    }
    std::cout << std::endl;

    // 3. Unordered Associative Containers
    // std::unordered_set (Forward Iterators)
    std::unordered_set<int> uset = {5, 2, 8, 2}; // Initialize unordered_set
    std::cout << "\n=== Unordered Set ===" << std::endl;
    printContainer(uset, "uset"); // Print using iterators (arbitrary order)
    auto uset_it = uset.find(5); // Find iterator to element 5
    if (uset_it != uset.end()) { // Check if found
        std::cout << "Found in unordered_set: " << *uset_it << std::endl; // Print found element
    }

    // std::unordered_multiset (Forward Iterators)
    std::unordered_multiset<Point> umset = {{1, 2}, {1, 2}, {3, 4}}; // Initialize unordered_multiset
    std::cout << "\n=== Unordered Multiset ===" << std::endl;
    printContainer(umset, "umset"); // Print using iterators (arbitrary order, duplicates)
    std::cout << "Count of Point(1,2): " << umset.count(Point(1, 2)) << std::endl; // Print count of duplicates

    // std::unordered_map (Forward Iterators)
    std::unordered_map<std::string, int> ump = {{"Alice", 100}, {"Bob", 200}}; // Initialize unordered_map
    std::cout << "\n=== Unordered Map ===" << std::endl;
    printContainer(ump, "ump"); // Print using iterators (arbitrary order)
    auto ump_it = ump.find("Bob"); // Find iterator to key "Bob"
    if (ump_it != ump.end()) { // Check if found
        ump_it->second = 250; // Modify value via iterator
    }
    printContainer(ump, "ump after modifying 'Bob'"); // Print modified unordered_map

    // std::unordered_multimap (Forward Iterators)
    std::unordered_multimap<int, std::string> ummap = {{1, "one"}, {1, "one_again"}, {2, "two"}}; // Initialize unordered_multimap
    std::cout << "\n=== Unordered Multimap ===" << std::endl;
    printContainer(ummap, "ummap"); // Print using iterators (arbitrary order, duplicates)
    auto ummap_range = ummap.equal_range(1); // Get range of key 1
    std::cout << "Range for key 1: "; // Print range
    for (auto it = ummap_range.first; it != ummap_range.second; ++it) {
        std::cout << "{" << it->first << ": " << it->second << "} "; // Print each key-value pair
    }
    std::cout << std::endl;

    // 4. Container Adapters (No Direct Iterator Support)
    // std::stack
    std::stack<int> stk; // Initialize stack
    stk.push(1); stk.push(2); stk.push(3); // Push elements
    std::cout << "\n=== Stack ===\nstk (no iterators, printing via pop): "; // No iterators, manual pop
    while (!stk.empty()) { // Access top and pop
        std::cout << stk.top() << " ";
        stk.pop();
    }
    std::cout << std::endl;

    // std::queue
    std::queue<std::string> que; // Initialize queue
    que.push("apple"); que.push("banana"); // Push elements
    std::cout << "\n=== Queue ===\nque (no iterators, printing via pop): "; // No iterators, manual pop
    while (!que.empty()) { // Access front and pop
        std::cout << que.front() << " ";
        que.pop();
    }
    std::cout << std::endl;

    // std::priority_queue
    std::priority_queue<int> pq; // Initialize priority_queue
    pq.push(5); pq.push(2); pq.push(8); // Push elements
    std::cout << "\n=== Priority Queue ===\npq (no iterators, printing via pop): "; // No iterators, manual pop
    while (!pq.empty()) { // Access top and pop
        std::cout << pq.top() << " ";
        pq.pop();
    }
    std::cout << std::endl;

    // 5. DSA Example: Using Iterators with Algorithms
    std::cout << "\n=== DSA Example: Algorithms with Iterators ===" << std::endl;
    std::vector<int> vec2 = {1, 2, 3, 4, 5}; // Initialize vector for algorithm
    auto find_it = std::find(vec2.begin(), vec2.end(), 3); // Use std::find with iterators
    if (find_it != vec2.end()) { // Check if found
        std::cout << "Found 3 at position: " << std::distance(vec2.begin(), find_it) << std::endl;
    }
    std::transform(vec2.begin(), vec2.end(), vec2.begin(), 
                   [](int x) { return x * 2; }); // Double each element using std::transform
    printContainer(vec2, "vec2 after doubling elements"); // Print modified vector

    return 0; // End program
}