# Technical Specifications

## Language and structure
C++17 with a pointer-based, unbalanced binary search tree keyed by player ID. Each node contains an NBAPlayer record with left and right child pointers. The destructor frees the tree recursively. Copying the tree is disabled.

## Operations and complexity
Search, insertion, successor and predecessor are O(h), where h is the tree height. Worst-case h is O(n). In-order traversal, counting, and average PPG are O(n).

## Files and testing
`code_1/code.hpp` declares the interface, `code_1/code.cpp` implements it, `app_1/main_1.cpp` contains the menu, and `tests/test.cpp` uses Google Test. CMake builds both application and test executable. Individual tests cover insertion, duplicates, search, navigation, ordering, averages, display, parsing, and CSV loading.

## Constraints
The sample statistics are synthetic. CSV supports simple unquoted comma-separated fields. The tree is not self-balancing and does not expose delete/update operations because the supplied example focuses on insert/search/navigation.
