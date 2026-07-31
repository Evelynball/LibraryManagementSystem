// Library Management System
// Author: Evelyn Ball
// Description: This program manages a library by allowing users to
// add books, register patrons, check out and return books, search the
// catalog, and record transactions.

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <ctime>
#include <limits>

using namespace std;

// Template functions used to safely open input and output files.
template <typename FileType>
bool openInputFile(FileType& file, const string& fileName) {
    file.open(fileName);

    if (!file.is_open()) {
        throw runtime_error("Could not open " + fileName);
    }

    return true;
}

template <typename FileType>
bool openOutputFile(FileType& file, const string& fileName) {
    file.open(fileName);

    if (!file.is_open()) {
        throw runtime_error("Could not create " + fileName);
    }

    return true;
}

// Enumerations used to represent book genres and availability.
enum class Genre { Fiction, NonFiction, Mystery, Science, Biography};
enum class BookStatus { Available, CheckedOut};

// Base class representing a generic library book.
class Book {
    protected:
    string title;
    string author;
    Genre genre;
    BookStatus status;

    public:
    Book(string t, string a, Genre g);
    virtual ~Book() = default;
    
    virtual void displayInfo() const;

    void setStatus(BookStatus s);
    BookStatus getStatus() const;

    string getTitle() const;
    string getAuthor() const;
    Genre getGenre() const;

    bool operator==(const Book& other) const;

    friend ostream& operator<<(ostream& os, const Book& b);
};

// Derived class representing an electronic book
class EBook : public Book {
    double fileSizeMB;

    public:
    EBook(string t, string a, Genre g, double size);
    void displayInfo() const override;
    double getFileSizeMB() const;
};

// Derived class representing a printed book.
class PrintedBook : public Book {
    int pageCount;
    public:

    PrintedBook(string t, string a, Genre g, int pages);
    void displayInfo() const override;
    int getPageCount() const;
};

// Represents a library patron
class Patron {
    string name;
    int id;
    vector<Book*> borrowedBooks;

    public:
    Patron(string n, int i);

    void borrowBook(Book* b);
    void returnBook(Book* b);
    bool hasBorrowedBook(Book* b) const;
    void displayPatron() const;

    int getID() const;
    string getName() const;

    bool operator==(const Patron& other) const;

    friend ostream& operator<<(ostream& os, const Patron& p);
};

// Stores a record of a checkout or return transaction.
class Transaction {
    int patronId;
    string bookTitle;
    string date;

    public:
    Transaction(int pid, string bt);
    void displayTransaction() const;

    friend ostream& operator<<(ostream& os, const Transaction& t);
};

// Main library class that manages books, patrons, and transactions.
class Library {
    vector<Book*> books;
    vector<Patron> patrons;
    vector<Transaction> transactions;

    public:
    ~Library();

    void loadData();
    void saveData();

    void addBook(Book* b);
    void addPatron(const Patron& p);

    void checkoutBook(int patronId, string title);
    void returnBook(int patronId, string title);

    void displayBooks() const;
    void displayPatrons() const;
    void displayTransactions() const;

    void searchByAuthor(string author) const;
    void searchByGenre(Genre genre) const;
};

Book::Book(string t, string a, Genre g) 
    : title(t), author(a), genre(g), status(BookStatus::Available) {
    }

// Displays Info
void Book::displayInfo() const {
    cout << "Title: " << title << endl;
    cout << "Author: " << author << endl;

    cout << "Genre: ";

    switch (genre) {
        case Genre::Fiction:
            cout << "Fiction";
            break;

        case Genre::NonFiction:
            cout << "Nonfiction";
            break;

        case Genre::Mystery:
            cout << "Mystery";
            break;

        case Genre::Science:
            cout << "Science";
            break;

        case Genre::Biography:
            cout << "Biography";
            break;
    }
    cout << endl;

    cout << "Status: ";

    if (status == BookStatus::Available) {
        cout << "Available";
    }
    else {
        cout << "Checked out";
    }
    cout << endl;
}

void Book::setStatus(BookStatus s) {
    status = s;
}

BookStatus Book::getStatus() const {
    return status;
}

string Book::getTitle() const {
    return title;
}

string Book::getAuthor() const {
    return author;
}

