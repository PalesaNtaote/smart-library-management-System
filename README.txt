================================================================================
                    NUL SMART LIBRARY SYSTEM
                         CS3400 Mini-Project
================================================================================

PROJECT OVERVIEW
----------------
A library management system combining C++ data structures with Python machine 
learning for book recommendations.

Team Members: Kholopane, Ntaote, [Name], [Name]
Course: CS3400 - Data Structures and Algorithms
Institution: National University of Lesotho (NUL)


================================================================================
WHAT'S INCLUDED
================================================================================

1. C++ Library System (LibrarySystem.h, LibrarySystem.cpp, main.cpp)
   - Add and search books
   - User login (Members and Librarians)
   - Borrow and return books
   - Automatic waitlist when books unavailable
   - Transaction history

2. Python Recommendation System (CS3400.ipynb)
   - Suggests books based on user preferences
   - Uses machine learning (SVD algorithm)
   - Accuracy: 82.39% (8 out of 10 recommendations are good)


================================================================================
DATA STRUCTURES USED
================================================================================

Structure          | Where Used              | Why
-------------------|-------------------------|----------------------------------
BST (Tree)         | Book catalog            | Keeps books sorted by title
Linked List        | Transaction history     | Easy to add new transactions
Queue              | Waitlist                | First come, first served
Hash Table         | Author search           | Very fast lookup
Array              | User storage            | Simple user list


================================================================================
HOW TO RUN
================================================================================

C++ SYSTEM
----------
Linux/Mac:
    g++ -std=c++11 main.cpp LibrarySystem.cpp -o library
    ./library

Windows:
    g++ -std=c++11 main.cpp LibrarySystem.cpp -o library.exe
    library.exe

PYTHON SYSTEM
-------------
    pip install pandas numpy scikit-learn scipy
    jupyter notebook CS3400.ipynb


================================================================================
HOW IT WORKS
================================================================================

C++ SYSTEM EXAMPLE
------------------
    // Register users
    lib.registerUser(new Member("U001", "pass123", "Kholopane"));
    
    // Add books
    lib.addBook(1, "C++ Programming", "Bjarne Stroustrup", 2);
    
    // Borrow book
    lib.borrowBook("U001", "C++ Programming");
    
    // Return book
    lib.returnBook("U001", "C++ Programming");
    
    // View history
    lib.displayTransactions();


PYTHON ML SYSTEM
----------------
1. Load and clean data (167,729 book ratings from 1,003 users)
2. Train recommendation model using SVD
3. Generate top 5 book suggestions for any user
4. Save model for future use


================================================================================
KEY ALGORITHMS
================================================================================

1. BST INSERT (keeps books sorted)
   - Compare new book title with current node
   - Go left if smaller, right if larger
   - Insert when empty spot found
   Time: O(log n) on average

2. QUEUE ENQUEUE (add to waitlist)
   - Create new node with user ID
   - Add to end of queue
   - Update rear pointer
   Time: O(1) - very fast!

3. SVD RECOMMENDATION (predict ratings)
   - Break down user-book matrix into patterns
   - Find hidden preferences
   - Suggest books similar users liked
   Time: O(k × n) for prediction


================================================================================
TEST RESULTS
================================================================================

C++ TESTS
---------
✓ Add book: Works
✓ Search by title: Works
✓ Borrow available book: Works
✓ Borrow unavailable book: Added to waitlist
✓ Return book: Notifies next person in waitlist
✓ Search by author: Shows all books by that author

PYTHON ML TESTS
---------------
- Dataset: 167,729 ratings after cleaning
- Users: 1,003
- Books: 5,825
- Precision: 82.39% (very good!)
- Best settings: 180 components


================================================================================
COMPLEXITY ANALYSIS
================================================================================

TIME COMPLEXITY
---------------
Operation              | Time        | Explanation
-----------------------|-------------|------------------------------------
Add book (BST)         | O(log n)    | Binary search through tree
Search by title (BST)  | O(log n)    | Binary search through tree
Search by author (Hash)| O(1)        | Direct lookup in hash table
Borrow/Return          | O(log n)    | Find book + update
Waitlist add/remove    | O(1)        | Queue operations are instant
Add transaction        | O(1)        | Insert at front of list

SPACE COMPLEXITY
----------------
- Books in tree: O(n)
- Transactions: O(m)
- Waitlists: O(w)
- Total: O(n + m + w)


================================================================================
LIMITATIONS
================================================================================

C++ System:
- Max 100 users (fixed array)
- Data lost when program closes (no database)
- Tree can become unbalanced
- No multi-user support

Python System:
- Can't recommend for brand new users
- Needs retraining for new data
- Large memory usage for predictions


================================================================================
FUTURE IMPROVEMENTS
================================================================================

Short-term:
1. Add database (SQLite) to save data
2. Use AVL tree instead of basic BST (always balanced)
3. Add due dates and late fees
4. Search by ISBN or category

Long-term:
1. Web interface or mobile app
2. Real-time recommendation updates
3. Combine multiple recommendation methods
4. Support multiple library branches


================================================================================
FILES STRUCTURE
================================================================================

NUL-Smart-Library/
├── LibrarySystem.h          (C++ header file)
├── LibrarySystem.cpp        (C++ implementation)
├── main.cpp                 (C++ main program)
├── CS3400.ipynb             (Python ML notebook)
├── cf_model_assets/         (Saved ML models)
│   ├── svd_final_cf_model.pkl
│   ├── cf_id_mappers.pkl
│   └── book_metadata.pkl
└── README.txt               (This file)


================================================================================
LEARNING OUTCOMES
================================================================================

✓ Implemented 5 different data structures from scratch
✓ Analyzed time and space complexity
✓ Built working system with real-world applications
✓ Combined traditional programming with machine learning
✓ Worked as a team on large project


================================================================================
DATASETS USED
================================================================================

1. goodreads_books.json.gz - Book information
2. goodreads_interactions.csv - User ratings
3. book_id_map.csv - Links between datasets


================================================================================
REFERENCES
================================================================================

- Introduction to Algorithms by Cormen et al.
- Data Structures and Algorithm Analysis in C++ by Mark Allen Weiss
- Scikit-learn Documentation (for Python ML)
- Goodreads Dataset (Kaggle)



