#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <sstream>

using namespace std;

// Book class
class Book {
private:
    int id;
    string title;
    string author;
    string genre;
    int publicationYear;
    bool isIssued;

public:
    Book(int bookId, string bookTitle, string bookAuthor, string bookGenre, int year)
        : id(bookId), title(bookTitle), author(bookAuthor), genre(bookGenre), 
          publicationYear(year), isIssued(false) {}

    // Getters
    int getId() const { return id; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    string getGenre() const { return genre; }
    int getPublicationYear() const { return publicationYear; }
    bool getIsIssued() const { return isIssued; }

    // Setters
    void setTitle(string newTitle) { title = newTitle; }
    void setAuthor(string newAuthor) { author = newAuthor; }
    void setGenre(string newGenre) { genre = newGenre; }
    void setPublicationYear(int year) { publicationYear = year; }
    void setIsIssued(bool issued) { isIssued = issued; }

    void display() const {
        cout << left << setw(6) << id 
             << setw(30) << (title.length() > 28 ? title.substr(0, 28) + ".." : title)
             << setw(25) << (author.length() > 23 ? author.substr(0, 23) + ".." : author)
             << setw(15) << genre
             << setw(10) << publicationYear
             << setw(10) << (isIssued ? "Issued" : "Available") << endl;
    }
};

// Member class
class Member {
private:
    int id;
    string name;
    string email;
    string phone;
    int booksIssued;

public:
    Member(int memberId, string memberName, string memberEmail, string memberPhone)
        : id(memberId), name(memberName), email(memberEmail), phone(memberPhone), booksIssued(0) {}

    // Getters
    int getId() const { return id; }
    string getName() const { return name; }
    string getEmail() const { return email; }
    string getPhone() const { return phone; }
    int getBooksIssued() const { return booksIssued; }

    // Setters
    void setName(string newName) { name = newName; }
    void setEmail(string newEmail) { email = newEmail; }
    void setPhone(string newPhone) { phone = newPhone; }
    void setBooksIssued(int count) { booksIssued = count; }

    void incrementBooksIssued() { booksIssued++; }
    void decrementBooksIssued() { if (booksIssued > 0) booksIssued--; }

    void display() const {
        cout << left << setw(6) << id 
             << setw(25) << (name.length() > 23 ? name.substr(0, 23) + ".." : name)
             << setw(30) << (email.length() > 28 ? email.substr(0, 28) + ".." : email)
             << setw(15) << phone
             << setw(10) << booksIssued << endl;
    }
};

// Transaction class
class Transaction {
private:
    int transactionId;
    int bookId;
    int memberId;
    string issueDate;
    string dueDate;
    string returnDate;
    bool isReturned;

public:
    Transaction(int transId, int bId, int mId, string issue, string due)
        : transactionId(transId), bookId(bId), memberId(mId), 
          issueDate(issue), dueDate(due), isReturned(false) {}

    // Getters
    int getTransactionId() const { return transactionId; }
    int getBookId() const { return bookId; }
    int getMemberId() const { return memberId; }
    string getIssueDate() const { return issueDate; }
    string getDueDate() const { return dueDate; }
    string getReturnDate() const { return returnDate; }
    bool getIsReturned() const { return isReturned; }

    // Setters
    void setReturnDate(string date) { returnDate = date; }
    void setIsReturned(bool returned) { isReturned = returned; }

    void display() const {
        cout << left << setw(8) << transactionId 
             << setw(8) << bookId
             << setw(8) << memberId
             << setw(15) << issueDate
             << setw(15) << dueDate
             << setw(15) << (returnDate.empty() ? "Not Returned" : returnDate)
             << setw(10) << (isReturned ? "Yes" : "No") << endl;
    }
};

// Library Management System class
class LibraryManagementSystem {
private:
    vector<Book> books;
    vector<Member> members;
    vector<Transaction> transactions;
    int nextBookId;
    int nextMemberId;
    int nextTransactionId;
    
    // File names for data persistence
    const string BOOKS_FILE = "books.txt";
    const string MEMBERS_FILE = "members.txt";
    const string TRANSACTIONS_FILE = "transactions.txt";

public:
    LibraryManagementSystem() : nextBookId(1), nextMemberId(1), nextTransactionId(1) {
        loadData();
    }

    ~LibraryManagementSystem() {
        saveData();
    }

