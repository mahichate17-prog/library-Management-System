
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <limits>
#include <cstdio>
using namespace std;

class Book
{
public:
    int bookID;
    string title;
    string author;
    int quantity;
    int available;

    void addBook();
    void displayBooks();
    void searchBook();
    void issueBook();
    void returnBook();
    void displayIssuedBooks();
};

// READ BOOK RECORD
bool readBook(ifstream &fin, Book &b)
{
    string line, id, qty, avail;

    if (!getline(fin, line))
        return false;

    stringstream ss(line);

    getline(ss, id, '|');
    getline(ss, b.title, '|');
    getline(ss, b.author, '|');
    getline(ss, qty, '|');
    getline(ss, avail);

    b.bookID = stoi(id);
    b.quantity = stoi(qty);
    b.available = stoi(avail);

    return true;
}

// WRITE BOOK RECORD
void writeBook(ofstream &fout, Book &b)
{
    fout << b.bookID << "|"
         << b.title << "|"
         << b.author << "|"
         << b.quantity << "|"
         << b.available << endl;
}

// CHECK DUPLICATE BOOK ID
bool bookExists(int id)
{
    ifstream fin("books.txt");
    Book b;

    while (readBook(fin, b))
    {
        if (b.bookID == id)
        {
            fin.close();
            return true;
        }
    }

    fin.close();
    return false;
}

// ADD BOOK
void Book::addBook()
{
    cout << "\nEnter Book ID: ";
    cin >> bookID;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (bookExists(bookID))
    {
        cout << "\nBook ID already exists!";
        return;
    }

    cout << "Enter Book Title: ";
    getline(cin, title);

    cout << "Enter Author Name: ";
    getline(cin, author);

    cout << "Enter Quantity: ";
    cin >> quantity;

    if (quantity <= 0)
    {
        cout << "\nInvalid quantity!";
        return;
    }

    available = quantity;

    ofstream fout("books.txt", ios::app);

    if (!fout)
    {
        cout << "\nFile opening error!";
        return;
    }

    writeBook(fout, *this);
    fout.close();

    cout << "\nBook Added Successfully!";
}

// DISPLAY ALL BOOKS
void Book::displayBooks()
{
    ifstream fin("books.txt");

    if (!fin)
    {
        cout << "\nNo books found!";
        return;
    }

    Book b;
    bool found = false;

    cout << "\n===== LIBRARY BOOKS =====\n";

    while (readBook(fin, b))
    {
        cout << "\nBook ID: " << b.bookID;
        cout << "\nTitle: " << b.title;
        cout << "\nAuthor: " << b.author;
        cout << "\nTotal Copies: " << b.quantity;
        cout << "\nAvailable Copies: " << b.available;
        cout << "\n-------------------------\n";

        found = true;
    }

    if (!found)
        cout << "\nNo records available.";

    fin.close();
}

// SEARCH BOOK BY TITLE OR AUTHOR
void Book::searchBook()
{
    string keyword;
    bool found = false;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nEnter Book Title or Author to search: ";
    getline(cin, keyword);

    ifstream fin("books.txt");
    Book b;

    while (readBook(fin, b))
    {
        if (b.title.find(keyword) != string::npos ||
            b.author.find(keyword) != string::npos)
        {
            cout << "\nBook ID: " << b.bookID;
            cout << "\nTitle: " << b.title;
            cout << "\nAuthor: " << b.author;
            cout << "\nAvailable Copies: " << b.available;
            cout << "\n-------------------------\n";

            found = true;
        }
    }

    fin.close();

    if (!found)
        cout << "\nBook Not Found!";
}

