#include <iostream>
#include <string>
#include <mysql.h>

using namespace std;

MYSQL* conn;

bool connectDatabase()
{
conn = mysql_init(NULL);

if (conn == NULL)
{
    cout << "MySQL initialization failed!" << endl;
    return false;
}

string password;

cout << "Enter MySQL password: ";
cin >> password;

if (!mysql_real_connect(conn, "localhost", "root",
    password.c_str(), "library_db", 3306, NULL, 0))
{
    cout << "Connection failed: "
         << mysql_error(conn) << endl;
    return false;
}

cout << "Database connected successfully!" << endl;
return true;
}

void executeQuery(string query)
{
if (mysql_query(conn, query.c_str()))
{
cout << "Error: " << mysql_error(conn) << endl;
}
else
{
cout << "Operation completed successfully!" << endl;
}
}

void showBooks()
{
string query =
"SELECT book_id, title, author, publish_year, quantity FROM books";

if (mysql_query(conn, query.c_str()))
{
    cout << mysql_error(conn) << endl;
    return;
}

MYSQL_RES* result = mysql_store_result(conn);
MYSQL_ROW row;

cout << "\n--- BOOK LIST ---\n";

while ((row = mysql_fetch_row(result)))
{
    cout << "ID: " << row[0]
         << " | Title: " << row[1]
         << " | Author: " << row[2]
         << " | Year: " << row[3]
         << " | Quantity: " << row[4] << endl;
}

mysql_free_result(result);
}

void addBook()
{
string title, author;
int category, year, quantity;

cout << "Enter book title: ";
cin.ignore();
getline(cin, title);

cout << "Enter author: ";
getline(cin, author);

cout << "Enter category ID: ";
cin >> category;

cout << "Enter publish year: ";
cin >> year;

cout << "Enter quantity: ";
cin >> quantity;

string query =
    "INSERT INTO books (title, author, category_id, publish_year, quantity) VALUES ('"
    + title + "','" + author + "',"
    + to_string(category) + ","
    + to_string(year) + ","
    + to_string(quantity) + ")";

executeQuery(query);
}

void updateBook()
{
int id, quantity;

cout << "Enter book ID: ";
cin >> id;

cout << "Enter new quantity: ";
cin >> quantity;

string query =
    "UPDATE books SET quantity = "
    + to_string(quantity)
    + " WHERE book_id = "
    + to_string(id);

executeQuery(query);
}

void deleteBook()
{
int id;

cout << "Enter book ID: ";
cin >> id;

string query =
    "DELETE FROM books WHERE book_id = "
    + to_string(id);

executeQuery(query);
}

void showReaders()
{
string query =
"SELECT * FROM readers";

if (mysql_query(conn, query.c_str()))
{
    cout << mysql_error(conn) << endl;
    return;
}

MYSQL_RES* result = mysql_store_result(conn);
MYSQL_ROW row;

cout << "\n--- READERS LIST ---\n";

while ((row = mysql_fetch_row(result)))
{
    cout << "ID: " << row[0]
         << " | Name: " << row[1]
         << " | Surname: " << row[2]
         << " | Phone: " << row[3] << endl;
}

mysql_free_result(result);
}

void addReader()
{
string name, surname, phone;

cout << "Enter first name: ";
cin.ignore();
getline(cin, name);

cout << "Enter last name: ";
getline(cin, surname);

cout << "Enter phone: ";
getline(cin, phone);

string query =
    "INSERT INTO readers (first_name, last_name, phone) VALUES ('"
    + name + "','" + surname + "','" + phone + "')";

executeQuery(query);
}

void borrowBook()
{
int bookID, readerID;
string date;

cout << "Enter book ID: ";
cin >> bookID;

cout << "Enter reader ID: ";
cin >> readerID;

cout << "Enter borrow date (YYYY-MM-DD): ";
cin >> date;

string query =
    "INSERT INTO borrowings (book_id, reader_id, borrow_date) VALUES ("
    + to_string(bookID) + ","
    + to_string(readerID) + ",'"
    + date + "')";

if (mysql_query(conn, query.c_str()))
{
    cout << "Error: " << mysql_error(conn) << endl;
}
else
{
    string update =
        "UPDATE books SET quantity = quantity - 1 WHERE book_id = "
        + to_string(bookID) + " AND quantity > 0";

    if (mysql_query(conn, update.c_str()))
    {
        cout << mysql_error(conn) << endl;
    }
    else if (mysql_affected_rows(conn) == 0)
    {
        mysql_query(conn,
            ("DELETE FROM borrowings WHERE book_id = "
            + to_string(bookID)
+ " AND reader_id = "
            + to_string(readerID)
            + " AND borrow_date = '" + date
            + "' ORDER BY borrowing_id DESC LIMIT 1").c_str());

        cout << "Book is not available!" << endl;
    }
    else
    {
        cout << "Book borrowed successfully!" << endl;
    }
}
}