Genre Book::getGenre() const {
    return genre;
}

bool Book::operator==(const Book& other) const {
    return title == other.title && author == other.author;
}

ostream& operator<<(ostream& os, const Book& b) {
    os << b.title << " by " << b.author;
    return os;
}

EBook::EBook(string t, string a, Genre g, double size) 
    : Book(t, a, g), fileSizeMB(size) {
}

void EBook::displayInfo() const {
    Book::displayInfo();
    cout << "Type: EBook" << endl;
    cout << "File Size: " << fileSizeMB << " MB" << endl;
    cout << endl;
}

double EBook::getFileSizeMB() const {
    return fileSizeMB;
}

PrintedBook::PrintedBook(string t, string a, Genre g, int pages)
    : Book(t, a, g), pageCount(pages) {
}

void PrintedBook::displayInfo() const {
    Book::displayInfo();
    cout << "Type: Printed Book" << endl;
    cout << "Page Count: " << pageCount << endl;
    cout << endl;
} 

int PrintedBook::getPageCount() const {
    return pageCount;
}

Patron::Patron(string n, int i)
    : name(n), id(i) {
}

void Patron::borrowBook(Book* b) {
    borrowedBooks.push_back(b);
}

void Patron::returnBook(Book* b) {
    for (auto it = borrowedBooks.begin(); it != borrowedBooks.end(); ++it) {
        if (*it == b) {
            borrowedBooks.erase(it);
            return;
        }
    }

    throw runtime_error("This patron did not borrow this book.");
}

bool Patron::hasBorrowedBook(Book* b) const {
    for (Book* book : borrowedBooks) {
        if (book == b) {
            return true;
        }
    }

    return false;
}

 void Patron::displayPatron() const {
    cout << "Patron ID: " << id << endl;
    cout << "Name: " << name << endl;

    cout << "Borrowed Books: ";

    if (borrowedBooks.empty()) {
        cout << "None";
    }
    else {
        for (Book* book : borrowedBooks) {
            cout << book->getTitle() << " ";
        }
    }

    cout << endl;
 }

int Patron::getID() const {
    return id;
}

string Patron::getName() const {
    return name;
}

bool Patron::operator==(const Patron& other) const {
    return id == other.id;
}

ostream& operator<<(ostream& os, const Patron& p) {
    os << "Patron ID: " << p.id << ", Name: " << p.name;
    return os;
}

Transaction::Transaction(int pid, string bt)
    : patronId(pid), bookTitle(bt) {

        time_t currentTime = time(nullptr);
        tm* localTime = localtime(&currentTime);

        char dateBuffer[20];

        if (localTime != nullptr) {
            strftime(dateBuffer, sizeof(dateBuffer), "%m/%d/%Y", localTime);
            date = dateBuffer;
        }
        else {
            date = "Unknown date";
        }
    }

void Transaction::displayTransaction() const {
    cout << "Patron ID: " << patronId << endl;
    cout << "Book Title: " << bookTitle << endl;
    cout << "Date: " << date << endl;
    cout << endl;
}

ostream& operator<<(ostream& os, const Transaction& t) {
    os << t.patronId << "|"
       << t.bookTitle << "|"
       << t.date;

    return os;
}

Library::~Library() {
    for (Book* book : books) {
        delete book;
    }
}

