#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    float price;

    void input() {
        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Title: ";
        getline(cin, title);

        cout << "Enter Author: ";
        getline(cin, author);

        cout << "Enter Price: ";
        cin >> price;
    }

    void display() const {
        cout << "\n-------------------------\n";
        cout << "ID: " << id << endl;
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Price: " << price << endl;
        cout << "-------------------------\n";
    }
};

void loadBooks(vector<Book> &books) {
    ifstream file("books.txt");
    Book b;

    while (file >> b.id) {
        file.ignore();
        getline(file, b.title);
        getline(file, b.author);
        file >> b.price;
        books.push_back(b);
    }

    file.close();
}

void saveBooks(const vector<Book> &books) {
    ofstream file("books.txt");

    for (size_t i = 0; i < books.size(); i++) {
        file << books[i].id << endl;
        file << books[i].title << endl;
        file << books[i].author << endl;
        file << books[i].price << endl;
    }

    file.close();
}

void addBook(vector<Book> &books) {
    Book b;
    b.input();
    books.push_back(b);
    saveBooks(books);
    cout << "Book Added Successfully!\n";
}

void viewBooks(const vector<Book> &books) {
    if (books.empty()) {
        cout << "No Books Available!\n";
        return;
    }

    for (size_t i = 0; i < books.size(); i++) {
        books[i].display();
    }
}

void searchBook(const vector<Book> &books) {
    int id;
    cout << "Enter Book ID to search: ";
    cin >> id;

    for (size_t i = 0; i < books.size(); i++) {
        if (books[i].id == id) {
            books[i].display();
            return;
        }
    }

    cout << "Book Not Found!\n";
}

void updateBook(vector<Book> &books) {
    int id;
    cout << "Enter Book ID to update: ";
    cin >> id;

    for (size_t i = 0; i < books.size(); i++) {
        if (books[i].id == id) {
            cout << "Enter New Details:\n";
            books[i].input();
            saveBooks(books);
            cout << "Book Updated Successfully!\n";
            return;
        }
    }

    cout << "Book Not Found!\n";
}

void deleteBook(vector<Book> &books) {
    int id;
    cout << "Enter Book ID to delete: ";
    cin >> id;

    for (size_t i = 0; i < books.size(); i++) {
        if (books[i].id == id) {
            books.erase(books.begin() + i);
            saveBooks(books);
            cout << "Book Deleted Successfully!\n";
            return;
        }
    }

    cout << "Book Not Found!\n";
}

int main() {
    vector<Book> books;
    loadBooks(books);

    int choice;

    do {
        cout << "\n===== BOOK MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Book\n";
        cout << "2. View All Books\n";
        cout << "3. Search Book\n";
        cout << "4. Update Book\n";
        cout << "5. Delete Book\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addBook(books); break;
            case 2: viewBooks(books); break;
            case 3: searchBook(books); break;
            case 4: updateBook(books); break;
            case 5: deleteBook(books); break;
            case 6: cout << "Exiting Program...\n"; break;
            default: cout << "Invalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}
