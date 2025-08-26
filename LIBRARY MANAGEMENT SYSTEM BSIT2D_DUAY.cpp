/******************************************************************************

LIBRARY MANAGEMENT SYSTEM

*******************************************************************************/
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>

using namespace std;

// Forward declaration
class Book;

// Book class
class Book {
private:
    string title;
    string author;
    string isbn;
    bool isAvailable;

public:
    Book(const string& t, const string& a, const string& i, bool avail = true)
        : title(t), author(a), isbn(i), isAvailable(avail) {}

    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    string getISBN() const { return isbn; }
    bool isBookAvailable() const { return isAvailable; }

    void setAvailability(bool status) { isAvailable = status; }

    void display() const {
        cout << "Title: " << title << ", Author: " << author << ", ISBN: " << isbn
             << ", Status: " << (isAvailable ? "Available" : "Borrowed") << endl;
    }

    // Function to write book data to a file
    void writeToFile(ofstream& file) const {
        file << title << "|" << author << "|" << isbn << "|" << isAvailable << endl;
    }
};

// LibraryUser class
class LibraryUser {
private:
    int userId;
    string name;
    vector<string> borrowedBooksISBNs;

public:
    LibraryUser(int id, const string& n) : userId(id), name(n) {}

    int getUserId() const { return userId; }
    string getName() const { return name; }
    vector<string> getBorrowedBooksISBNs() const { return borrowedBooksISBNs; }

    void borrowBook(const string& isbn) { borrowedBooksISBNs.push_back(isbn); }

    void returnBook(const string& isbn) {
        for (size_t i = 0; i < borrowedBooksISBNs.size(); ++i) {
            if (borrowedBooksISBNs[i] == isbn) {
                borrowedBooksISBNs.erase(borrowedBooksISBNs.begin() + i);
                return;
            }
        }
    }

    void displayBorrowedBooks(const vector<Book>& allBooks) const {
        cout << "Books borrowed by " << name << ":" << endl;
        if (borrowedBooksISBNs.empty()) {
            cout << "No books borrowed." << endl;
            return;
        }
        for (const auto& isbn : borrowedBooksISBNs) {
            for (const auto& book : allBooks) {
                if (book.getISBN() == isbn) {
                    book.display();
                    break;
                }
            }
        }
    }

    // Function to write user data to a file
    void writeToFile(ofstream& file) const {
        file << userId << "|" << name;
        for (const auto& isbn : borrowedBooksISBNs) {
            file << "|" << isbn;
        }
        file << endl;
    }
};

// Library class
class Library {
private:
    vector<Book> books;
    vector<LibraryUser> users;

    void saveBooksToFile() {
        ofstream outFile("books.txt");
        if (outFile.is_open()) {
            for (const auto& book : books) {
                book.writeToFile(outFile);
            }
            outFile.close();
        } else {
            cerr << "Error: Unable to open file for saving books." << endl;
        }
    }

    void saveUsersToFile() {
        ofstream outFile("users.txt");
        if (outFile.is_open()) {
            for (const auto& user : users) {
                user.writeToFile(outFile);
            }
            outFile.close();
        } else {
            cerr << "Error: Unable to open file for saving users." << endl;
        }
    }

    void loadBooksFromFile() {
        ifstream inFile("books.txt");
        if (inFile.is_open()) {
            string line;
            while (getline(inFile, line)) {
                size_t pos1 = line.find('|');
                size_t pos2 = line.find('|', pos1 + 1);
                size_t pos3 = line.find('|', pos2 + 1);

                string title = line.substr(0, pos1);
                string author = line.substr(pos1 + 1, pos2 - pos1 - 1);
                string isbn = line.substr(pos2 + 1, pos3 - pos2 - 1);
                bool isAvailable = (line.substr(pos3 + 1) == "1");

                books.emplace_back(title, author, isbn, isAvailable);
            }
            inFile.close();
        }
    }

    void loadUsersFromFile() {
        ifstream inFile("users.txt");
        if (inFile.is_open()) {
            string line;
            while (getline(inFile, line)) {
                size_t pos1 = line.find('|');
                size_t pos2 = line.find('|', pos1 + 1);

                int userId = stoi(line.substr(0, pos1));
                string name = line.substr(pos1 + 1, pos2 - pos1 - 1);

                LibraryUser user(userId, name);
                
                size_t start = pos2 + 1;
                while (true) {
                    size_t nextPos = line.find('|', start);
                    if (nextPos == string::npos) {
                        if (start < line.length()) {
                           user.borrowBook(line.substr(start));
                        }
                        break;
                    }
                    user.borrowBook(line.substr(start, nextPos - start));
                    start = nextPos + 1;
                }
                users.push_back(user);
            }
            inFile.close();
        }
    }

public:
    Library() {
        loadBooksFromFile();
        loadUsersFromFile();
    }
    
    ~Library() {
        saveBooksToFile();
        saveUsersToFile();
    }

    void addBook(const string& title, const string& author, const string& isbn) {
        books.emplace_back(title, author, isbn);
        cout << "Book added successfully!" << endl;
    }