// Reads book and patrons info from text files and loads them into the library.
void Library::loadData() {
    ifstream bookFile;
    ifstream patronFile;

    openInputFile(bookFile, "books.txt");
    openInputFile(patronFile, "patrons.txt");

    string line;

    while (getline(bookFile, line)) {       // Read each line from the books file.
        stringstream ss(line);

        string type;
        string title;
        string author;
        string genreText;
        string extraValue;

        getline(ss, type, '|');            // Split the line into indiviual fields using '|'.
        getline(ss, title, '|');
        getline(ss, author, '|');
        getline(ss, genreText, '|');
        getline(ss, extraValue);

        Genre genre;        // Convert the genre string form the file into the corresponding enum value.

        if (genreText == "Fiction") {
            genre = Genre::Fiction;
        }
        else if (genreText == "NonFiction") {
            genre = Genre::NonFiction;
        }
        else if (genreText == "Mystery") {
            genre = Genre::Mystery;
        }
        else if (genreText == "Science") {
            genre = Genre::Science;
        }
        else if (genreText == "Biography") {
            genre = Genre::Biography;
        }
        else {
            cout << "Invalid genre found in books.txt." << endl;
            continue;
        }

        if (type == "Printed") {        // Create either a PrintedBook or EBook object based on the file data.
            int pages = stoi(extraValue);
            addBook(new PrintedBook(title, author, genre, pages));
        }
        else if (type == "EBook") {
            double fileSize = stod(extraValue);
            addBook(new EBook(title, author, genre, fileSize));
        }
    }

    // Load patrons
    while (getline(patronFile, line)) {         // Read each patron from the patrons file and add them to the library.
        stringstream ss(line);

        string idText;
        string name;

        getline(ss, idText, '|');
        getline(ss, name);

        int id = stoi(idText);
        addPatron(Patron(name, id));
    }

    bookFile.close();
    patronFile.close();

    cout << "Library data loaded successfully." << endl;
}

// Saves all books, patrons, and transaction history to text files.
void Library::saveData() {
    ofstream bookFile;
    ofstream patronFile;

    ofstream transactionFile;

    openOutputFile(transactionFile, "transactions.txt");
    openOutputFile(bookFile, "books.txt");
    openOutputFile(patronFile, "patrons.txt");

    for (Book* book : books) {          // Save every book currently stored in the library.
        if (book == nullptr) {
            continue;
        }

        string genreText;

        switch (book->getGenre()) {     // Convert the genre enum back into text before writing it to the file.
            case Genre::Fiction:
                genreText = "Fiction";
                break;

            case Genre::NonFiction:
                genreText = "NonFiction";
                break;

            case Genre::Mystery:
                genreText = "Mystery";
                break;

            case Genre::Science:
                genreText = "Science";
                break;

            case Genre::Biography:
                genreText = "Biography";
                break;
        }

        PrintedBook* printedBook = dynamic_cast<PrintedBook*>(book);    // Determine the actual book type so correct info can be saved.
        EBook* ebook = dynamic_cast<EBook*>(book);

        if (printedBook != nullptr) {
            bookFile << "Printed|"
                     << book->getTitle() << "|"
                     << book->getAuthor() << "|"
                     << genreText << "|"
                     << printedBook->getPageCount()
                     << endl;

        }
        else if (ebook != nullptr) {
            bookFile << "EBook|"
                     << book->getTitle() << "|"
                     << book->getAuthor() << "|"
                     << genreText << "|"
                     << ebook->getFileSizeMB()
                     << endl;
        }
    }

    for (const Patron& patron : patrons) {      // Save all registered patrons.
        patronFile << patron.getID() << "|"
                   << patron.getName()
                   << endl;
    }

    for (const Transaction& transaction : transactions) {       // Save the transaction history.
        transactionFile << transaction << endl;
    }

    bookFile.close();
    patronFile.close();
    transactionFile.close();

    cout << "Library data saved successfully." << endl;
}

void Library::addBook(Book* b) {
    if (b == nullptr) {
        throw runtime_error("Cannot add a null book.");
    }

    books.push_back(b);
}

void Library::addPatron(const Patron& p) {
    for (const Patron& existingPatron : patrons) {
        if (existingPatron == p) {
            throw runtime_error("A patron with this ID already exists.");
        }
    }

    patrons.push_back(p);
}

void Library::displayBooks() const {
    if (books.empty()) {
        cout << "No books are currently in the library." << endl;
        return;
    }

    cout << "\n--- Books ---" << endl;

    for (const Book* book : books) {
        if (book != nullptr) {
            book->displayInfo();
        }
    }
}

void Library::displayPatrons() const {
    if (patrons.empty()) {
        cout << "No patrons are currently registered." << endl;
        return;
    }

    cout << "\n--- Patrons ---" << endl;

    for (const Patron& patron : patrons) {
        patron.displayPatron();
    }
}

void Library::displayTransactions() const {
    if (transactions.empty()) {
        cout << "No transactions have been recorded." << endl;
        return;
    }

    cout << "\n--- Transactions ---" << endl;

    for (const Transaction& transaction : transactions) {
        transaction.displayTransaction();
    }
}

