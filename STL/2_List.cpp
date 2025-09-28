#include <iostream>
#include <list>
#include <string>
#include <iterator>

void printList(const std::list<int>& lst, const std::string& label = "List") {
    std::cout << label << ": ";
    for (const auto& item : lst) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
}

int main() {
    // 1. Constructor Operations
    std::list<int> lst1; // Default constructor
    std::list<int> lst2(3, 100); // Fill constructor (3 elements with value 100)
    std::list<int> lst3(lst2); // Copy constructor
    std::list<int> lst4 = {1, 2, 3, 4, 5}; // Initializer list constructor
    
    std::cout << "=== Constructor Demo ===" << std::endl;
    printList(lst1, "Default constructor");
    printList(lst2, "Fill constructor (3, 100)");
    printList(lst3, "Copy constructor");
    printList(lst4, "Initializer list");
    
    // 2. Element Access
    std::cout << "\n=== Element Access ===" << std::endl;
    std::cout << "Front element: " << lst4.front() << std::endl;
    std::cout << "Back element: " << lst4.back() << std::endl;
    
    // 3. Modifiers
    std::cout << "\n=== Modifiers ===" << std::endl;
    
    // push_front
    lst1.push_front(10);
    printList(lst1, "After push_front(10)");
    
    // push_back
    lst1.push_back(20);
    printList(lst1, "After push_back(20)");
    
    // pop_front
    lst1.pop_front();
    printList(lst1, "After pop_front()");
    
    // pop_back
    lst1.push_back(30);
    lst1.pop_back();
    printList(lst1, "After pop_back()");
    
    // insert (single element) using std::advance
    auto it = lst4.begin();
    std::advance(it, 1); // Move iterator to position 1
    lst4.insert(it, 99);
    printList(lst4, "After insert(single element 99 at position 1 using std::advance)");
    
    // insert (fill) using std::next
    it = std::next(lst4.begin(), 2); // Move to position 2
    lst4.insert(it, 3, 88); // Insert 3 copies of 88
    printList(lst4, "After insert(3 copies of 88 at position 2 using std::next)");
    
    // insert (range) using std::advance
    std::list<int> temp = {200, 300, 400};
    it = lst4.begin();
    std::advance(it, 3); // Move to position 3
    lst4.insert(it, temp.begin(), temp.end()); // Insert range from temp
    printList(lst4, "After insert(range [200, 300, 400] at position 3 using std::advance)");
    
    // erase
    it = lst4.begin();
    lst4.erase(it);
    printList(lst4, "After erase(first element)");
    
    // clear
    std::list<int> lst5 = {1, 2, 3};
    lst5.clear();
    printList(lst5, "After clear()");
    
    // swap
    std::list<int> lst6 = {10, 20, 30};
    std::list<int> lst7 = {40, 50, 60};
    lst6.swap(lst7);
    printList(lst6, "lst6 after swap");
    printList(lst7, "lst7 after swap");
    
    // resize
    lst4.resize(3);
    printList(lst4, "After resize(3)");
    lst4.resize(5, 100);
    printList(lst4, "After resize(5, 100)");
    
    // emplace
    lst4.emplace(lst4.begin(), 50);
    printList(lst4, "After emplace(50 at begin)");
    
    // emplace_front
    lst4.emplace_front(25);
    printList(lst4, "After emplace_front(25)");
    
    // emplace_back
    lst4.emplace_back(75);
    printList(lst4, "After emplace_back(75)");
    
    // 4. Operations
    std::cout << "\n=== List Operations ===" << std::endl;
    
    // splice
    std::list<int> lst8 = {100, 200};
    lst4.splice(lst4.begin(), lst8);
    printList(lst4, "After splice(lst8)");
    printList(lst8, "lst8 after splice");
    
    // remove
    lst4.push_back(100);
    lst4.remove(100);
    printList(lst4, "After remove(100)");
    
    // remove_if
    lst4.remove_if([](int x) { return x > 50; });
    printList(lst4, "After remove_if(>50)");
    
    // unique
    std::list<int> lst9 = {1, 1, 2, 2, 3, 3};
    lst9.unique();
    printList(lst9, "After unique()");
    
    // merge
    std::list<int> lst10 = {1, 3, 5};
    std::list<int> lst11 = {2, 4, 6};
    lst10.merge(lst11);
    printList(lst10, "After merge");
    printList(lst11, "lst11 after merge");
    
    // sort
    std::list<int> lst12 = {3, 1, 4, 1, 5};
    lst12.sort();
    printList(lst12, "After sort()");
    
    // reverse
    lst12.reverse();
    printList(lst12, "After reverse()");
    
    // 5. Capacity
    std::cout << "\n=== Capacity ===" << std::endl;
    std::cout << "lst4 empty? " << (lst4.empty() ? "Yes" : "No") << std::endl;
    std::cout << "lst4 size: " << lst4.size() << std::endl;
    std::cout << "lst4 max_size: " << lst4.max_size() << std::endl;
    
    // 6. Iterators
    std::cout << "\n=== Iterators ===" << std::endl;
    std::cout << "Forward traversal: ";
    for (auto it = lst4.begin(); it != lst4.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Reverse traversal: ";
    for (auto rit = lst4.rbegin(); rit != lst4.rend(); ++rit) {
        std::cout << *rit << " ";
    }
    std::cout << std::endl;
    
    // 7. Iterator Operations (std::advance and std::next)
    std::cout << "\n=== Iterator Operations ===" << std::endl;
    
    // Demonstrate std::advance
    std::list<int> lst14 = {10, 20, 30, 40, 50};
    auto it_adv = lst14.begin();
    std::advance(it_adv, 2); // Move to third position
    lst14.insert(it_adv, 999);
    printList(lst14, "After insert(999 at position 2 using std::advance)");
    
    // Demonstrate std::next
    std::list<int> lst15 = {10, 20, 30, 40, 50};
    auto it_next = std::next(lst15.begin(), 3); // Move to fourth position
    lst15.insert(it_next, 888);
    printList(lst15, "After insert(888 at position 3 using std::next)");
    
    // 8. Assignment
    std::cout << "\n=== Assignment ===" << std::endl;
    std::list<int> lst13;
    lst13.assign(3, 200);
    printList(lst13, "After assign(3, 200)");
    
    lst13.assign(lst4.begin(), lst4.end());
    printList(lst13, "After assign(range)");



    // auto it = l.begin();
    // for (int i = 0; i < 2 && it != l.end(); ++i) {
    // ++it;
    // }
    
    // l.insert(it, 999);
    
    return 0;
}