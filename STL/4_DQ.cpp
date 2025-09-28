#include <iostream>
#include <deque>
#include <vector>
#include <algorithm> // For std::lower_bound
#include <string>

// Utility function to print deque
void printDeque(const std::deque<int>& dq, const std::string& label = "Deque") {
    std::cout << label << ": ";
    for (const auto& item : dq) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
}

// Simulate DSA logic to compute a value to insert
int computeValue(int input, int index) {
    // Example: value based on input and position (e.g., input * 2 + index)
    return input * 2 + index;
}

// Simulate DSA logic to compute insertion position (e.g., for sorted insertion)
size_t findInsertionPosition(const std::deque<int>& dq, int value) {
    // Use binary search to find the position to insert value in a sorted deque
    auto it = std::lower_bound(dq.begin(), dq.end(), value);
    return std::distance(dq.begin(), it); // Convert iterator to index
}

int main() {
    // Initialize an empty deque to store sorted elements
    std::deque<int> dq;

    // Simulate input: vector of values to insert (e.g., from problem input)
    std::vector<int> input_values = {10, 5, 15, 8, 12}; // Dynamic input

    // 1. Single Element Insertion (Dynamic Position and Value)
    std::cout << "=== Single Element Insertion ===" << std::endl;
    for (size_t i = 0; i < input_values.size(); ++i) {
        int val = computeValue(input_values[i], i); // Dynamic value
        size_t pos = findInsertionPosition(dq, val); // Dynamic position
        if (pos <= dq.size()) { // Validate position
            dq.insert(dq.begin() + pos, val); // Efficient random-access insertion
            printDeque(dq, "After inserting " + std::to_string(val) + " at position " + std::to_string(pos));
        } else {
            dq.push_back(val); // Fallback to push_back if position is at end
            printDeque(dq, "After push_back " + std::to_string(val));
        }
    }

    // 2. Fill Insertion (Dynamic Count and Value)
    std::cout << "\n=== Fill Insertion ===" << std::endl;
    int input_val = 20; // Example input value
    int count = input_val % 5 + 1; // Dynamic count (e.g., 20 % 5 + 1 = 1)
    int fill_val = computeValue(input_val, 0); // Dynamic value (e.g., 20 * 2 + 0 = 40)
    size_t pos_fill = computePosition(dq); // Dynamic position (e.g., size / 2)
    if (pos_fill <= dq.size()) {
        dq.insert(dq.begin() + pos_fill, count, fill_val);
        printDeque(dq, "After inserting " + std::to_string(count) + " copies of " + std::to_string(fill_val) + " at position " + std::to_string(pos_fill));
    } else {
        std::cout << "Invalid position for fill insertion, appending instead" << std::endl;
        for (int i = 0; i < count; ++i) {
            dq.push_back(fill_val);
        }
        printDeque(dq, "After appending " + std::to_string(count) + " copies of " + std::to_string(fill_val));
    }

    // 3. Range Insertion (Dynamic Range and Position)
    std::cout << "\n=== Range Insertion ===" << std::endl;
    std::vector<int> range_input = {30, 31, 32}; // Dynamic range from input/logic
    std::deque<int> temp;
    for (int x : range_input) {
        temp.push_back(computeValue(x, 1)); // Dynamic values (e.g., x * 2 + 1)
    }
    size_t pos_range = computePosition(dq); // Dynamic position
    if (pos_range <= dq.size()) {
        dq.insert(dq.begin() + pos_range, temp.begin(), temp.end());
        printDeque(dq, "After inserting range at position " + std::to_string(pos_range));
    } else {
        dq.insert(dq.end(), temp.begin(), temp.end());
        printDeque(dq, "After inserting range at end");
    }

    // 4. Emplace with Dynamic Position
    std::cout << "\n=== Emplace ===" << std::endl;
    size_t pos_emplace = computePosition(dq); // Dynamic position
    int emplace_val = computeValue(25, 2); // Dynamic value (e.g., 25 * 2 + 2 = 52)
    if (pos_emplace <= dq.size()) {
        dq.emplace(dq.begin() + pos_emplace, emplace_val);
        printDeque(dq, "After emplace " + std::to_string(emplace_val) + " at position " + std::to_string(pos_emplace));
    } else {
        dq.emplace_back(emplace_val);
        printDeque(dq, "After emplace_back " + std::to_string(emplace_val));
    }

    return 0;
}