// Allows a patrons to check out a book and records the transaction.
void Library::checkoutBook(int patronId, string title) {
    Patron* matchingPatron = nullptr;
    Book* matchingBook = nullptr;

    for (Patron& patron : patrons) {        // Search for the patron using the entered ID.
        if (patron.getID() == patronId) {
            matchingPatron = &patron;
            break;
        }
    }

    if (matchingPatron == nullptr) {
        throw runtime_error("Patron ID not found.");
    }

    for (Book* book : books) {          // Search for the requested book by title.
        if (book != nullptr && book->getTitle() == title) {
            matchingBook = book;
            break;
        }
    }

    if (matchingBook == nullptr) {
        throw runtime_error("Book not found.");
    }

    if (matchingBook->getStatus() == BookStatus::CheckedOut) {      // Update the book's status, assign it to the correct patrons, and recoord transaction.
        throw runtime_error("Book is already checked out.");
    }

    matchingBook->setStatus(BookStatus::CheckedOut);
    matchingPatron->borrowBook(matchingBook);

    transactions.push_back(Transaction(patronId, title));

    cout << "\"" << title << "\" was checked out successfully." << endl;
}

// Returns a borrowed book to the library the records the transaction.
void Library::returnBook(int patronId, string title) {
    Patron* matchingPatron = nullptr;
    Book* matchingBook = nullptr;

    for (Patron& patron : patrons) {        // Locate the patron returning the book.
        if (patron.getID() == patronId) {
            matchingPatron = &patron;
            break;
        }
    }

    if (matchingPatron == nullptr) {
        throw runtime_error("Patron ID not found.");
    }

    for (Book* book : books) {      // Locate the book being returned.
        if (book != nullptr && book->getTitle() == title) {
            matchingBook = book;
            break;
        }
    }

    if (matchingBook == nullptr) {
        throw runtime_error("Book not found.");
    }

    if (!matchingPatron->hasBorrowedBook(matchingBook)) {
        throw runtime_error("This patron did not borrow this book.");
    }

    matchingPatron->returnBook(matchingBook);       // Remove the book from the patron and make it available again.
    matchingBook->setStatus(BookStatus::Available);

    transactions.push_back(Transaction(patronId, title));

    cout << "\"" << title << "\" was returned successfully." << endl;
}

// Searches for books written by a specific author.
void Library::searchByAuthor(string author) const {
    bool found = false;

    for (const Book* book : books) {        // Check every book for a matching author
        if (book != nullptr && book->getAuthor() == author) {
            book->displayInfo();
            found = true;
        }
    }

    if (!found) {
        cout << "No books found by that author." << endl;
    }
}

// Searches for books from a selected genre.
void Library::searchByGenre(Genre genre) const {
    bool found = false;

    for (const Book* book : books) {        // Display every book that belongs to the selected program.
        if (book != nullptr && book->getGenre() == genre) {
            book->displayInfo();
            found = true;
        }
    }

    if (!found) {
        cout << "No books found in that genre." << endl;
    }
}

