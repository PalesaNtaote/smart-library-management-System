#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>
#include <sstream>
using namespace std;

// -------------------- FUNCTION DEFINITIONS -------------------- //
string getCurrentDate();

// -------------------- CLASS DEFINITIONS -------------------- //
class Book {
public:
    int ID;
    string Title;
    string Author;
    int CopiesAvailable;
    Book* Left;
    Book* Right;

    struct WaitNode {
        string userID;
        WaitNode* next;
        WaitNode(string id) : userID(id), next(nullptr) {}
    };
    WaitNode* waitFront;
    WaitNode* waitRear;

    Book(int id, string title, string author, int copies);
    void enqueueWaitlist(string userID);
    string dequeueWaitlist();
    bool isWaitlistEmpty();
    void display();
};

class Transaction {
public:
    string userID;
    int bookID;
    string action;
    string date;
    Transaction* next;

    Transaction(string u, int b, string a, Transaction* n = nullptr);
};

class User {
protected:
    string userID;
    string password;
    string name;
public:
    User(string u, string p, string n);
    virtual ~User() {}
    string getID();
    bool checkPassword(string p);
    virtual void displayRole() = 0;
};

class Member : public User {
public:
    Member(string u, string p, string n);
    void displayRole() override;
};

class Librarian : public User {
public:
    Librarian(string u, string p, string n);
    void displayRole() override;
};

const int HASH_SIZE = 101;

struct HashNode {
    string key;
    Book* book;
    HashNode* next;
    HashNode(string k, Book* b);
};

class HashTable {
private:
    HashNode* table[HASH_SIZE];
    int hash(string key);
public:
    HashTable();
    void insert(string key, Book* book);
    Book* search(string key);
};

class Library {
private:
    Book* root;
    Transaction* transactions;
    User* users[100];
    int userCount;
    HashTable titleHash;

    int height(Book* node);
    int balanceFactor(Book* node);
    Book* rotateRight(Book* y);
    Book* rotateLeft(Book* x);
    Book* insertAVL(Book* node, Book* newBook);
    void inorderDisplay(Book* node);
public:
    Library();
    void registerUser(User* u);
    User* loginUser(string id, string pw);
    void addBook(int id, string title, string author, int copies);
    Book* getBookByTitle(string title);
    void displayCatalog();
    void borrowBook(string userID, string title);
    void returnBook(string userID, string title);
    void displayTransactions();
};

// -------------------- MAIN -------------------- //
int main() {
    Library lib;

    lib.registerUser(new Member("U001","pass123","Kholopane"));
    lib.registerUser(new Member("U002","pass456","Ntaote"));
    lib.registerUser(new Librarian("L001","admin123","Librarian1"));

    User* user = lib.loginUser("U001","pass123");
    if(user) { cout<<"Login successful\n"; user->displayRole(); }
    else cout<<"Login failed\n";

 lib.addBook(1,"C++ Programming","Rethabile Mandela",2);
    lib.addBook(2,"Data Structures","Naledi Ramonate",1);
    lib.addBook(3,"Advanced C++ Concepts","Rethabile Mandela",3);
    lib.addBook(4,"Algorithms in C++","Relebohile Tsotako",1);
    lib.addBook(5,"Intro to AI","Paolosi Ramabanta",2);
    lib.displayCatalog();

    lib.borrowBook("U001","C++ Programming");
    lib.borrowBook("U002","Data Structures");
    lib.returnBook("U001","C++ Programming");

    lib.displayTransactions();

    return 0;
}

// -------------------- IMPLEMENTATIONS -------------------- //
string getCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    ostringstream oss;
    oss << setfill('0') << setw(2)
        << ltm->tm_mday << "/"
        << setw(2) << ltm->tm_mon + 1 << "/"
        << 1900 + ltm->tm_year;
    return oss.str();
}

// --- Book ---
Book::Book(int id, string title, string author, int copies)
    : ID(id), Title(title), Author(author), CopiesAvailable(copies),
      Left(nullptr), Right(nullptr), waitFront(nullptr), waitRear(nullptr) {}

void Book::enqueueWaitlist(string userID) {
    WaitNode* newNode = new WaitNode(userID);
    if (!waitRear) waitFront = waitRear = newNode;
    else { waitRear->next = newNode; waitRear = newNode; }
}

string Book::dequeueWaitlist() {
    if (!waitFront) return "";
    WaitNode* temp = waitFront;
    string id = temp->userID;
    waitFront = waitFront->next;
    if (!waitFront) waitRear = nullptr;
    delete temp;
    return id;
}

bool Book::isWaitlistEmpty() { return waitFront == nullptr; }

void Book::display() {
    cout << "Title: " << Title << ", Author: " << Author
         << ", Copies Available: " << CopiesAvailable << endl;
}

