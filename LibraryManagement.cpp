#include <iostream>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

struct Book {
    int id;
    string title;
    bool issued;
};

vector<Book> library;
map<int, string> issuedRecords;

// Display all books
void displayBooks() {
    if (library.empty()) {
        cout << "\nNo books available.\n";
        return;
    }

    cout << "\n===== Library Books =====\n";

    for (const auto &b : library) {
        cout << "ID: " << b.id
             << "\nTitle: " << b.title
             << "\nStatus: " << (b.issued ? "Issued" : "Available")
             << "\n-------------------\n";
    }
}

// Add a new book
void addBook() {
    Book b;

    cout << "\nEnter Book ID: ";
    cin >> b.id;

    cin.ignore();

    cout << "Enter Book Title: ";
    getline(cin, b.title);

    b.issued = false;

    library.push_back(b);

    cout << "\nBook added successfully!\n";
}

// Search book
void searchBook() {
    int id;

    cout << "\nEnter Book ID to search: ";
    cin >> id;

    auto it = find_if(
        library.begin(),
        library.end(),
        [id](Book b) {
            return b.id == id;
        }
    );

    if (it != library.end()) {
        cout << "\nBook Found!\n";
        cout << "ID: " << it->id << endl;
        cout << "Title: " << it->title << endl;
        cout << "Status: "
             << (it->issued ? "Issued" : "Available")
             << endl;
    }
    else {
        cout << "\nBook not found.\n";
    }
}

// Issue book
void issueBook() {
    int id;
    string studentName;

    cout << "\nEnter Book ID to issue: ";
    cin >> id;

    cin.ignore();

    cout << "Enter Student Name: ";
    getline(cin, studentName);

    for (auto &b : library) {

        if (b.id == id) {

            if (b.issued) {
                cout << "\nBook already issued.\n";
                return;
            }

            b.issued = true;
            issuedRecords[id] = studentName;

            cout << "\nBook issued successfully to "
                 << studentName << "!\n";
            return;
        }
    }

    cout << "\nBook not found.\n";
}

// Return book
void returnBook() {
    int id;

    cout << "\nEnter Book ID to return: ";
    cin >> id;

    for (auto &b : library) {

        if (b.id == id) {

            if (!b.issued) {
                cout << "\nBook is already available.\n";
                return;
            }

            b.issued = false;
            issuedRecords.erase(id);

            cout << "\nBook returned successfully!\n";
            return;
        }
    }

    cout << "\nBook not found.\n";
}

int main() {

    // Sample books
    library.push_back({1, "C++ Basics", false});
    library.push_back({2, "Data Structures", false});
    library.push_back({3, "Operating Systems", false});

    int choice;

    do {
        cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n";
        cout << "1. Display Books\n";
        cout << "2. Add Book\n";
        cout << "3. Search Book\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Exit\n";
        cout << "Enter Choice: ";

        cin >> choice;

        switch (choice) {

        case 1:
            displayBooks();
            break;

        case 2:
            addBook();
            break;

        case 3:
            searchBook();
            break;

        case 4:
            issueBook();
            break;

        case 5:
            returnBook();
            break;

        case 6:
            cout << "\nThank you for using the Library Management System!\n";
            break;

        default:
            cout << "\nInvalid choice.\n";
        }

    } while (choice != 6);

    return 0;
}
