#include <iostream>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <string>
#include <algorithm>
#include <numeric>
#include <iterator>

// Custom struct for Point to demonstrate user-defined types
struct Point {
    int x, y;
    Point(int x_, int y_) : x(x_), y(y_) {} // Constructor
    bool operator<(const Point& other) const { // For sorting and set
        return x * x + y * y < other.x * other.x + other.y * other.y;
    }
    bool operator==(const Point& other) const { // For equality checks
        return x == other.x && y == other.y;
    }
    friend std::ostream& operator<<(std::ostream& os, const Point& p) { // For printing
        os << "(" << p.x << "," << p.y << ")";
        return os;
    }
};

// Utility function to print a container
template<typename Container>
void printContainer(const Container& c, const std::string& label = "Container") {
    std::cout << label << ": "; // Print label
    for (const auto& item : c) { // Iterate using range-based for loop
        std::cout << item << " "; // Print each element
    }
    std::cout << std::endl; // New line
}

// Overload for map-like containers
template<typename Key, typename T>
void printContainer(const std::map<Key, T>& c, const std::string& label = "Map") {
    std::cout << label << ": "; // Print label
    for (const auto& pair : c) { // Iterate key-value pairs
        std::cout << "{" << pair.first << ": " << pair.second << "} "; // Print key-value
    }
    std::cout << std::endl; // New line
}

