#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class Book {
private:
    int bookID;
    char title[50];
    char author[50];
    bool issued;

public:
    void addBook() {
        cout << "Enter Book ID: ";
        cin >> bookID;

        cin.ignore();

        cout << "Enter Title: ";
        cin.getline(title, 50);

        cout << "Enter Author: ";
        cin.getline(author, 50);

        issued = false;
    }

    void displayBook() const {
        cout << "\nBook ID: " << bookID;
        cout << "\nTitle: " << title;
        cout << "\nAuthor: " << author;
        cout << "\nStatus: " << (issued ? "Issued" : "Available");
        cout << endl;
    }

    int getBookID() const {
        return bookID;
    }

    const char* getTitle() const {
        return title;
    }

    const char* getAuthor() const {
        return author;
    }

    bool isIssued() const {
        return issued;
    }

    void issueBook() {
        issued = true;
    }

    void returnBook() {
        issued = false;
    }
};

class Member {
private:
    int memberID;
    char memberName[50];

public:
    void addMember() {
        cout << "Enter Member ID: ";
        cin >> memberID;

        cin.ignore();

        cout << "Enter Member Name: ";
        cin.getline(memberName, 50);
    }

    void displayMember() const {
        cout << "\nMember ID: " << memberID;
        cout << "\nMember Name: " << memberName << endl;
    }
};


// Add Book
void addBookRecord() {
    Book book;

    ofstream file("books.dat", ios::binary | ios::app);

    book.addBook();

    file.write((char*)&book, sizeof(book));

    file.close();

    cout << "Book added successfully.\n";
}


// Display All Books
void displayBooks() {
    Book book;

    ifstream file("books.dat", ios::binary);

    while (file.read((char*)&book, sizeof(book))) {
        book.displayBook();
    }

    file.close();
}


// Search by Title
void searchByTitle() {
    Book book;
    char searchTitle[50];
    bool found = false;

    cin.ignore();

    cout << "Enter Title: ";
    cin.getline(searchTitle, 50);

    ifstream file("books.dat", ios::binary);

    while (file.read((char*)&book, sizeof(book))) {
        if (strcmp(book.getTitle(), searchTitle) == 0) {
            book.displayBook();
            found = true;
        }
    }

    file.close();

    if (!found)
        cout << "Book not found.\n";
}


// Search by Author
void searchByAuthor() {
    Book book;
    char searchAuthor[50];
    bool found = false;

    cin.ignore();

    cout << "Enter Author: ";
    cin.getline(searchAuthor, 50);

    ifstream file("books.dat", ios::binary);

    while (file.read((char*)&book, sizeof(book))) {
        if (strcmp(book.getAuthor(), searchAuthor) == 0) {
            book.displayBook();
            found = true;
        }
    }

    file.close();

    if (!found)
        cout << "No books found for this author.\n";
}


// Issue Book
void issueBook() {
    int id;
    Book book;

    cout << "Enter Book ID to Issue: ";
    cin >> id;

    fstream file("books.dat", ios::binary | ios::in | ios::out);

    while (file.read((char*)&book, sizeof(book))) {
        if (book.getBookID() == id) {

            if (!book.isIssued()) {

                book.issueBook();

                file.seekp(-sizeof(book), ios::cur);
                file.write((char*)&book, sizeof(book));

                cout << "Book issued successfully.\n";
            }
            else {
                cout << "Book already issued.\n";
            }

            file.close();
            return;
        }
    }

    cout << "Book not found.\n";
    file.close();
}


// Return Book
void returnBook() {
    int id;
    Book book;

    cout << "Enter Book ID to Return: ";
    cin >> id;

    fstream file("books.dat", ios::binary | ios::in | ios::out);

    while (file.read((char*)&book, sizeof(book))) {
        if (book.getBookID() == id) {

            if (book.isIssued()) {

                book.returnBook();

                file.seekp(-sizeof(book), ios::cur);
                file.write((char*)&book, sizeof(book));

                cout << "Book returned successfully.\n";
            }
            else {
                cout << "Book is already available.\n";
            }

            file.close();
            return;
        }
    }

    cout << "Book not found.\n";
    file.close();
}


// Main Function
int main() {
    int choice;

    do {
        cout << "\n====== LIBRARY MANAGEMENT SYSTEM ======\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Search by Title\n";
        cout << "4. Search by Author\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addBookRecord();
            break;

        case 2:
            displayBooks();
            break;

        case 3:
            searchByTitle();
            break;

        case 4:
            searchByAuthor();
            break;

        case 5:
            issueBook();
            break;

        case 6:
            returnBook();
            break;

        case 7:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 7);

    return 0;
}
