#include <iostream>
#include <unordered_set>
#include <string>

// Custom hash and equality for a struct
struct Person {
    std::string name;
    int age;
};

struct PersonHash {
    std::size_t operator()(const Person& p) const {
        return std::hash<std::string>()(p.name) ^ std::hash<int>()(p.age);
    }
};

struct PersonEqual {
    bool operator()(const Person& a, const Person& b) const {
        return a.name == b.name && a.age == b.age;
    }
};

int main() {
    // 1. Default constructor and insert
    std::unordered_set<int> us1;
    us1.insert(10);
    us1.insert(30);
    us1.insert(20);
    us1.insert(10); // Duplicate, ignored
    std::cout << "us1: ";
    for (const auto& x : us1) std::cout << x << " "; // Output: (unordered, e.g., 20 10 30)
    std::cout << "\n";

    // 2. Initializer list constructor
    std::unordered_set<int> us2{40, 50, 60};
    std::cout << "us2: ";
    for (const auto& x : us2) std::cout << x << " "; // Output: (unordered, e.g., 50 40 60)
    std::cout << "\n";

    // 3. Custom hash and equality
    std::unordered_set<Person, PersonHash, PersonEqual> us3;
    us3.emplace(Person{"Alice", 25});
    us3.emplace(Person{"Bob", 30});
    us3.emplace(Person{"Alice", 25}); // Duplicate, ignored
    std::cout << "us3: ";
    for (const auto& p : us3) std::cout << p.name << "," << p.age << " "; // Output: (unordered, e.g., Bob,30 Alice,25)
    std::cout << "\n";

    // 4. Capacity operations
    std::cout << "us1 size: " << us1.size() << "\n"; // Output: 3
    std::cout << "us1 empty: " << (us1.empty() ? "Yes" : "No") << "\n"; // Output: No

    // 5. Lookup operations
    auto it = us1.find(20);
    if (it != us1.end()) {
        std::cout << "Found 20 in us1\n"; // Output: Found 20 in us1
    }
    std::cout << "Count of 20: " << us1.count(20) << "\n"; // Output: 1
    std::cout << "Count of 100: " << us1.count(100) << "\n"; // Output: 0
    #ifdef __cpp_lib_unordered_map_contains // C++20
    std::cout << "Contains 20: " << (us1.contains(20) ? "Yes" : "No") << "\n"; // Output: Yes
    #endif

    // 6. Erase
    us1.erase(20);
    std::cout << "us1 after erasing 20: ";
    for (const auto& x : us1) std::cout << x << " "; // Output: (unordered, e.g., 10 30)
    std::cout << "\n";

    // 7. Merge (C++17)
    std::unordered_set<int> us4{70, 80};
    us1.merge(us4);
    std::cout << "us1 after merging us4: ";
    for (const auto& x : us1) std::cout << x << " "; // Output: (unordered, e.g., 10 30 70 80)
    std::cout << "\n";
    std::cout << "us4 after merge: ";
    for (const auto& x : us4) std::cout << x << " "; // Output: (empty)
    std::cout << "\n";

    // 8. Hash policy
    std::cout << "us1 bucket count: " << us1.bucket_count() << "\n";
    std::cout << "us1 load factor: " << us1.load_factor() << "\n";
    us1.max_load_factor(0.5);
    us1.reserve(100); // Reserve space for 100 elements
    std::cout << "us1 bucket count after reserve: " << us1.bucket_count() << "\n";

    // 9. Bucket operations
    for (size_t i = 0; i < us1.bucket_count(); ++i) {
        if (us1.bucket_size(i) > 0) {
            std::cout << "Bucket " << i << " size: " << us1.bucket_size(i) << "\n";
        }
    }

    // 10. Emplace
    us1.emplace(90);
    std::cout << "us1 after emplace 90: ";
    for (const auto& x : us1) std::cout << x << " "; // Output: (unordered, e.g., 10 30 70 80 90)
    std::cout << "\n";

    // 11. Clear
    us1.clear();
    std::cout << "us1 after clear: " << (us1.empty() ? "Empty" : "Not empty") << "\n"; // Output: Empty

    return 0;
}