int main() {
    // Initialize sample containers for demonstrations
    std::vector<int> vec = {5, 2, 9, 1, 5, 6}; // Vector for most algorithms
    std::list<std::string> lst = {"apple", "banana", "cherry"}; // List for sequence operations
    std::set<Point> points = {{1, 2}, {3, 4}, {0, 0}}; // Set for ordered operations
    std::vector<int> vec2 = {1, 2, 3, 4, 5}; // Vector for numeric operations

    // 1. Non-Modifying Sequence Operations
    std::cout << "=== Non-Modifying Sequence Operations ===\n";
    // std::for_each: Apply function to each element
    std::for_each(vec.begin(), vec.end(), [](int x) { std::cout << x * 2 << " "; }); // Print doubled values
    std::cout << "\nfor_each (doubled): ";

    // std::count: Count occurrences
    auto count_5 = std::count(vec.begin(), vec.end(), 5); // Count 5s in vec
    std::cout << "count(5): " << count_5 << std::endl; // Print count: 2

    // std::count_if: Count elements satisfying condition
    auto count_even = std::count_if(vec.begin(), vec.end(), [](int x) { return x % 2 == 0; }); // Count even numbers
    std::cout << "count_if(even): " << count_even << std::endl; // Print count: 2

    // std::find: Find first occurrence
    auto find_it = std::find(vec.begin(), vec.end(), 9); // Find 9
    std::cout << "find(9): " << (find_it != vec.end() ? *find_it : -1) << std::endl; // Print 9
    // std::find_if: Find first satisfying condition

    auto find_even = std::find_if(vec.begin(), vec.end(), [](int x) { return x % 2 == 0; }); // Find first even
    std::cout << "find_if(even): " << (find_even != vec.end() ? *find_even : -1) << std::endl; // Print 2

    // std::find_if_not: Find first not satisfying condition
    auto find_odd = std::find_if_not(vec.begin(), vec.end(), [](int x) { return x % 2 == 0; }); // Find first odd
    std::cout << "find_if_not(even): " << (find_odd != vec.end() ? *find_odd : -1) << std::endl; // Print 5

    // std::find_end: Find last occurrence of subsequence
    std::vector<int> sub = {5, 6};
    auto find_end_it = std::find_end(vec.begin(), vec.end(), sub.begin(), sub.end()); // Find last {5,6}
    std::cout << "find_end({5,6}): " << (find_end_it != vec.end() ? std::distance(vec.begin(), find_end_it) : -1) << std::endl; // Print position

    // std::find_first_of: Find first match of any element from another range
    std::vector<int> targets = {1, 9};
    auto find_first = std::find_first_of(vec.begin(), vec.end(), targets.begin(), targets.end()); // Find 1 or 9
    std::cout << "find_first_of({1,9}): " << *find_first << std::endl; // Print 9

    // std::adjacent_find: Find first adjacent equal elements
    auto adj_find = std::adjacent_find(vec.begin(), vec.end()); // Find adjacent duplicates
    std::cout << "adjacent_find: " << (adj_find != vec.end() ? *adj_find : -1) << std::endl; // Print 5

    // std::search: Find first occurrence of subsequence
    auto search_it = std::search(vec.begin(), vec.end(), sub.begin(), sub.end()); // Search for {5,6}
    std::cout << "search({5,6}): " << (search_it != vec.end() ? std::distance(vec.begin(), search_it) : -1) << std::endl; // Print position

    // std::search_n: Find n consecutive occurrences
    auto search_n_it = std::search_n(vec.begin(), vec.end(), 2, 5); // Find two consecutive 5s
    std::cout << "search_n(2, 5): " << (search_n_it != vec.end() ? std::distance(vec.begin(), search_n_it) : -1) << std::endl; // Print position

    // std::equal: Check if two ranges are equal
    std::vector<int> vec3 = {5, 2, 9};
    bool eq = std::equal(vec.begin(), vec.begin() + 3, vec3.begin(), vec3.end()); // Compare first 3 elements
    std::cout << "equal(vec[0:3], vec3): " << (eq ? "true" : "false") << std::endl; // Print true

    // std::is_permutation: Check if one range is permutation of another
    bool is_perm = std::is_permutation(vec.begin(), vec.begin() + 3, vec3.begin(), vec3.end()); // Check permutation
    std::cout << "is_permutation(vec[0:3], vec3): " << (is_perm ? "true" : "false") << std::endl; // Print true

    // std::mismatch: Find first mismatch between two ranges
    auto mismatch_pair = std::mismatch(vec.begin(), vec.end(), vec2.begin()); // Find mismatch
    std::cout << "mismatch(vec, vec2): " << (mismatch_pair.first != vec.end() ? *mismatch_pair.first : -1) << std::endl; // Print 5

    // 2. Modifying Sequence Operations
    std::cout << "\n=== Modifying Sequence Operations ===\n";
    std::vector<int> vec_copy = vec; // Copy for modifications

    // std::copy: Copy range to another
    std::vector<int> copy_dest(vec.size());
    std::copy(vec.begin(), vec.end(), copy_dest.begin()); // Copy vec to copy_dest
    printContainer(copy_dest, "copy_dest after copy"); // Print copied vector

    // std::copy_if: Copy elements satisfying condition
    std::vector<int> copy_if_dest;
    std::copy_if(vec.begin(), vec.end(), std::back_inserter(copy_if_dest), [](int x) { return x > 5; }); // Copy elements > 5
    printContainer(copy_if_dest, "copy_if_dest (x > 5)"); // Print 9 6

    // std::copy_n: Copy n elements
    std::vector<int> copy_n_dest(3);
    std::copy_n(vec.begin(), 3, copy_n_dest.begin()); // Copy first 3 elements
    printContainer(copy_n_dest, "copy_n_dest (n=3)"); // Print 5 2 9

    // std::move: Move range to another
    std::vector<std::string> src = {"move", "this"};
    std::vector<std::string> move_dest(2);
    std::move(src.begin(), src.end(), move_dest.begin()); // Move strings
    printContainer(move_dest, "move_dest after move"); // Print moved strings

    // std::transform: Apply function to range and store result
    std::vector<int> transform_dest(vec.size());
    std::transform(vec.begin(), vec.end(), transform_dest.begin(), [](int x) { return x * 2; }); // Double each element
    printContainer(transform_dest, "transform_dest (doubled)"); // Print doubled values

    // std::replace: Replace specific value
    std::replace(vec_copy.begin(), vec_copy.end(), 5, 10); // Replace 5 with 10
    printContainer(vec_copy, "vec_copy after replace(5, 10)"); // Print modified vector

    // std::replace_if: Replace elements satisfying condition
    std::replace_if(vec_copy.begin(), vec_copy.end(), [](int x) { return x % 2 == 0; }, 0); // Replace even with 0
    printContainer(vec_copy, "vec_copy after replace_if(even, 0)"); // Print modified vector

    // std::fill: Fill range with value
    std::fill(vec_copy.begin(), vec_copy.end(), 1); // Fill with 1
    printContainer(vec_copy, "vec_copy after fill(1)"); // Print 1s

    // std::fill_n: Fill n elements with value
    std::fill_n(vec_copy.begin(), 3, 2); // Fill first 3 with 2
    printContainer(vec_copy, "vec_copy after fill_n(3, 2)"); // Print modified vector

    // std::generate: Generate values using function
    int gen_val = 0;
    std::generate(vec_copy.begin(), vec_copy.end(), [&gen_val]() { return gen_val++; }); // Generate 0, 1, 2, ...
    printContainer(vec_copy, "vec_copy after generate"); // Print generated sequence

    // std::remove: Move elements to be removed to end
    auto remove_it = std::remove(vec.begin(), vec.end(), 5); // Remove 5s
    printContainer(std::vector<int>(vec.begin(), remove_it), "vec after remove(5)"); // Print without 5s

    // std::remove_if: Remove elements satisfying condition
    auto remove_if_it = std::remove_if(vec.begin(), vec.end(), [](int x) { return x % 2 == 0; }); // Remove evens
    printContainer(std::vector<int>(vec.begin(), remove_if_it), "vec after remove_if(even)"); // Print without evens

    // std::unique: Remove consecutive duplicates
    std::vector<int> vec_unique = {1, 1, 2, 2, 3};
    auto unique_it = std::unique(vec_unique.begin(), vec_unique.end()); // Remove consecutive duplicates
    printContainer(std::vector<int>(vec_unique.begin(), unique_it), "vec_unique after unique"); // Print 1 2 3
    
    // std::reverse: Reverse range
    std::reverse(vec.begin(), vec.end()); // Reverse vec
    printContainer(vec, "vec after reverse"); // Print reversed vector
    
    // std::rotate: Rotate elements
    std::rotate(vec.begin(), vec.begin() + 2, vec.end()); // Rotate left by 2
    printContainer(vec, "vec after rotate(2)"); // Print rotated vector
    
    // std::random_shuffle (deprecated) or std::shuffle
    std::shuffle(vec.begin(), vec.end(), std::default_random_engine(0)); // Shuffle with fixed seed
    printContainer(vec, "vec after shuffle"); // Print shuffled vector
    
    // std::swap: Swap two ranges
    std::vector<int> swap_vec = {7, 8, 9};
    std::swap_ranges(vec.begin(), vec.begin() + 3, swap_vec.begin()); // Swap first 3 elements
    printContainer(vec, "vec after swap_ranges"); // Print swapped vector
    printContainer(swap_vec, "swap_vec after swap_ranges"); // Print swapped vector

    // 3. Sorting Operations
    std::cout << "\n=== Sorting Operations ===\n";
    // std::sort: Sort range
    std::sort(vec.begin(), vec.end()); // Sort in ascending order
    printContainer(vec, "vec after sort"); // Print sorted vector
    
    // std::stable_sort: Sort preserving relative order
    std::vector<std::pair<int, std::string>> pairs = {{1, "one"}, {2, "two"}, {1, "one_again"}};
    std::stable_sort(pairs.begin(), pairs.end(), [](const auto& a, const auto& b) { return a.first < b.first; }); // Stable sort by first
    printContainer(pairs, "pairs after stable_sort"); // Print sorted pairs
    
    // std::partial_sort: Sort first k elements
    std::vector<int> vec_partial = {5, 2, 9, 1, 5, 6};
    std::partial_sort(vec_partial.begin(), vec_partial.begin() + 3, vec_partial.end()); // Sort first 3
    printContainer(vec_partial, "vec_partial after partial_sort(3)"); // Print partially sorted
    
    // std::nth_element: Partition around nth element
    std::vector<int> vec_nth = {5, 2, 9, 1, 5, 6};
    std::nth_element(vec_nth.begin(), vec_nth.begin() + 2, vec_nth.end()); // 3rd element in position
    printContainer(vec_nth, "vec_nth after nth_element(2)"); // Print partitioned vector
    
    // std::is_sorted: Check if sorted
    bool sorted = std::is_sorted(vec.begin(), vec.end()); // Check if vec is sorted
    std::cout << "is_sorted(vec): " << (sorted ? "true" : "false") << std::endl; // Print true
    
    // std::is_sorted_until: Find first unsorted element
    auto unsorted_it = std::is_sorted_until(vec_nth.begin(), vec_nth.end()); // Find unsorted point
    std::cout << "is_sorted_until(vec_nth): " << (unsorted_it != vec_nth.end() ? *unsorted_it : -1) << std::endl; // Print first unsorted

    // 4. Binary Search Operations
    std::cout << "\n=== Binary Search Operations ===\n";
    
    // std::lower_bound: Find first element not less than value
    auto lb_it = std::lower_bound(vec.begin(), vec.end(), 5); // Find >= 5
    std::cout << "lower_bound(5): " << (lb_it != vec.end() ? *lb_it : -1) << std::endl; // Print 5
    
    // std::upper_bound: Find first element greater than value
    auto ub_it = std::upper_bound(vec.begin(), vec.end(), 5); // Find > 5
    std::cout << "upper_bound(5): " << (ub_it != vec.end() ? *ub_it : -1) << std::endl; // Print 6
    
    // std::equal_range: Get range of equal elements
    auto range = std::equal_range(vec.begin(), vec.end(), 5); // Range of 5s
    std::cout << "equal_range(5): "; // Print range
    for (auto it = range.first; it != range.second; ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    
    // std::binary_search: Check if value exists
    bool exists = std::binary_search(vec.begin(), vec.end(), 9); // Check if 9 exists
    std::cout << "binary_search(9): " << (exists ? "true" : "false") << std::endl; // Print true

    // 5. Set Operations (on sorted ranges)
    std::cout << "\n=== Set Operations ===\n";
    std::vector<int> set1 = {1, 2, 3, 4};
    std::vector<int> set2 = {3, 4, 5, 6};
    
    // std::merge: Merge two sorted ranges
    std::vector<int> merge_dest(set1.size() + set2.size());
    std::merge(set1.begin(), set1.end(), set2.begin(), set2.end(), merge_dest.begin()); // Merge sorted vectors
    printContainer(merge_dest, "merge_dest after merge"); // Print merged result
    
    // std::inplace_merge: Merge two sorted subranges in-place
    std::vector<int> inplace_merge_vec = {1, 3, 5, 2, 4, 6};
    std::inplace_merge(inplace_merge_vec.begin(), inplace_merge_vec.begin() + 3, inplace_merge_vec.end()); // Merge [0,3) and [3,6)
    printContainer(inplace_merge_vec, "inplace_merge_vec after inplace_merge"); // Print merged vector
    
     // std::includes: Check if one sorted range includes another
    bool includes = std::includes(set1.begin(), set1.end(), set2.begin(), set2.begin() + 2); // Check if set1 includes {3,4}
    std::cout << "includes(set1, {3,4}): " << (includes ? "true" : "false") << std::endl; // Print true
    
    // std::set_union: Compute union of two sorted ranges
    std::vector<int> union_dest(set1.size() + set2.size());
    auto union_end = std::set_union(set1.begin(), set1.end(), set2.begin(), set2.end(), union_dest.begin()); // Compute union
    printContainer(std::vector<int>(union_dest.begin(), union_end), "union_dest after set_union"); // Print union
    
    // std::set_intersection: Compute intersection
    std::vector<int> inter_dest(set1.size());
    auto inter_end = std::set_intersection(set1.begin(), set1.end(), set2.begin(), set2.end(), inter_dest.begin()); // Compute intersection
    printContainer(std::vector<int>(inter_dest.begin(), inter_end), "inter_dest after set_intersection"); // Print intersection
    
    // std::set_difference: Compute difference
    std::vector<int> diff_dest(set1.size());
    auto diff_end = std::set_difference(set1.begin(), set1.end(), set2.begin(), set2.end(), diff_dest.begin()); // Compute difference
    printContainer(std::vector<int>(diff_dest.begin(), diff_end), "diff_dest after set_difference"); // Print difference
    
    // std::set_symmetric_difference: Compute symmetric difference
    std::vector<int> sym_diff_dest(set1.size() + set2.size());
    auto sym_diff_end = std::set_symmetric_difference(set1.begin(), set1.end(), set2.begin(), set2.end(), sym_diff_dest.begin()); // Compute symmetric difference
    printContainer(std::vector<int>(sym_diff_dest.begin(), sym_diff_end), "sym_diff_dest after set_symmetric_difference"); // Print symmetric difference

    // 6. Heap Operations
    std::cout << "\n=== Heap Operations ===\n";
    std::vector<int> heap_vec = {5, 2, 9, 1, 5, 6};
    
    // std::make_heap: Create max heap
    std::make_heap(heap_vec.begin(), heap_vec.end()); // Make max heap
    printContainer(heap_vec, "heap_vec after make_heap"); // Print max heap
    
    // std::push_heap: Add element to heap
    heap_vec.push_back(7);
    std::push_heap(heap_vec.begin(), heap_vec.end()); // Push 7 to heap
    printContainer(heap_vec, "heap_vec after push_heap(7)"); // Print updated heap
    
    // std::pop_heap: Move max to end
    std::pop_heap(heap_vec.begin(), heap_vec.end()); // Move max to end
    printContainer(heap_vec, "heap_vec after pop_heap"); // Print heap with max at end
    
    // std::sort_heap: Sort heap into sorted range
    std::sort_heap(heap_vec.begin(), heap_vec.end()); // Sort heap
    printContainer(heap_vec, "heap_vec after sort_heap"); // Print sorted vector
    
    // std::is_heap: Check if range is heap
    bool is_heap = std::is_heap(heap_vec.begin(), heap_vec.end()); // Check if heap
    std::cout << "is_heap(heap_vec): " << (is_heap ? "true" : "false") << std::endl; // Print false
    
    // std::is_heap_until: Find first non-heap element
    auto heap_until = std::is_heap_until(heap_vec.begin(), heap_vec.end()); // Find non-heap point
    std::cout << "is_heap_until(heap_vec): " << std::distance(heap_vec.begin(), heap_until) << std::endl; // Print position

    // 7. Minimum/Maximum Operations
    std::cout << "\n=== Minimum/Maximum Operations ===\n";
    
    // std::min_element: Find minimum element
    auto min_it = std::min_element(vec.begin(), vec.end()); // Find minimum
    std::cout << "min_element(vec): " << *min_it << std::endl; // Print 1
    
    // std::max_element: Find maximum element
    auto max_it = std::max_element(vec.begin(), vec.end()); // Find maximum
    std::cout << "max_element(vec): " << *max_it << std::endl; // Print 9
    
    // std::minmax_element: Find min and max
    auto minmax_pair = std::minmax_element(vec.begin(), vec.end()); // Find min and max
    std::cout << "minmax_element(vec): min=" << *minmax_pair.first << ", max=" << *minmax_pair.second << std::endl; // Print min=1, max=9
    
    // std::clamp: Clamp value to range (C++17)
    int val = 10;
    std::cout << "clamp(10, 0, 5): " << std::clamp(val, 0, 5) << std::endl; // Print 5

    // 8. Numeric Operations (from <numeric>)
    std::cout << "\n=== Numeric Operations ===\n";
    
    // std::accumulate: Sum elements
    auto sum = std::accumulate(vec2.begin(), vec2.end(), 0); // Sum vec2
    std::cout << "accumulate(vec2): " << sum << std::endl; // Print 15
    
    // std::inner_product: Inner product of two ranges
    std::vector<int> vec4 = {1, 2, 3};
    auto inner = std::inner_product(vec4.begin(), vec4.end(), vec4.begin(), 0); // Sum of products
    std::cout << "inner_product(vec4, vec4): " << inner << std::endl; // Print 14
    
    // std::partial_sum: Compute partial sums
    std::vector<int> partial_sums(vec2.size());
    std::partial_sum(vec2.begin(), vec2.end(), partial_sums.begin()); // Compute partial sums
    printContainer(partial_sums, "partial_sums(vec2)"); // Print 1 3 6 10 15
    
    // std::adjacent_difference: Compute differences between adjacent elements
    std::vector<int> adj_diff(vec2.size());
    std::adjacent_difference(vec2.begin(), vec2.end(), adj_diff.begin()); // Compute differences
    printContainer(adj_diff, "adjacent_difference(vec2)"); // Print 1 1 1 1 1
    
    // std::iota: Fill with increasing values
    std::vector<int> iota_vec(5);
    std::iota(iota_vec.begin(), iota_vec.end(), 10); // Fill with 10, 11, 12, ...
    printContainer(iota_vec, "iota_vec (start=10)"); // Print 10 11 12 13 14

    // 9. DSA Example: Top K Frequent Elements
    std::cout << "\n=== DSA: Top K Frequent Elements ===\n";
    std::vector<int> nums = {1, 1, 1, 2, 2, 3};
    std::map<int, int> freq;
    std::for_each(nums.begin(), nums.end(), [&freq](int x) { freq[x]++; }); // Count frequencies
    printContainer(freq, "freq map"); // Print frequency map
    std::vector<std::pair<int, int>> freq_vec(freq.begin(), freq.end()); // Convert to vector
    std::partial_sort(freq_vec.begin(), freq_vec.begin() + 2, freq_vec.end(),
                      [](const auto& a, const auto& b) { return a.second > b.second; }); // Sort top 2 by frequency
    std::cout << "Top 2 frequent: ";
    for (auto it = freq_vec.begin(); it != freq_vec.begin() + 2; ++it) { // Print top 2
        std::cout << it->first << " ";
    }
    std::cout << std::endl;

    // 10. DSA Example: Merge Intervals
    std::cout << "\n=== DSA: Merge Intervals ===\n";
    std::vector<std::pair<int, int>> intervals = {{1, 3}, {2, 6}, {8, 10}, {15, 18}};
    std::sort(intervals.begin(), intervals.end()); // Sort by start time
    printContainer(intervals, "intervals after sort"); // Print sorted intervals
    std::vector<std::pair<int, int>> merged;
    for (const auto& interval : intervals) { // Merge overlapping intervals
        if (merged.empty() || merged.back().second < interval.first) {
            merged.push_back(interval); // Add non-overlapping interval
        } else {
            merged.back().second = std::max(merged.back().second, interval.second); // Merge
        }
    }
    printContainer(merged, "merged intervals"); // Print merged intervals

    return 0; // End program
}