#include "databasemanager.h"
#include <QtCore/qdatetime.h>

DatabaseManager::DatabaseManager(QObject *parent)
    : QObject(parent)
{
}

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager instance;
    return instance;
}

bool DatabaseManager::connectToDatabase(const QString &path)
{
    if (QSqlDatabase::contains("library_connection")) {
        m_db = QSqlDatabase::database("library_connection");
    } else {
        m_db = QSqlDatabase::addDatabase("QSQLITE", "library_connection");
        m_db.setDatabaseName(path);
    }

    if (!m_db.open()) {
        qDebug() << "Error to connect to database:" << m_db.lastError().text();
        return false;
    }

    qDebug() << "Database connected successfully.";
    return true;
}


void DatabaseManager::checkDatabaseConnection()
{
    // Check the database connection
    if (!m_db.isOpen()) {
        qDebug() << "Database is not open!";
        return;
    }

    // Print the database file's path because of debug for MacOS and Windows.
    qDebug() << "Connected to database file:" << m_db.databaseName();

    // Check the all tables
    QSqlQuery query(m_db);
    if (!query.exec("SELECT name FROM sqlite_master WHERE type='table';")) {
        qDebug() << "Failed to fetch tables:" << query.lastError().text();
        return;
    }

    qDebug() << "Existing tables in the database:";
    while (query.next()) {
        qDebug() << "Table:" << query.value(0).toString();
    }

    // Check the users file
    if (!query.exec("SELECT name FROM sqlite_master WHERE type='table' AND name='users';")) {
        qDebug() << "Failed to check 'users' table:" << query.lastError().text();
        return;
    }

    if (query.next()) {
        qDebug() << "'users' table exists.";
    } else {
        qDebug() << "'users' table does not exist.";
    }
}

// This function for member user.
// The member will make borrow request for the availible books.
// createBorrowRequest will create a new entry into database.
// borrowRequest is a table in the library.db
bool DatabaseManager::createBorrowRequest(int bookId, int userId) {
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO borrowRequests (bookId, userId, requestDate, status) "
                  "VALUES (:bookId, :userId, datetime('now'), 'Pending')");
    query.bindValue(":bookId", bookId);
    query.bindValue(":userId", userId);

    if (!query.exec()) {
        qDebug() << "Error:  create borrow request:" << query.lastError().text();
        return false;
    }

    return true;
}






// This function for librarian user.
// This function return the all book borrow requests.
// And then the other function will be display the all requests.
QList<QVariantMap> DatabaseManager::getPendingBorrowRequests() {
    QList<QVariantMap> requests;
    QSqlQuery query(m_db);

    query.prepare("SELECT * FROM borrowRequests WHERE status = 'Pending'");

    if (!query.exec()) {
        qDebug() << "Failed to fetch pending requests:" << query.lastError().text();
        return requests;
    }

    while (query.next()) {
        QVariantMap req;
        req["id"] = query.value("id");
        req["bookId"] = query.value("bookId");
        req["userId"] = query.value("userId");
        req["requestDate"] = query.value("requestDate");
        requests.append(req);
    }

    return requests;
}


// This function ensure the borrow function.
bool DatabaseManager::processBorrowRequest(int requestId, bool approve, int librarianId) {
    QSqlDatabase db = database();
    if (!db.isOpen()) {
        qDebug() << "Database not open.";
        return false;
    }

    QSqlQuery query(db);

    // Take the borrow request information.
    query.prepare("SELECT bookId, userId FROM borrowRequests WHERE id = :requestId AND status = 'Pending'");
    query.bindValue(":requestId", requestId);

    if (!query.exec() || !query.next()) {
        qDebug() << "Error: fetch borrow request details:" << query.lastError().text();
        return false;
    }

    int bookId = query.value("bookId").toInt();
    int userId = query.value("userId").toInt();

    if (approve) {
        // Approve  the borrow request
        QSqlQuery approveQuery(db);
        approveQuery.prepare("UPDATE borrowRequests SET status = 'Approved', approvedBy = :librarianId WHERE id = :requestId");
        approveQuery.bindValue(":librarianId", librarianId);
        approveQuery.bindValue(":requestId", requestId);

        if (!approveQuery.exec()) {
            qDebug() << "Error: to approve borrow request:" << approveQuery.lastError().text();
            return false;
        }

        // IF the borrow is appove the book will be not available status.
        QSqlQuery updateBookQuery(db);
        updateBookQuery.prepare("UPDATE books SET available = 0 WHERE id = :bookId");
        updateBookQuery.bindValue(":bookId", bookId);

        if (!updateBookQuery.exec()) {
            qDebug() << "Failed to update book availability:" << updateBookQuery.lastError().text();
            return false;
        }

        return true;
    } else {
        // Deny the barrow request
        QSqlQuery denyQuery(db);
        denyQuery.prepare("UPDATE borrowRequests SET status = 'Denied', approvedBy = :librarianId WHERE id = :requestId");
        denyQuery.bindValue(":librarianId", librarianId);
        denyQuery.bindValue(":requestId", requestId);

        if (!denyQuery.exec()) {
            qDebug() << "Failed to deny borrow request:" << denyQuery.lastError().text();
            return false;
        }

        return true;
    }
}

// This function for the librarian (admin user)
// Add a new book into library.db
bool DatabaseManager::addBook(const QString &title, const QString &author, const QString &category, bool available)
{
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO books (title, author, category, available) "
                  "VALUES (:title, :author, :category, :available)");
    query.bindValue(":title", title);
    query.bindValue(":author", author);
    query.bindValue(":category", category);
    query.bindValue(":available", available ? 1 : 0);

    if (!query.exec()) {
        qDebug() << "Failed to add book:" << query.lastError().text();
        return false;
    }

    return true;
}


// This function for sample book for adding book to library.db
void DatabaseManager::addSampleBooks() {
    if (!m_db.isOpen()) {
        qDebug() << "Database is not open. Cannot add books.";
        return;
    }

    QSqlQuery query(m_db);

    QList<QList<QString>> books = {
                                   {"Pride and Prejudice", "Jane Austen", "Romance", "1"},
                                   {"Moby-Dick", "Herman Melville", "Adventure", "0"},
                                   {"War and Peace", "Leo Tolstoy", "Historical", "1"},
                                   {"Dune", "Frank Herbert", "Science Fiction", "1"},
                                   {"The Shining", "Stephen King", "Horror", "0"},
                                   {"A Game of Thrones", "George R.R. Martin", "Fantasy", "1"},
                                   {"The Fault in Our Stars", "John Green", "Romance", "1"},
                                   {"The Catch-22", "Joseph Heller", "Satire", "1"},
                                   {"The Outsiders", "S.E. Hinton", "Young Adult", "0"},
                                   {"A Tale of Two Cities", "Charles Dickens", "Classic", "1"},
                                   {"Little Women", "Louisa May Alcott", "Classic", "1"}
    };

    for (const auto &book : books) {
        query.prepare(
            "INSERT INTO books (title, author, category, available) "
            "VALUES (:title, :author, :category, :available)"
            );

        query.bindValue(":title", book[0]);
        query.bindValue(":author", book[1]);
        query.bindValue(":category", book[2]);
        query.bindValue(":available", book[3].toInt());

        if (!query.exec()) {
            qDebug() << "Error to add book:" << book[0] << "-" << query.lastError().text();
        } else {
            qDebug() << "Added book:" << book[0];
        }
    }
}
