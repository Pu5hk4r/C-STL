#include <iostream>
#include <deque>
#include <string>
#include <iterator>

void printDeque(const std::deque<int>& dq, const std::string& label = "Deque") {
    std::cout << label << ": ";
    for (const auto& item : dq) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
}

int main() {
    // 1. Constructor Operations
    std::deque<int> dq1; // Default constructor
    std::deque<int> dq2(3, 100); // Fill constructor (3 elements with value 100)
    std::deque<int> dq3(dq2); // Copy constructor
    std::deque<int> dq4 = {1, 2, 3, 4, 5}; // Initializer list constructor
    std::deque<int> dq5(dq4.begin(), dq4.end()); // Range constructor

    std::cout << "=== Constructor Demo ===" << std::endl;
    printDeque(dq1, "Default constructor");
    printDeque(dq2, "Fill constructor (3, 100)");
    printDeque(dq3, "Copy constructor");
    printDeque(dq4, "Initializer list");
    printDeque(dq5, "Range constructor");

    // 2. Element Access
    std::cout << "\n=== Element Access ===" << std::endl;
    std::cout << "Front element: " << dq4.front() << std::endl;
    std::cout << "Back element: " << dq4.back() << std::endl;
    std::cout << "Element at index 2: " << dq4.at(2) << std::endl; // at() with bounds checking
    std::cout << "Element at index 3 (operator[]): " << dq4[3] << std::endl; // operator[] (no bounds checking)

    // 3. Modifiers
    std::cout << "\n=== Modifiers ===" << std::endl;

    // push_front
    dq1.push_front(10);
    printDeque(dq1, "After push_front(10)");

    // push_back
    dq1.push_back(20);
    printDeque(dq1, "After push_back(20)");

    // pop_front
    dq1.pop_front();
    printDeque(dq1, "After pop_front()");

    // pop_back
    dq1.push_back(30);
    dq1.pop_back();
    printDeque(dq1, "After pop_back()");

    // insert (single element)
    auto it = dq4.begin();
    std::advance(it, 1); // Move to position 1
    dq4.insert(it, 99); // Insert single element 99
    printDeque(dq4, "After insert(single element 99 at position 1 using std::advance)");

    // insert (fill)
    it = std::next(dq4.begin(), 2); // Move to position 2
    dq4.insert(it, 3, 88); // Insert 3 copies of 88
    printDeque(dq4, "After insert(3 copies of 88 at position 2 using std::next)");

    // insert (range)
    std::deque<int> temp = {200, 300, 400};
    it = dq4.begin();
    std::advance(it, 3); // Move to position 3
    dq4.insert(it, temp.begin(), temp.end()); // Insert range [200, 300, 400]
    printDeque(dq4, "After insert(range [200, 300, 400] at position 3 using std::advance)");

    // erase (single element)
    it = dq4.begin();
    dq4.erase(it);
    printDeque(dq4, "After erase(first element)");

    // erase (range)
    it = dq4.begin();
    dq4.erase(it, std::next(it, 2)); // Erase first two elements
    printDeque(dq4, "After erase(first two elements)");

    // clear
    std::deque<int> dq6 = {1, 2, 3};
    dq6.clear();
    printDeque(dq6, "After clear()");

    // swap
    std::deque<int> dq7 = {10, 20, 30};
    std::deque<int> dq8 = {40, 50, 60};
    dq7.swap(dq8);
    printDeque(dq7, "dq7 after swap");
    printDeque(dq8, "dq8 after swap");

    // resize
    dq4.resize(3);
    printDeque(dq4, "After resize(3)");
    dq4.resize(5, 100);
    printDeque(dq4, "After resize(5, 100)");

    // emplace
    dq4.emplace(std::next(dq4.begin(), 1), 50);
    printDeque(dq4, "After emplace(50 at position 1)");

    // emplace_front
    dq4.emplace_front(25);
    printDeque(dq4, "After emplace_front(25)");

    // emplace_back
    dq4.emplace_back(75);
    printDeque(dq4, "After emplace_back(75)");

    // assign (fill)
    std::deque<int> dq9;
    dq9.assign(3, 200);
    printDeque(dq9, "After assign(3, 200)");

    // assign (range)
    dq9.assign(dq4.begin(), dq4.end());
    printDeque(dq9, "After assign(range)");

    // assign (initializer list)
    dq9.assign({7, 8, 9});
    printDeque(dq9, "After assign({7, 8, 9})");

    // 4. Capacity
    std::cout << "\n=== Capacity ===" << std::endl;
    std::cout << "dq4 empty? " << (dq4.empty() ? "Yes" : "No") << std::endl;
    std::cout << "dq4 size: " << dq4.size() << std::endl;
    std::cout << "dq4 max_size: " << dq4.max_size() << std::endl;

    // 5. Iterators
    std::cout << "\n=== Iterators ===" << std::endl;
    std::cout << "Forward traversal: ";
    for (auto it = dq4.begin(); it != dq4.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    std::cout << "Reverse traversal: ";
    for (auto rit = dq4.rbegin(); rit != dq4.rend(); ++rit) {
        std::cout << *rit << " ";
    }
    std::cout << std::endl;

    // Demonstrate std::advance and std::next with numerical values
    std::cout << "\n=== Iterator Operations with std::advance and std::next ===" << std::endl;
    std::deque<int> dq10 = {10, 20, 30, 40, 50};
    auto it_adv = dq10.begin();
    std::advance(it_adv, 2); // Move to position 2
    dq10.insert(it_adv, 999); // Insert 999 at position 2
    printDeque(dq10, "After insert(999 at position 2 using std::advance)");

    auto it_next = std::next(dq10.begin(), 3); // Move to position 3
    dq10.insert(it_next, 888); // Insert 888 at position 3
    printDeque(dq10, "After insert(888 at position 3 using std::next)");

    return 0;
}

// / insert (fill) with dynamic position and count/value
//     it = dq4.begin();
//     int pos_fill = 2; // Or computed: int pos_fill = computePosition(dq4);
//     int count_fill = dq4.size() - 3; // Dynamic count based on size (e.g., 6 - 3 = 3 after previous insert)
//     int val_fill = computeInsertionValue(43); // Dynamic value (e.g., 43 * 2 + 1 = 87)
//     std::advance(it, pos_fill); // Dynamic position (using std::advance for consistency)
//     dq4.insert(it, count_fill, val_fill);
//     printDeque(dq4, "After insert(dynamic count copies at dynamic position using std::advance)");

//     // insert (range) with dynamic position
//     std::deque<int> temp = {200, 300, 400}; // Could be populated dynamically in DSA
//     it = dq4.begin();
//     int pos_range = 3; // Or computed: int pos_range = computePosition(dq4);
//     it = std::next(it, pos_range); // Dynamic position using std::next
//     dq4.insert(it, temp.begin(), temp.end());
//     printDeque(dq4, "After insert(range at dynamic position using std::next)");


//     / Demonstrate std::advance and std::next with dynamic positions/values
//     std::cout << "\n=== Iterator Operations with std::advance and std::next ===" << std::endl;
//     std::deque<int> dq10 = {10, 20, 30, 40, 50};
//     auto it_adv = dq10.begin();
//     int pos_adv = computePosition(dq10); // Dynamic position (e.g., 5 / 2 = 2)
//     std::advance(it_adv, pos_adv); // Move to dynamic position
//     int val_adv = computeInsertionValue(499); // Dynamic value (e.g., 499 * 2 + 1 = 999)
//     dq10.insert(it_adv, val_adv);
//     printDeque(dq10, "After insert at dynamic position using std::advance");

//     auto it_next = dq10.begin();
//     int pos_next = pos_adv + 1; // Dynamic (e.g., 2 + 1 = 3)
//     it_next = std::next(it_next, pos_next); // Move to dynamic position
//     int val_next = computeInsertionValue(443); // Dynamic value (e.g., 443 * 2 + 1 = 887)
//     dq10.insert(it_next, val_next);
//     printDeque(dq10, "After insert at dynamic position using std::next");