    // Data persistence methods
    void saveData() {
        saveBooks();
        saveMembers();
        saveTransactions();
    }

    void loadData() {
        loadBooks();
        loadMembers();
        loadTransactions();
    }

    void saveBooks() {
        ofstream file(BOOKS_FILE);
        if (file.is_open()) {
            for (const auto& book : books) {
                file << book.getId() << ","
                     << book.getTitle() << ","
                     << book.getAuthor() << ","
                     << book.getGenre() << ","
                     << book.getPublicationYear() << ","
                     << book.getIsIssued() << "\n";
            }
            file.close();
        }
    }

    void loadBooks() {
        ifstream file(BOOKS_FILE);
        if (file.is_open()) {
            books.clear();
            string line;
            while (getline(file, line)) {
                stringstream ss(line);
                string token;
                vector<string> tokens;
                
                while (getline(ss, token, ',')) {
                    tokens.push_back(token);
                }
                
                if (tokens.size() == 6) {
                    int id = stoi(tokens[0]);
                    string title = tokens[1];
                    string author = tokens[2];
                    string genre = tokens[3];
                    int year = stoi(tokens[4]);
                    bool issued = (tokens[5] == "1");
                    
                    Book book(id, title, author, genre, year);
                    book.setIsIssued(issued);
                    books.push_back(book);
                    
                    if (id >= nextBookId) nextBookId = id + 1;
                }
            }
            file.close();
        }
    }

    void saveMembers() {
        ofstream file(MEMBERS_FILE);
        if (file.is_open()) {
            for (const auto& member : members) {
                file << member.getId() << ","
                     << member.getName() << ","
                     << member.getEmail() << ","
                     << member.getPhone() << ","
                     << member.getBooksIssued() << "\n";
            }
            file.close();
        }
    }

    void loadMembers() {
        ifstream file(MEMBERS_FILE);
        if (file.is_open()) {
            members.clear();
            string line;
            while (getline(file, line)) {
                stringstream ss(line);
                string token;
                vector<string> tokens;
                
                while (getline(ss, token, ',')) {
                    tokens.push_back(token);
                }
                
                if (tokens.size() == 5) {
                    int id = stoi(tokens[0]);
                    string name = tokens[1];
                    string email = tokens[2];
                    string phone = tokens[3];
                    int booksIssued = stoi(tokens[4]);
                    
                    Member member(id, name, email, phone);
                    member.setBooksIssued(booksIssued);
                    members.push_back(member);
                    
                    if (id >= nextMemberId) nextMemberId = id + 1;
                }
            }
            file.close();
        }
    }

    void saveTransactions() {
        ofstream file(TRANSACTIONS_FILE);
        if (file.is_open()) {
            for (const auto& trans : transactions) {
                file << trans.getTransactionId() << ","
                     << trans.getBookId() << ","
                     << trans.getMemberId() << ","
                     << trans.getIssueDate() << ","
                     << trans.getDueDate() << ","
                     << trans.getReturnDate() << ","
                     << trans.getIsReturned() << "\n";
            }
            file.close();
        }
    }

    void loadTransactions() {
        ifstream file(TRANSACTIONS_FILE);
        if (file.is_open()) {
            transactions.clear();
            string line;
            while (getline(file, line)) {
                stringstream ss(line);
                string token;
                vector<string> tokens;
                
                while (getline(ss, token, ',')) {
                    tokens.push_back(token);
                }
                
                if (tokens.size() == 7) {
                    int transId = stoi(tokens[0]);
                    int bookId = stoi(tokens[1]);
                    int memberId = stoi(tokens[2]);
                    string issueDate = tokens[3];
                    string dueDate = tokens[4];
                    string returnDate = tokens[5];
                    bool isReturned = (tokens[6] == "1");
                    
                    Transaction trans(transId, bookId, memberId, issueDate, dueDate);
                    trans.setReturnDate(returnDate);
                    trans.setIsReturned(isReturned);
                    transactions.push_back(trans);
                    
                    if (transId >= nextTransactionId) nextTransactionId = transId + 1;
                }
            }
            file.close();
        }
    }

    // Helper functions
    string getCurrentDate() {
        time_t now = time(0);
        tm* localTime = localtime(&now);
        stringstream ss;
        ss << (localTime->tm_year + 1900) << "-"
           << (localTime->tm_mon + 1) << "-"
           << localTime->tm_mday;
        return ss.str();
    }

