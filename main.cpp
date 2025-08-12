#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct BookNode {
    string title;
    string author;
    int id;
    bool isBorrowed;
    BookNode* next;
    BookNode(string t, string a, int i) : title(t), author(a), id(i), isBorrowed(false), next(nullptr) {}
};

class Member {
protected:
    string name;
    int memberID;
    vector<int> borrowedBooks;
public:
    Member(string n, int id) : name(n), memberID(id) {}
    virtual void displayMember() {
        cout << "Member: " << name << " (ID: " << memberID << ")" << endl;
        if (!borrowedBooks.empty()) {
            cout << "  Borrowed Books: ";
            for (int bid : borrowedBooks) cout << bid << " ";
            cout << endl;
        }
    }
    void borrowBook(int bookID) {
        borrowedBooks.push_back(bookID);
    }
    void returnBook(int bookID) {
        auto it = find(borrowedBooks.begin(), borrowedBooks.end(), bookID);
        if (it != borrowedBooks.end()) borrowedBooks.erase(it);
    }
    string getName() const { return name; }
    int getID() const { return memberID; }
};

class PremiumMember : public Member {
    int rewardPoints;
public:
    PremiumMember(string n, int id, int points) : Member(n, id), rewardPoints(points) {}
    void displayMember() override {
        cout << "Premium Member: " << name << " (ID: " << memberID << ") | Points: " << rewardPoints << endl;
        if (!borrowedBooks.empty()) {
            cout << "  Borrowed Books: ";
            for (int bid : borrowedBooks) cout << bid << " ";
            cout << endl;
        }
    }
    void addPoints(int pts) { rewardPoints += pts; }
};

class BorrowQueue {
    struct Request {
        int bookID;
        string memberName;
        Request* next;
        Request(int id, string name) : bookID(id), memberName(name), next(nullptr) {}
    };
    Request* front;
    Request* rear;
public:
    BorrowQueue() : front(nullptr), rear(nullptr) {}
    void enqueue(int bookID, string memberName) {
        Request* newReq = new Request(bookID, memberName);
        if (!rear) front = rear = newReq;
        else { rear->next = newReq; rear = newReq; }
    }
    void dequeue() {
        if (!front) { cout << "No borrow requests.\n"; return; }
        cout << "Processing borrow request: Book ID " << front->bookID << " for member " << front->memberName << endl;
        Request* temp = front;
        front = front->next;
        if (!front) rear = nullptr;
        delete temp;
    }
    bool isEmpty() { return front == nullptr; }
};

class Library {
    BookNode* head;
public:
    Library() : head(nullptr) {}
    void addBook(string title, string author, int id) {
        BookNode* newBook = new BookNode(title, author, id);
        if (!head) head = newBook;
        else {
            BookNode* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = newBook;
        }
        cout << "Book \"" << title << "\" added.\n";
    }
    void displayBooks() {
        if (!head) { cout << "No books available.\n"; return; }
        BookNode* temp = head;
        cout << "\nBooks in Library:\n";
        while (temp) {
            cout << "ID: " << temp->id << " | " << temp->title << " by " << temp->author;
            if (temp->isBorrowed) cout << " [Borrowed]";
            cout << endl;
            temp = temp->next;
        }
    }
    void sortBooks() {
        if (!head) return;
        bool swapped;
        do {
            swapped = false;
            BookNode* current = head;
            while (current->next) {
                if (current->title > current->next->title) {
                    swap(current->title, current->next->title);
                    swap(current->author, current->next->author);
                    swap(current->id, current->next->id);
                    swap(current->isBorrowed, current->next->isBorrowed);
                    swapped = true;
                }
                current = current->next;
            }
        } while (swapped);
        cout << "Books sorted by title.\n";
    }
    void searchBook(string keyword) {
        BookNode* temp = head;
        bool found = false;
        while (temp) {
            if (temp->title.find(keyword) != string::npos || temp->author.find(keyword) != string::npos) {
                cout << "Found -> ID: " << temp->id << " | " << temp->title << " by " << temp->author;
                if (temp->isBorrowed) cout << " [Borrowed]";
                cout << endl;
                found = true;
            }
            temp = temp->next;
        }
        if (!found) cout << "No matching books found.\n";
    }
    bool borrowBook(int bookID, Member* member) {
        BookNode* temp = head;
        while (temp) {
            if (temp->id == bookID && !temp->isBorrowed) {
                temp->isBorrowed = true;
                member->borrowBook(bookID);
                cout << member->getName() << " borrowed \"" << temp->title << "\".\n";
                return true;
            }
            temp = temp->next;
        }
        cout << "Book ID " << bookID << " is not available for borrowing.\n";
        return false;
    }
    bool returnBook(int bookID, Member* member) {
        BookNode* temp = head;
        while (temp) {
            if (temp->id == bookID && temp->isBorrowed) {
                temp->isBorrowed = false;
                member->returnBook(bookID);
                cout << member->getName() << " returned \"" << temp->title << "\".\n";
                return true;
            }
            temp = temp->next;
        }
        cout << "Book ID " << bookID << " was not borrowed.\n";
        return false;
    }
};

int main() {
    Library myLibrary;
    BorrowQueue requestQueue;

    myLibrary.addBook("C++ Programming", "Bjarne Stroustrup", 101);
    myLibrary.addBook("Data Structures", "Mark Weiss", 102);
    myLibrary.addBook("Algorithms", "Robert Sedgewick", 103);
    myLibrary.addBook("Clean Code", "Robert C. Martin", 104);

    myLibrary.displayBooks();
    myLibrary.sortBooks();
    myLibrary.displayBooks();

    Member* m1 = new Member("Alice", 1);
    PremiumMember* m2 = new PremiumMember("Bob", 2, 120);

    m1->displayMember();
    m2->displayMember();

    // Borrow books
    myLibrary.borrowBook(101, m1);
    myLibrary.borrowBook(104, m2);
    myLibrary.borrowBook(101, m2); // Should fail, already borrowed

    m1->displayMember();
    m2->displayMember();


    myLibrary.returnBook(101, m1);
    myLibrary.returnBook(104, m2);

    m1->displayMember();
    m2->displayMember();

   
    requestQueue.enqueue(102, "Alice");
    requestQueue.enqueue(103, "Bob");

    while (!requestQueue.isEmpty()) {
        requestQueue.dequeue();
    }

    myLibrary.searchBook("Algorithms");
    myLibrary.searchBook("Python");

    delete m1;
    delete m2;
    return 0;
}