void returnBook()
{
int id;

cout << "Enter borrowing ID: ";
cin >> id;

string query =
    "UPDATE borrowings SET status = 'Returned', "
    "return_date = CURDATE() "
    "WHERE borrowing_id = "
    + to_string(id)
    + " AND status = 'Borrowed'";

if (mysql_query(conn, query.c_str()))
{
    cout << mysql_error(conn) << endl;
}
else if (mysql_affected_rows(conn) > 0)
{
    string update =
        "UPDATE books SET quantity = quantity + 1 "
        "WHERE book_id = (SELECT book_id FROM "
        "(SELECT book_id FROM borrowings WHERE borrowing_id = "
        + to_string(id) + ") AS temp)";

    executeQuery(update);
}
else
{
    cout << "Borrowing record not found!" << endl;
}
}

void showBorrowedBooks()
{
string query =
"SELECT borrowings.borrowing_id, books.title, "
"readers.first_name, readers.last_name, "
"borrowings.borrow_date, borrowings.status "
"FROM borrowings "
"JOIN books ON borrowings.book_id = books.book_id "
"JOIN readers ON borrowings.reader_id = readers.reader_id";

if (mysql_query(conn, query.c_str()))
{
    cout << mysql_error(conn) << endl;
    return;
}

MYSQL_RES* result = mysql_store_result(conn);
MYSQL_ROW row;

cout << "\n--- BORROWED BOOKS ---\n";

while ((row = mysql_fetch_row(result)))
{
    cout << "Borrowing ID: " << row[0]
         << " | Book: " << row[1]
         << " | Reader: " << row[2] << " " << row[3]
         << " | Date: " << row[4]
         << " | Status: " << row[5] << endl;
}

mysql_free_result(result);
}

void searchBook()
{
string title;

cout << "Enter book title: ";
cin.ignore();
getline(cin, title);

string query =
    "SELECT * FROM books WHERE title LIKE '%"
    + title + "%'";

if (mysql_query(conn, query.c_str()))
{
    cout << mysql_error(conn) << endl;
    return;
}

MYSQL_RES* result = mysql_store_result(conn);
MYSQL_ROW row;

while ((row = mysql_fetch_row(result)))
{
    cout << "ID: " << row[0]
         << " | Title: " << row[1]
         << " | Author: " << row[2]
         << " | Quantity: " << row[5] << endl;
}

mysql_free_result(result);
}

int main()
{
if (!connectDatabase())
{
return 1;
}

int choice;

do
{
    cout << "\n===== LIBRARY MANAGEMENT =====\n";
    cout << "1. Show books\n";
    cout << "2. Add book\n";
    cout << "3. Update book\n";
    cout << "4. Delete book\n";
    cout << "5. Show readers\n";
    cout << "6. Add reader\n";
    cout << "7. Borrow book\n";
    cout << "8. Return book\n";
    cout << "9. Show borrowed books\n";
    cout << "10. Search book\n";
    cout << "0. Exit\n";

    cout << "Enter your choice: ";
    cin >> choice;

    switch (choice)
    {
    case 1:
        showBooks();
        break;

    case 2:
        addBook();
        break;

    case 3:
        updateBook();
        break;

    case 4:
        deleteBook();
        break;

    case 5:
        showReaders();
        break;

    case 6:
        addReader();
        break;

    case 7:
        borrowBook();
        break;

    case 8:
        returnBook();
        break;

    case 9:
        showBorrowedBooks();
        break;

    case 10:
        searchBook();
        break;

    case 0:
        cout << "Goodbye!" << endl;
        break;

    default:
        cout << "Invalid choice!" << endl;
    }

} while (choice != 0);

mysql_close(conn);

return 0;
}