    string calculateDueDate(int days = 14) {
        time_t now = time(0);
        now += days * 24 * 60 * 60; // Add days in seconds
        tm* localTime = localtime(&now);
        stringstream ss;
        ss << (localTime->tm_year + 1900) << "-"
           << (localTime->tm_mon + 1) << "-"
           << localTime->tm_mday;
        return ss.str();
    }

    // Book management methods
    void addBook() {
        cin.ignore();
        string title, author, genre;
        int year;
        
        cout << "\n=== ADD NEW BOOK ===\n";
        cout << "Enter book title: ";
        getline(cin, title);
        
        cout << "Enter author: ";
        getline(cin, author);
        
        cout << "Enter genre: ";
        getline(cin, genre);
        
        cout << "Enter publication year: ";
        cin >> year;
        
        Book newBook(nextBookId++, title, author, genre, year);
        books.push_back(newBook);
        
        cout << "\nBook added successfully! Book ID: " << newBook.getId() << endl;
        saveBooks();
    }

    void displayAllBooks() {
        if (books.empty()) {
            cout << "\nNo books in the library.\n";
            return;
        }
        
        cout << "\n=== ALL BOOKS ===\n";
        cout << left << setw(6) << "ID"
             << setw(30) << "Title"
             << setw(25) << "Author"
             << setw(15) << "Genre"
             << setw(10) << "Year"
             << setw(10) << "Status" << endl;
        cout << string(96, '-') << endl;
        
        for (const auto& book : books) {
            book.display();
        }
        cout << "\nTotal books: " << books.size() << endl;
    }

    void searchBooks() {
        cin.ignore();
        cout << "\n=== SEARCH BOOKS ===\n";
        cout << "1. Search by title\n";
        cout << "2. Search by author\n";
        cout << "3. Search by genre\n";
        cout << "Enter your choice: ";
        
        int choice;
        cin >> choice;
        cin.ignore();
        
        string searchTerm;
        cout << "Enter search term: ";
        getline(cin, searchTerm);
        
        vector<Book> results;
        
        for (const auto& book : books) {
            bool match = false;
            switch (choice) {
                case 1:
                    match = book.getTitle().find(searchTerm) != string::npos;
                    break;
                case 2:
                    match = book.getAuthor().find(searchTerm) != string::npos;
                    break;
                case 3:
                    match = book.getGenre().find(searchTerm) != string::npos;
                    break;
                default:
                    cout << "Invalid choice!\n";
                    return;
            }
            
            if (match) {
                results.push_back(book);
            }
        }
        
        if (results.empty()) {
            cout << "\nNo books found matching your search.\n";
        } else {
            cout << "\n=== SEARCH RESULTS ===\n";
            cout << left << setw(6) << "ID"
                 << setw(30) << "Title"
                 << setw(25) << "Author"
                 << setw(15) << "Genre"
                 << setw(10) << "Year"
                 << setw(10) << "Status" << endl;
            cout << string(96, '-') << endl;
            
            for (const auto& book : results) {
                book.display();
            }
            cout << "\nFound " << results.size() << " book(s).\n";
        }
    }

    void deleteBook() {
        cout << "\n=== DELETE BOOK ===\n";
        cout << "Enter book ID to delete: ";
        
        int id;
        cin >> id;
        
        auto it = find_if(books.begin(), books.end(), 
                         [id](const Book& b) { return b.getId() == id; });
        
        if (it != books.end()) {
            if (it->getIsIssued()) {
                cout << "Cannot delete book. It is currently issued to a member.\n";
                return;
            }
            
            books.erase(it);
            cout << "Book deleted successfully!\n";
            saveBooks();
        } else {
            cout << "Book with ID " << id << " not found.\n";
        }
    }

    // Member management methods
    void addMember() {
        cin.ignore();
        string name, email, phone;
        
        cout << "\n=== ADD NEW MEMBER ===\n";
        cout << "Enter member name: ";
        getline(cin, name);
        
        cout << "Enter email: ";
        getline(cin, email);
        
        cout << "Enter phone number: ";
        getline(cin, phone);
        
        Member newMember(nextMemberId++, name, email, phone);
        members.push_back(newMember);
        
        cout << "\nMember added successfully! Member ID: " << newMember.getId() << endl;
        saveMembers();
    }

