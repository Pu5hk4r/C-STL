#include <iostream>
#include <set>
#include <algorithm> // For set operations
#include <string>

// Custom comparator for descending order
struct CustomCompare {
    bool operator()(const std::string& a, const std::string& b) const {
        return a > b; // Sort in descending order
    }
};

int main() {
    // 1. Default constructor and insert
    std::set<int> s1;
    s1.insert(10);
    s1.insert(30);
    s1.insert(20);
    s1.insert(10); // Duplicate, ignored
    std::cout << "s1 (ascending): ";
    for (const auto& x : s1) std::cout << x << " "; // Output: 10 20 30
    std::cout << "\n";

    // 2. Initializer list constructor
    std::set<int> s2{40, 50, 60};
    std::cout << "s2: ";
    for (const auto& x : s2) std::cout << x << " "; // Output: 40 50 60
    std::cout << "\n";

    // 3. Custom comparator (descending order)
    std::set<std::string, CustomCompare> s3{"apple", "banana", "cherry"};
    std::cout << "s3 (descending): ";
    for (const auto& x : s3) std::cout << x << " "; // Output: cherry banana apple
    std::cout << "\n";

    // 4. Capacity operations
    std::cout << "s1 size: " << s1.size() << "\n"; // Output: 3
    std::cout << "s1 empty: " << (s1.empty() ? "Yes" : "No") << "\n"; // Output: No

    // 5. Lookup operations
    auto it = s1.find(20);
    if (it != s1.end()) {
        std::cout << "Found 20 in s1\n"; // Output: Found 20 in s1
    }
    std::cout << "Count of 20: " << s1.count(20) << "\n"; // Output: 1
    std::cout << "Count of 100: " << s1.count(100) << "\n"; // Output: 0

    // 6. Lower/upper bound
    auto lb = s1.lower_bound(15);
    if (lb != s1.end()) {
        std::cout << "Lower bound of 15: " << *lb << "\n"; // Output: 20
    }
    auto ub = s1.upper_bound(20);
    if (ub != s1.end()) {
        std::cout << "Upper bound of 20: " << *ub << "\n"; // Output: 30
    }

    // 7. Erase
    s1.erase(20);
    std::cout << "s1 after erasing 20: ";
    for (const auto& x : s1) std::cout << x << " "; // Output: 10 30
    std::cout << "\n";

    // 8. Merge (C++17)
    std::set<int> s4{70, 80};
    s1.merge(s4);
    std::cout << "s1 after merging s4: ";
    for (const auto& x : s1) std::cout << x << " "; // Output: 10 30 70 80
    std::cout << "\n";
    std::cout << "s4 after merge: ";
    for (const auto& x : s4) std::cout << x << " "; // Output: (empty)
    std::cout << "\n";

    // 9. Set operations (using std::set_union)
    std::set<int> s5{10, 20}, s6{20, 30};
    std::set<int> result;
    std::set_union(s5.begin(), s5.end(), s6.begin(), s6.end(),
                   std::inserter(result, result.begin()));
    std::cout << "Union of s5 and s6: ";
    for (const auto& x : result) std::cout << x << " "; // Output: 10 20 30
    std::cout << "\n";

    // 10. Emplace
    s1.emplace(90);
    std::cout << "s1 after emplace 90: ";
    for (const auto& x : s1) std::cout << x << " "; // Output: 10 30 70 80 90
    std::cout << "\n";

    // 11. Clear
    s1.clear();
    std::cout << "s1 after clear: " << (s1.empty() ? "Empty" : "Not empty") << "\n"; // Output: Empty

    return 0;
}