// --- Transaction ---
Transaction::Transaction(string u, int b, string a, Transaction* n)
    : userID(u), bookID(b), action(a), date(getCurrentDate()), next(n) {}

// --- User + Derived ---
User::User(string u, string p, string n) : userID(u), password(p), name(n) {}
string User::getID() { return userID; }
bool User::checkPassword(string p) { return password == p; }

Member::Member(string u, string p, string n) : User(u,p,n) {}
void Member::displayRole() { cout << "Member: " << name << endl; }

Librarian::Librarian(string u, string p, string n) : User(u,p,n) {}
void Librarian::displayRole() { cout << "Librarian: " << name << endl; }

// --- HashTable ---
HashNode::HashNode(string k, Book* b) : key(k), book(b), next(nullptr) {}

int HashTable::hash(string key) {
    unsigned int h = 0;
    for (char c : key) h = (h*31 + c) % HASH_SIZE;
    return h;
}

HashTable::HashTable() { for(int i=0;i<HASH_SIZE;i++) table[i]=nullptr; }

void HashTable::insert(string key, Book* book) {
    int idx = hash(key);
    HashNode* node = new HashNode(key, book);
    node->next = table[idx];
    table[idx] = node;
}

Book* HashTable::search(string key) {
    int idx = hash(key);
    HashNode* cur = table[idx];
    while(cur) {
        if(cur->key == key) return cur->book;
        cur = cur->next;
    }
    return nullptr;
}

// --- Library ---
Library::Library() : root(nullptr), transactions(nullptr), userCount(0) {}

int Library::height(Book* node) { if(!node) return 0; return max(height(node->Left), height(node->Right))+1; }
int Library::balanceFactor(Book* node) { if(!node) return 0; return height(node->Left)-height(node->Right); }

Book* Library::rotateRight(Book* y) {
    Book* x = y->Left;
    Book* T2 = x->Right;
    x->Right = y;
    y->Left = T2;
    return x;
}

Book* Library::rotateLeft(Book* x) {
    Book* y = x->Right;
    Book* T2 = y->Left;
    y->Left = x;
    x->Right = T2;
    return y;
}

Book* Library::insertAVL(Book* node, Book* newBook) {
    if(!node) return newBook;
    if(newBook->Title < node->Title) node->Left = insertAVL(node->Left, newBook);
    else node->Right = insertAVL(node->Right, newBook);

    int bf = balanceFactor(node);
    if(bf > 1 && newBook->Title < node->Left->Title) return rotateRight(node);
    if(bf < -1 && newBook->Title > node->Right->Title) return rotateLeft(node);
    if(bf > 1 && newBook->Title > node->Left->Title) { node->Left=rotateLeft(node->Left); return rotateRight(node); }
    if(bf < -1 && newBook->Title < node->Right->Title) { node->Right=rotateRight(node->Right); return rotateLeft(node); }

    return node;
}

void Library::inorderDisplay(Book* node) {
    if(!node) return;
    inorderDisplay(node->Left);
    node->display();
    inorderDisplay(node->Right);
}

void Library::registerUser(User* u) { users[userCount++] = u; }

User* Library::loginUser(string id, string pw) {
    for(int i=0;i<userCount;i++)
        if(users[i]->getID()==id && users[i]->checkPassword(pw)) return users[i];
    return nullptr;
}

void Library::addBook(int id, string title, string author, int copies) {
    Book* b = new Book(id,title,author,copies);
    root = insertAVL(root,b);
    titleHash.insert(title,b);
}

Book* Library::getBookByTitle(string title) { return titleHash.search(title); }

void Library::displayCatalog() { inorderDisplay(root); }

void Library::borrowBook(string userID, string title) {
    Book* b = getBookByTitle(title);
    if(!b) { cout<<"Book not found.\n"; return; }
    if(b->CopiesAvailable>0) {
        b->CopiesAvailable--;
        transactions = new Transaction(userID,b->ID,"Borrowed",transactions);
        cout<<"Book borrowed successfully.\n";
    } else {
        b->enqueueWaitlist(userID);
        cout<<"No copies available. Added to waitlist.\n";
    }
}

void Library::returnBook(string userID, string title) {
    Book* b = getBookByTitle(title);
    if(!b) { cout<<"Book not found.\n"; return; }
    b->CopiesAvailable++;
    transactions = new Transaction(userID,b->ID,"Returned",transactions);
    cout<<"Book returned successfully.\n";
    if(!b->isWaitlistEmpty()) {
        string nextUser = b->dequeueWaitlist();
        cout<<"Notify user "<<nextUser<<": book is available.\n";
    }
}

void Library::displayTransactions() {
    Transaction* cur = transactions;
    cout<<"\nTransactions:\n";
    while(cur) {
        cout<<cur->date<<" | "<<cur->userID<<" | "<<cur->action<<" | BookID: "<<cur->bookID<<"\n";
        cur = cur->next;
    }
}