    void displayAllMembers() {
        if (members.empty()) {
            cout << "\nNo members registered.\n";
            return;
        }
        
        cout << "\n=== ALL MEMBERS ===\n";
        cout << left << setw(6) << "ID"
             << setw(25) << "Name"
             << setw(30) << "Email"
             << setw(15) << "Phone"
             << setw(10) << "Books Issued" << endl;
        cout << string(86, '-') << endl;
        
        for (const auto& member : members) {
            member.display();
        }
        cout << "\nTotal members: " << members.size() << endl;
    }

    // Transaction methods
    void issueBook() {
        cout << "\n=== ISSUE BOOK ===\n";
        
        int bookId, memberId;
        cout << "Enter book ID: ";
        cin >> bookId;
        
        // Find book
        auto bookIt = find_if(books.begin(), books.end(), 
                             [bookId](const Book& b) { return b.getId() == bookId; });
        
        if (bookIt == books.end()) {
            cout << "Book with ID " << bookId << " not found.\n";
            return;
        }
        
        if (bookIt->getIsIssued()) {
            cout << "Book is already issued to another member.\n";
            return;
        }
        
        cout << "Enter member ID: ";
        cin >> memberId;
        
        // Find member
        auto memberIt = find_if(members.begin(), members.end(), 
                               [memberId](const Member& m) { return m.getId() == memberId; });
        
        if (memberIt == members.end()) {
            cout << "Member with ID " << memberId << " not found.\n";
            return;
        }
        
        // Check if member has reached book limit (e.g., 5 books)
        if (memberIt->getBooksIssued() >= 5) {
            cout << "Member has reached the maximum limit of issued books (5).\n";
            return;
        }
        
        // Issue the book
        bookIt->setIsIssued(true);
        memberIt->incrementBooksIssued();
        
        string issueDate = getCurrentDate();
        string dueDate = calculateDueDate(14); // 14 days from now
        
        Transaction newTransaction(nextTransactionId++, bookId, memberId, issueDate, dueDate);
        transactions.push_back(newTransaction);
        
        cout << "\nBook issued successfully!\n";
        cout << "Transaction ID: " << newTransaction.getTransactionId() << endl;
        cout << "Book: " << bookIt->getTitle() << endl;
        cout << "Member: " << memberIt->getName() << endl;
        cout << "Issue Date: " << issueDate << endl;
        cout << "Due Date: " << dueDate << endl;
        
        saveBooks();
        saveMembers();
        saveTransactions();
    }

    void returnBook() {
        cout << "\n=== RETURN BOOK ===\n";
        
        int transactionId;
        cout << "Enter transaction ID: ";
        cin >> transactionId;
        
        // Find transaction
        auto transIt = find_if(transactions.begin(), transactions.end(), 
                              [transactionId](const Transaction& t) { 
                                  return t.getTransactionId() == transactionId && !t.getIsReturned(); 
                              });
        
        if (transIt == transactions.end()) {
            cout << "Active transaction with ID " << transactionId << " not found.\n";
            return;
        }
        
        // Find book and member
        int bookId = transIt->getBookId();
        int memberId = transIt->getMemberId();
        
        auto bookIt = find_if(books.begin(), books.end(), 
                             [bookId](const Book& b) { return b.getId() == bookId; });
        
        auto memberIt = find_if(members.begin(), members.end(), 
                               [memberId](const Member& m) { return m.getId() == memberId; });
        
        if (bookIt != books.end()) {
            bookIt->setIsIssued(false);
        }
        
        if (memberIt != members.end()) {
            memberIt->decrementBooksIssued();
        }
        
        string returnDate = getCurrentDate();
        transIt->setReturnDate(returnDate);
        transIt->setIsReturned(true);
        
        cout << "\nBook returned successfully!\n";
        cout << "Book: " << bookIt->getTitle() << endl;
        cout << "Member: " << memberIt->getName() << endl;
        cout << "Return Date: " << returnDate << endl;
        
        // Check if book is overdue
        if (returnDate > transIt->getDueDate()) {
            cout << "Note: This book was returned after the due date.\n";
        }
        
        saveBooks();
        saveMembers();
        saveTransactions();
    }

