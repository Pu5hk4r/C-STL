#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

// Utility function to print a string
void printString(const std::string& s, const std::string& label = "String") {
    std::cout << label << ": \"" << s << "\"" << std::endl; // Print string with label
}

int main() {
    // 1. Constructors
    std::string s1; // Default constructor: empty string
    std::string s2("Hello"); // Constructor from C-string
    std::string s3(5, 'a'); // Constructor: 5 'a's
    std::string s4(s2); // Copy constructor
    std::string s5(s2, 1, 3); // Substring constructor: "ell" from s2
    std::string s6({'H', 'i'}); // Constructor from initializer list
    printString(s1, "s1 (default)"); // Print empty string
    printString(s2, "s2 (C-string)"); // Print "Hello"
    printString(s3, "s3 (5 'a's)"); // Print "aaaaa"
    printString(s4, "s4 (copy)"); // Print "Hello"
    printString(s5, "s5 (substring)"); // Print "ell"
    printString(s6, "s6 (initializer list)"); // Print "Hi"

    // 2. Assignment Operations
    std::string s7;
    s7 = s2; // Assignment operator: copy "Hello"
    std::string s8;
    s8.assign("World"); // Assign from C-string
    std::string s9;
    s9.assign(s2, 1, 3); // Assign substring: "ell"
    std::string s10;
    s10.assign(3, 'b'); // Assign 3 'b's
    printString(s7, "s7 (operator=)"); // Print "Hello"
    printString(s8, "s8 (assign C-string)"); // Print "World"
    printString(s9, "s9 (assign substring)"); // Print "ell"
    printString(s10, "s10 (assign 3 'b's)"); // Print "bbb"

    // 3. Access Operations
    std::string s11 = "Hello, World!";
    char& ch = s11[1]; // Access 2nd char via operator[] (modifiable)
    std::cout << "s11[1]: " << ch << std::endl; // Print 'e'
    ch = 'E'; // Modify via operator[]
    printString(s11, "s11 after s11[1] = 'E'"); // Print "HEllo, World!"
    char ch_at = s11.at(2); // Access 3rd char via at() (bounds-checked)
    std::cout << "s11.at(2): " << ch_at << std::endl; // Print 'l'
    std::cout << "s11.front(): " << s11.front() << std::endl; // Print first char: 'H'
    std::cout << "s11.back(): " << s11.back() << std::endl; // Print last char: '!'
    const char* cstr = s11.c_str(); // Get C-string representation
    std::cout << "s11.c_str(): " << cstr << std::endl; // Print "HEllo, World!"
    std::string data_str = s11.data(); // Get raw data (C++11)
    printString(data_str, "s11.data()"); // Print "HEllo, World!"

    // 4. Modification Operations
    std::string s12 = "Hello";
    s12 += " World"; // Append C-string
    printString(s12, "s12 after += ' World'"); // Print "Hello World"
    s12.append("!"); // Append C-string
    printString(s12, "s12 after append('!')"); // Print "Hello World!"
    s12.push_back('?'); // Append single char
    printString(s12, "s12 after push_back('?')"); // Print "Hello World!?"
    s12.pop_back(); // Remove last char
    printString(s12, "s12 after pop_back()"); // Print "Hello World!"
    s12.insert(5, ","); // Insert ',' at position 5
    printString(s12, "s12 after insert(5, ',')"); // Print "Hello, World!"
    s12.erase(5, 1); // Erase ',' at position 5
    printString(s12, "s12 after erase(5, 1)"); // Print "Hello World!"
    s12.replace(6, 5, "Everyone"); // Replace "World" with "Everyone"
    printString(s12, "s12 after replace(6, 5, 'Everyone')"); // Print "Hello, Everyone!"
    s12.clear(); // Clear string
    printString(s12, "s12 after clear"); // Print empty string
    s12.resize(5, 'x'); // Resize to 5 chars, fill with 'x'
    printString(s12, "s12 after resize(5, 'x')"); // Print "xxxxx"

    // 5. Capacity Operations
    std::string s13 = "Hello";
    std::cout << "s13 size: " << s13.size() << std::endl; // Print size: 5
    std::cout << "s13 length: " << s13.length() << std::endl; // Print length: 5 (same as size)
    std::cout << "s13 capacity: " << s13.capacity() << std::endl; // Print capacity (varies)
    s13.reserve(20); // Reserve space for 20 chars
    std::cout << "s13 capacity after reserve(20): " << s13.capacity() << std::endl; // Print new capacity
    s13.shrink_to_fit(); // Reduce capacity to size
    std::cout << "s13 capacity after shrink_to_fit: " << s13.capacity() << std::endl; // Print reduced capacity
    std::cout << "s13 empty: " << (s13.empty() ? "true" : "false") << std::endl; // Print empty status: false
    s13.clear(); // Clear string
    std::cout << "s13 empty after clear: " << (s13.empty() ? "true" : "false") << std::endl; // Print true

    // 6. Iterator Operations
    std::string s14 = "Iterator";
    std::cout << "s14 using iterators: "; // Print using iterators
    for (auto it = s14.begin(); it != s14.end(); ++it) { // Forward traversal
        std::cout << *it << " "; // Dereference iterator
    }
    std::cout << std::endl;
    std::cout << "s14 reverse using iterators: "; // Reverse traversal
    for (auto rit = s14.rbegin(); rit != s14.rend(); ++rit) { // Reverse iterators
        std::cout << *rit << " "; // Dereference reverse iterator
    }
    std::cout << std::endl;
    *s14.begin() = 'i'; // Modify first char via iterator
    printString(s14, "s14 after *begin() = 'i'"); // Print "iterator"

    // 7. Comparison Operations
    std::string s15 = "apple";
    std::string s16 = "banana";
    std::cout << "s15 == s16: " << (s15 == s16 ? "true" : "false") << std::endl; // Compare: false
    std::cout << "s15 < s16: " << (s15 < s16 ? "true" : "false") << std::endl; // Compare: true
    std::cout << "s15.compare(s16): " << s15.compare(s16) << std::endl; // Compare: negative
    std::string s17 = "apple";
    std::cout << "s15 == s17: " << (s15 == s17 ? "true" : "false") << std::endl; // Compare: true

    // 8. Search Operations
    std::string s18 = "Hello, World!";
    size_t pos = s18.find("World"); // Find first occurrence of "World"
    std::cout << "s18.find('World'): " << pos << std::endl; // Print position: 7
    pos = s18.find('o'); // Find first 'o'
    std::cout << "s18.find('o'): " << pos << std::endl; // Print position: 4
    pos = s18.rfind("o"); // Find last 'o'
    std::cout << "s18.rfind('o'): " << pos << std::endl; // Print position: 8
    pos = s18.find_first_of("aeiou"); // Find first vowel
    std::cout << "s18.find_first_of('aeiou'): " << pos << std::endl; // Print position: 1
    pos = s18.find_last_of("aeiou"); // Find last vowel
    std::cout << "s18.find_last_of('aeiou'): " << pos << std::endl; // Print position: 8
    pos = s18.find_first_not_of("Helo,"); // Find first non-"Helo,"
    std::cout << "s18.find_first_not_of('Helo,'): " << pos << std::endl; // Print position: 6
    pos = s18.find_last_not_of("World!"); // Find last non-"World!"
    std::cout << "s18.find_last_not_of('World!'): " << pos << std::endl; // Print position: 5

    // 9. Substring Operations
    std::string s19 = "Hello, World!";
    std::string sub1 = s19.substr(7, 5); // Get substring "World"
    printString(sub1, "s19.substr(7, 5)"); // Print "World"
    std::string sub2 = s19.substr(7); // Get substring from position 7 to end
    printString(sub2, "s19.substr(7)"); // Print "World!"

    // 10. Concatenation Operations
    std::string s20 = "Hello";
    std::string s21 = s20 + ", " + "World!"; // Concatenate using +
    printString(s21, "s21 (concatenation)"); // Print "Hello, World!"
    s20.append(s19, 7, 5); // Append "World" from s19
    printString(s20, "s20 after append(s19, 7, 5)"); // Print "HelloWorld"

    // 11. Conversion Operations
    std::string s22 = "123";
    int num = std::stoi(s22); // Convert to int
    std::cout << "std::stoi(s22): " << num << std::endl; // Print 123
    std::string s23 = "45.67";
    double dnum = std::stod(s23); // Convert to double
    std::cout << "std::stod(s23): " << dnum << std::endl; // Print 45.67
    std::string s24 = std::to_string(123); // Convert int to string
    printString(s24, "std::to_string(123)"); // Print "123"

    // 12. DSA Example: String Tokenization
    std::string s25 = "apple,banana,cherry";
    std::vector<std::string> tokens;
    size_t start = 0, end;
    while ((end = s25.find(',', start)) != std::string::npos) { // Find delimiters
        tokens.push_back(s25.substr(start, end - start)); // Extract token
        start = end + 1; // Move to next token
    }
    tokens.push_back(s25.substr(start)); // Add last token
    std::cout << "Tokens from s25: "; // Print tokens
    for (const auto& token : tokens) {
        std::cout << "\"" << token << "\" ";
    }
    std::cout << std::endl;

    // 13. DSA Example: Palindrome Check
    std::string s26 = "radar";
    bool is_palindrome = true;
    for (size_t i = 0; i < s26.size() / 2; ++i) { // Check first half vs last half
        if (s26[i] != s26[s26.size() - 1 - i]) { // Compare characters
            is_palindrome = false;
            break;
        }
    }
    std::cout << "s26 is palindrome: " << (is_palindrome ? "true" : "false") << std::endl; // Print true

    // 14. DSA Example: Reverse String
    std::string s27 = "Hello";
    std::reverse(s27.begin(), s27.end()); // Reverse using iterators
    printString(s27, "s27 after reverse"); // Print "olleH"

    // 15. DSA Example: Frequency Counting
    std::string s28 = "banana";
    std::map<char, int> freq;
    for (char c : s28) { // Count frequency of each character
        freq[c]++;
    }
    std::cout << "Character frequencies in s28: "; // Print frequencies
    for (const auto& pair : freq) {
        std::cout << "{" << pair.first << ": " << pair.second << "} ";
    }
    std::cout << std::endl;

    return 0; // End program
}