    void removeBook(const string& isbn) {
        for (size_t i = 0; i < books.size(); ++i) {
            if (books[i].getISBN() == isbn) {
                books.erase(books.begin() + i);
                cout << "Book removed successfully!" << endl;
                return;
            }
        }
        cout << "Book not found!" << endl;
    }

    void registerUser(int userId, const string& name) {
        users.emplace_back(userId, name);
        cout << "User registered successfully!" << endl;
    }

    void removeUser(int userId) {
        for (size_t i = 0; i < users.size(); ++i) {
            if (users[i].getUserId() == userId) {
                users.erase(users.begin() + i);
                cout << "User removed successfully!" << endl;
                return;
            }
        }
        cout << "User not found!" << endl;
    }

    void displayAllBooks() const {
        cout << "--- All Books ---" << endl;
        if (books.empty()) {
            cout << "No books in the library." << endl;
        } else {
            for (const auto& book : books) {
                book.display();
            }
        }
    }

    void displayAllUsers() const {
        cout << "--- All Users ---" << endl;
        if (users.empty()) {
            cout << "No users registered." << endl;
        } else {
            for (const auto& user : users) {
                cout << "User ID: " << user.getUserId() << ", Name: " << user.getName() << endl;
            }
        }
    }

    void borrowBook(int userId, const string& isbn) {
        Book* bookPtr = nullptr;
        for (auto& book : books) {
            if (book.getISBN() == isbn) {
                bookPtr = &book;
                break;
            }
        }

        if (!bookPtr) {
            cout << "Error: Book not found." << endl;
            return;
        }

        if (!bookPtr->isBookAvailable()) {
            cout << "Error: Book is currently borrowed." << endl;
            return;
        }

        for (auto& user : users) {
            if (user.getUserId() == userId) {
                user.borrowBook(isbn);
                bookPtr->setAvailability(false);
                cout << "Book borrowed successfully!" << endl;
                return;
            }
        }

        cout << "Error: User not found." << endl;
    }

    void returnBook(int userId, const string& isbn) {
        Book* bookPtr = nullptr;
        for (auto& book : books) {
            if (book.getISBN() == isbn) {
                bookPtr = &book;
                break;
            }
        }

        if (!bookPtr) {
            cout << "Error: Book not found." << endl;
            return;
        }

        for (auto& user : users) {
            if (user.getUserId() == userId) {
                user.returnBook(isbn);
                bookPtr->setAvailability(true);
                cout << "Book returned successfully!" << endl;
                return;
            }
        }

        cout << "Error: User not found." << endl;
    }

    void displayUserBorrowedBooks(int userId) const {
        for (const auto& user : users) {
            if (user.getUserId() == userId) {
                user.displayBorrowedBooks(books);
                return;
            }
        }
        cout << "Error: User not found." << endl;
    }
};

void showMenu() {
    cout << "\n--- Library Management System ---" << endl;
    cout << "1. Add a new book" << endl;
    cout << "2. Remove a book" << endl;
    cout << "3. Register a new user" << endl;
    cout << "4. Remove a user" << endl;
    cout << "5. Display all books" << endl;
    cout << "6. Display all users" << endl;
    cout << "7. Borrow a book" << endl;
    cout << "8. Return a book" << endl;
    cout << "9. Display a user's borrowed books" << endl;
    cout << "10. Exit" << endl;
    cout << "Enter your choice: ";
}

int main() {
    Library myLibrary;
    int choice;
    string title, author, isbn, name;
    int userId;

    while (true) {
        showMenu();
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear the input buffer

        switch (choice) {
            case 1:
                cout << "Enter book title: ";
                getline(cin, title);
                cout << "Enter author: ";
                getline(cin, author);
                cout << "Enter ISBN: ";
                getline(cin, isbn);
                myLibrary.addBook(title, author, isbn);
                break;
            case 2:
                cout << "Enter ISBN of the book to remove: ";
                getline(cin, isbn);
                myLibrary.removeBook(isbn);
                break;
            case 3:
                cout << "Enter user ID: ";
                cin >> userId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter user name: ";
                getline(cin, name);
                myLibrary.registerUser(userId, name);
                break;
            case 4:
                cout << "Enter user ID to remove: ";
                cin >> userId;
                myLibrary.removeUser(userId);
                break;
            case 5:
                myLibrary.displayAllBooks();
                break;
            case 6:
                myLibrary.displayAllUsers();
                break;
            case 7:
                cout << "Enter user ID: ";
                cin >> userId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter ISBN of the book to borrow: ";
                getline(cin, isbn);
                myLibrary.borrowBook(userId, isbn);
                break;
            case 8:
                cout << "Enter user ID: ";
                cin >> userId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter ISBN of the book to return: ";
                getline(cin, isbn);
                myLibrary.returnBook(userId, isbn);
                break;
            case 9:
                cout << "Enter user ID: ";
                cin >> userId;
                myLibrary.displayUserBorrowedBooks(userId);
                break;
            case 10:
                cout << "Exiting program. Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }

    return 0;
}
