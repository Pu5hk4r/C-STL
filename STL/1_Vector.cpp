#include <iostream>
#include <vector>

using namespace std;

int main()
{
    vector<int> v;  // Creating a vector

    // Inserting values at the end
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    v.push_back(4);
    v.push_back(5);
    v.push_back(6);

    cout << "Size: " << v.size() << endl;
    cout << "Capacity: " << v.capacity() << endl;

    v.emplace_back(7); // Similar to push_back

    v.pop_back(); // Removing last element

    // Displaying vector elements
    cout << "Vector elements: ";
    for (const auto &p : v)
        cout << p << " ";
    cout << endl;

    // Accessing elements
    cout << "Element at index 4: v[4] = " << v[4] << ", v.at(4) = " << v.at(4) << endl;
    cout << "Front: " << v.front() << ", Back: " << v.back() << endl;

    // Initializing vector from another vector
    vector<char> vec = {'P', 'U', 'S', 'H', 'K', 'A', 'R'};
    vector<char> vec2(vec);

    cout << "Copied vector: ";
    for (const auto &p : vec2)
        cout << p;
    cout << endl;

    // Erasing an element at index 3
    vec.erase(vec.begin() + 3);
    cout << "After erasing index 3: ";
    for (const auto &p : vec)
        cout << p;
    cout << endl;

    // erasing range based elements
    if (vec.size() > 1) {
        vec.erase(vec.begin() + 1, vec.begin()+ 4 ); // Erasing elements from index 1 to end
    }

    cout << "After range erase: ";
    for (const auto &p : vec)
        cout << p;
    cout << endl;


    //insert o(n)

    v.insert(v.begin() + 2, 100);

    for(const auto &p : v)
        cout<<p<<" ";
    cout<<endl;


    //clear

    vec.clear();

    cout<<"size of vec after clearing "<<vec.size()<<endl;
    cout<<"capacity of vec after clearing "<<vec.capacity()<<endl;
    cout<<" is vec empty .empty() "<<vec.empty()<< endl;

    //iterator begin() , end(), rbegin(), rend()

    vector<int>::iterator it;
    for(it = v.begin() ; it != v.end() ; it++){
        cout<< *(it) << " ";
    }

    cout<<endl;

    vector<int>::reverse_iterator itr;
    for(auto itr = v.rbegin() ; itr != v.rend() ; itr++){
        cout<< *(itr) << " ";

    }

    /*

    for(vector<int>::reverse_iterator itr = v.rbegin() ; itr != v.rend() ; itr++){
        cout<< *(itr) << " ";

        instead use this for(auto it = v.begin(), it != v.end(); it++)

    */

    

    return 0;
}

/*
Vector operations:
- `size()`, `capacity()`, `push_back()`, `pop_back()`, `emplace_back()`, `at()`, `front()`, and `back()` run in O(1).
- `erase()` and `insert()` run in O(n) due to element shifting.
- erase() need iterator usually .begin() + index no.
- erase() can be used for range erase vec.erase(vec.begin() + _ , vec.begin() + _)
- insert() used to  insert no. at any index 
- `vector<int> vec(3,10);` initializes a vector with 3 elements of value 10.
*/