// ISSUE BOOK
void Book::issueBook()
{
    int id, memberID;
    string memberName;
    bool found = false;

    cout << "\nEnter Book ID: ";
    cin >> id;

    cout << "Enter Member ID: ";
    cin >> memberID;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Member Name: ";
    getline(cin, memberName);

    // Check whether book is available
    ifstream fin("books.txt");
    ofstream fout("temp.txt");

    if (!fin || !fout)
    {
        cout << "\nFile opening error!";
        return;
    }

    Book b;

    while (readBook(fin, b))
    {
        if (b.bookID == id)
        {
            found = true;

            if (b.available > 0)
                b.available--;
        }

        writeBook(fout, b);
    }

    fin.close();
    fout.close();

    if (!found)
    {
        remove("temp.txt");
        cout << "\nBook Not Found!";
        return;
    }

    // Check whether a copy was actually available
    ifstream check("books.txt");
    bool canIssue = false;

    while (readBook(check, b))
    {
        if (b.bookID == id && b.available > 0)
        {
            canIssue = true;
            break;
        }
    }

    check.close();

    if (!canIssue)
    {
        remove("temp.txt");
        cout << "\nBook is not available!";
        return;
    }

    // Save issue record
    ofstream issue("issued.txt", ios::app);

    if (!issue)
    {
        remove("temp.txt");
        cout << "\nIssue record file error!";
        return;
    }

    issue << id << "|"
          << memberID << "|"
          << memberName << endl;

    issue.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    cout << "\nBook Issued Successfully!";
}

// RETURN BOOK
void Book::returnBook()
{
    int id, memberID;
    bool found = false;

    cout << "\nEnter Book ID: ";
    cin >> id;

    cout << "Enter Member ID: ";
    cin >> memberID;

    ifstream fin("issued.txt");
    ofstream fout("temp_issue.txt");

    if (!fin || !fout)
    {
        cout << "\nFile opening error!";
        return;
    }

    string line, book, member, name;

    while (getline(fin, line))
    {
        stringstream ss(line);

        getline(ss, book, '|');
        getline(ss, member, '|');
        getline(ss, name);

        if (stoi(book) == id && stoi(member) == memberID)
        {
            found = true;
            continue;
        }

        fout << line << endl;
    }

    fin.close();
    fout.close();

    if (!found)
    {
        remove("temp_issue.txt");
        cout << "\nIssue record not found!";
        return;
    }

    // Increase available book quantity
    ifstream bookFile("books.txt");
    ofstream tempBook("temp.txt");

    if (!bookFile || !tempBook)
    {
        remove("temp_issue.txt");
        cout << "\nBook file error!";
        return;
    }

    Book b;

    while (readBook(bookFile, b))
    {
        if (b.bookID == id)
            b.available++;

        writeBook(tempBook, b);
    }

    bookFile.close();
    tempBook.close();

    remove("issued.txt");
    rename("temp_issue.txt", "issued.txt");

    remove("books.txt");
    rename("temp.txt", "books.txt");

    cout << "\nBook Returned Successfully!";
}

// DISPLAY ISSUED BOOKS
void Book::displayIssuedBooks()
{
    ifstream fin("issued.txt");

    if (!fin)
    {
        cout << "\nNo issued books found!";
        return;
    }

    string line, book, member, name;
    bool found = false;

    cout << "\n===== ISSUED BOOK RECORDS =====\n";

    while (getline(fin, line))
    {
        stringstream ss(line);

        getline(ss, book, '|');
        getline(ss, member, '|');
        getline(ss, name);

        cout << "\nBook ID: " << book;
        cout << "\nMember ID: " << member;
        cout << "\nMember Name: " << name;
        cout << "\n-------------------------\n";

        found = true;
    }

    if (!found)
        cout << "\nNo issued books available.";

    fin.close();
}

// MAIN FUNCTION
int main()
{
    Book b;
    int choice;

    do
    {
        cout << "\n\n===== LIBRARY MANAGEMENT SYSTEM =====";
        cout << "\n1. Add Book";
        cout << "\n2. Display All Books";
        cout << "\n3. Search Book";
        cout << "\n4. Issue Book";
        cout << "\n5. Return Book";
        cout << "\n6. Display Issued Books";
        cout << "\n7. Exit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                b.addBook();
                break;

            case 2:
                b.displayBooks();
                break;

            case 3:
                b.searchBook();
                break;

            case 4:
                b.issueBook();
                break;

            case 5:
                b.returnBook();
                break;

            case 6:
                b.displayIssuedBooks();
                break;

            case 7:
                cout << "\nThank you for using the library!";
                break;

            default:
                cout << "\nInvalid Choice!";
        }

    } while (choice != 7);

    return 0;
}