// Displays the main menu, processes user input, and calls the library functions.
int main() {
    Library library;

    try {
        library.loadData();
    }
    catch (const exception& e) {
        cerr << "Application Error: " << e.what() << endl;
        return 1;
    }

    int choice = -1;

    while (choice != 0) {       // Continue displaying menu until the user chooses 0 to exit.
        cout << "\n===== Library Management System =====" << endl;
        cout << "1. View all books" << endl;
        cout << "2. View all patrons" << endl;
        cout << "3. Check out a book" << endl;
        cout << "4. Return a book" << endl;
        cout << "5. Add a new book" << endl;
        cout << "6. Add a new patron" << endl;
        cout << "7. Search books by author" << endl;
        cout << "8. Search books by genre" << endl;
        cout << "9. View transactions" << endl;
        cout << "0. Save and exit" << endl;
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {         // Validate that the user entered a numeric menu option.
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        try {          // Execute the selected menu options and catch any runtime errrors.
            if (choice == 1) {
                library.displayBooks();
            }
            else if (choice == 2) {
                library.displayPatrons();
            }
            else if (choice == 3) {
                int patronId;
                string title;

                cout << "Enter patron ID: ";
                cin >> patronId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Enter book title: ";
                getline(cin, title);

                library.checkoutBook(patronId, title);
            }
            else if (choice == 4) {
                int patronId;
                string title;

                cout << "Enter patron ID: ";
                cin >> patronId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Enter book title: ";
                getline(cin, title);

                library.returnBook(patronId, title);
            }
            else if (choice == 5) {         // Gather info needed to create and add a new book.
                string title;
                string author;
                int genreChoice;
                int typeChoice;

                cout << "Enter book title: ";
                getline(cin, title);

                cout << "Enter author: ";
                getline(cin, author);

                cout << "\nChoose a genre:" << endl;
                cout << "1. Fiction" << endl;
                cout << "2. NonFiction" << endl;
                cout << "3. Mystery" << endl;
                cout << "4. Science" << endl;
                cout << "5. Biography" << endl;
                cout << "Enter genre: ";
                cin >> genreChoice;

                Genre genre;

                switch (genreChoice) {      // Convert the user's numeric genre selection into the corresponding enum value.
                    case 1:
                        genre = Genre::Fiction;
                        break;
                    case 2:
                        genre = Genre::NonFiction;
                        break;
                    case 3:
                        genre = Genre::Mystery;
                        break;
                    case 4:
                        genre = Genre::Science;
                        break;
                    case 5:
                        genre = Genre::Biography;
                        break;
                    default:
                        throw runtime_error("Invalid genre selection.");
                }

                cout << "\nChoose book type:" << endl;
                cout << "1. Printed book" << endl;
                cout << "2. EBook" << endl;
                cout << "Enter type: ";
                cin >> typeChoice;

                if (typeChoice == 1) {       // Create either a printed book or an ebook based on the user's selection.
                    int pageCount;

                    cout << "Enter page count: ";
                    cin >> pageCount;

                    if (pageCount <= 0) {
                        throw runtime_error(
                            "Page count must be greater than zero."
                        );
                    }

                    library.addBook(
                        new PrintedBook(
                            title,
                            author,
                            genre,
                            pageCount
                        )
                    );
                }
                else if (typeChoice == 2) {
                    double fileSize;

                    cout << "Enter file size in MB: ";
                    cin >> fileSize;

                    if (fileSize <= 0) {
                        throw runtime_error(
                            "File size must be greater than zero."
                        );
                    }

                    library.addBook(
                        new EBook(
                            title,
                            author,
                            genre,
                            fileSize
                        )
                    );
                }
                else {
                    throw runtime_error("Invalid book type selection.");
                }

                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );

                cout << "Book added successfully." << endl;
            }
            else if (choice == 6) {
                int patronId;
                string name;

                cout << "Enter patron ID: ";
                cin >> patronId;
                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );

                cout << "Enter patron name: ";
                getline(cin, name);

                library.addPatron(Patron(name, patronId));

                cout << "Patron added successfully." << endl;
            }
            else if (choice == 7) {
                string author;

                cout << "Enter author name: ";
                getline(cin, author);

                library.searchByAuthor(author);
            }
            else if (choice == 8) {
                int genreChoice;

                cout << "\nChoose a genre:" << endl;
                cout << "1. Fiction" << endl;
                cout << "2. NonFiction" << endl;
                cout << "3. Mystery" << endl;
                cout << "4. Science" << endl;
                cout << "5. Biography" << endl;
                cout << "Enter genre: ";
                cin >> genreChoice;

                Genre genre;

                switch (genreChoice) {
                    case 1:
                        genre = Genre::Fiction;
                        break;
                    case 2:
                        genre = Genre::NonFiction;
                        break;
                    case 3:
                        genre = Genre::Mystery;
                        break;
                    case 4:
                        genre = Genre::Science;
                        break;
                    case 5:
                        genre = Genre::Biography;
                        break;
                    default:
                        throw runtime_error("Invalid genre selection.");
                }

                library.searchByGenre(genre);
            }
            else if (choice == 9) {
                library.displayTransactions();
            }
            else if (choice == 0) {
                library.saveData();
                cout << "Library program closed." << endl;
            }
            else {
                cout << "Invalid menu choice." << endl;
            }
        }
        catch (const exception& e) {
            cerr << "Error: " << e.what() << endl;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );
            }
        }
    }

    return 0;
}