    void displayAllTransactions() {
        if (transactions.empty()) {
            cout << "\nNo transactions recorded.\n";
            return;
        }
        
        cout << "\n=== ALL TRANSACTIONS ===\n";
        cout << left << setw(8) << "Trans ID"
             << setw(8) << "Book ID"
             << setw(8) << "Member ID"
             << setw(15) << "Issue Date"
             << setw(15) << "Due Date"
             << setw(15) << "Return Date"
             << setw(10) << "Returned" << endl;
        cout << string(79, '-') << endl;
        
        for (const auto& trans : transactions) {
            trans.display();
        }
    }

    void displayIssuedBooks() {
        vector<Book> issuedBooks;
        
        for (const auto& book : books) {
            if (book.getIsIssued()) {
                issuedBooks.push_back(book);
            }
        }
        
        if (issuedBooks.empty()) {
            cout << "\nNo books are currently issued.\n";
            return;
        }
        
        cout << "\n=== ISSUED BOOKS ===\n";
        cout << left << setw(6) << "ID"
             << setw(30) << "Title"
             << setw(25) << "Author"
             << setw(15) << "Genre"
             << setw(10) << "Year" << endl;
        cout << string(86, '-') << endl;
        
        for (const auto& book : issuedBooks) {
            cout << left << setw(6) << book.getId() 
                 << setw(30) << (book.getTitle().length() > 28 ? book.getTitle().substr(0, 28) + ".." : book.getTitle())
                 << setw(25) << (book.getAuthor().length() > 23 ? book.getAuthor().substr(0, 23) + ".." : book.getAuthor())
                 << setw(15) << book.getGenre()
                 << setw(10) << book.getPublicationYear() << endl;
        }
        cout << "\nTotal issued books: " << issuedBooks.size() << endl;
    }

    // Statistics
    void displayStatistics() {
        cout << "\n=== LIBRARY STATISTICS ===\n";
        cout << "Total books: " << books.size() << endl;
        
        int issuedCount = 0;
        int availableCount = 0;
        
        for (const auto& book : books) {
            if (book.getIsIssued()) {
                issuedCount++;
            } else {
                availableCount++;
            }
        }
        
        cout << "Available books: " << availableCount << endl;
        cout << "Issued books: " << issuedCount << endl;
        cout << "Total members: " << members.size() << endl;
        cout << "Total transactions: " << transactions.size() << endl;
        
        // Count overdue books
        int overdueCount = 0;
        string currentDate = getCurrentDate();
        
        for (const auto& trans : transactions) {
            if (!trans.getIsReturned() && currentDate > trans.getDueDate()) {
                overdueCount++;
            }
        }
        
        cout << "Overdue books: " << overdueCount << endl;
    }

    // Main menu
    void displayMenu() {
        cout << "\n=======================================\n";
        cout << "     LIBRARY MANAGEMENT SYSTEM\n";
        cout << "=======================================\n";
        cout << "1.  Add New Book\n";
        cout << "2.  Display All Books\n";
        cout << "3.  Search Books\n";
        cout << "4.  Delete Book\n";
        cout << "5.  Add New Member\n";
        cout << "6.  Display All Members\n";
        cout << "7.  Issue Book to Member\n";
        cout << "8.  Return Book\n";
        cout << "9.  Display All Transactions\n";
        cout << "10. Display Issued Books\n";
        cout << "11. Display Library Statistics\n";
        cout << "12. Save Data\n";
        cout << "13. Load Data\n";
        cout << "0.  Exit\n";
        cout << "=======================================\n";
        cout << "Enter your choice: ";
    }

    void run() {
        int choice;
        
        do {
            displayMenu();
            cin >> choice;
            
            switch (choice) {
                case 1: addBook(); break;
                case 2: displayAllBooks(); break;
                case 3: searchBooks(); break;
                case 4: deleteBook(); break;
                case 5: addMember(); break;
                case 6: displayAllMembers(); break;
                case 7: issueBook(); break;
                case 8: returnBook(); break;
                case 9: displayAllTransactions(); break;
                case 10: displayIssuedBooks(); break;
                case 11: displayStatistics(); break;
                case 12: saveData(); cout << "\nData saved successfully!\n"; break;
                case 13: loadData(); cout << "\nData loaded successfully!\n"; break;
                case 0: cout << "\nThank you for using Library Management System!\n"; break;
                default: cout << "\nInvalid choice. Please try again.\n";
            }
            
            if (choice != 0) {
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
            }
            
        } while (choice != 0);
    }
};

int main() {
    LibraryManagementSystem library;
    library.run();
    return 0;
}