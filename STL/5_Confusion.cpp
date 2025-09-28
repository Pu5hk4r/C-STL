#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include <algorithm> // For std::sort
#include <string>

// Utility function to print any container
template<typename Container>
void printContainer(const Container& cont, const std::string& label = "Container") {
    std::cout << label << ": ";
    for (const auto& item : cont) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
}

int main() {
    // Simulate dynamic input (e.g., from a DSA problem)
    std::vector<int> input = {5, 2, 9, 1, 5, 6}; // Unsorted input

    // 1. Initialize Containers
    std::vector<int> vec(input.begin(), input.end());
    std::list<int> lst(input.begin(), input.end());
    std::deque<int> deq(input.begin(), input.end());

    std::cout << "=== Initial Containers ===" << std::endl;
    printContainer(vec, "Vector");
    printContainer(lst, "List");
    printContainer(deq, "Deque");

    // 2. Default Sorting
    std::cout << "\n=== Default Sorting (Ascending) ===" << std::endl;
    std::sort(vec.begin(), vec.end()); // Sort vector
    lst.sort(); // Sort list
    std::sort(deq.begin(), deq.end()); // Sort deque
    printContainer(vec, "Vector after std::sort");
    printContainer(lst, "List after list.sort");
    printContainer(deq, "Deque after std::sort");

    // 3. Custom Sorting (Descending)
    std::cout << "\n=== Custom Sorting (Descending) ===" << std::endl;
    // Reset containers to unsorted state
    vec = std::vector<int>(input.begin(), input.end());
    lst = std::list<int>(input.begin(), input.end());
    deq = std::deque<int>(input.begin(), input.end());

    // Define custom comparator (descending)
    auto comp = [](int a, int b) { return a > b; };
    std::sort(vec.begin(), vec.end(), comp); // Sort vector with comparator
    lst.sort(comp); // Sort list with comparator
    std::sort(deq.begin(), deq.end(), comp); // Sort deque with comparator
    printContainer(vec, "Vector after std::sort (descending)");
    printContainer(lst, "List after list.sort (descending)");
    printContainer(deq, "Deque after std::sort (descending)");

    // 4. Dynamic Insertion and Re-Sorting
    std::cout << "\n=== Dynamic Insertion and Re-Sorting ===" << std::endl;
    int new_value = 3; // Dynamic value (e.g., computed in a DSA problem)
    
    // Vector: Insert at sorted position
    auto vec_it = std::lower_bound(vec.begin(), vec.end(), new_value, comp);
    vec.insert(vec_it, new_value);
    printContainer(vec, "Vector after inserting 3 and maintaining descending order");

    // List: Insert at sorted position
    auto lst_it = std::find_if(lst.begin(), lst.end(), 
                              [new_value](int x) { return x < new_value; });
    lst.insert(lst_it, new_value);
    printContainer(lst, "List after inserting 3 and maintaining descending order");

    // Deque: Insert at sorted position
    auto deq_it = std::lower_bound(deq.begin(), deq.end(), new_value, comp);
    deq.insert(deq_it, new_value);
    printContainer(deq, "Deque after inserting 3 and maintaining descending order");

    return 0;
}