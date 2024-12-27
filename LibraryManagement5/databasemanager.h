#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlError>



#include <QDebug>


// DatabaseManager class encapsulation for the database process.
// User list. Add a new book. List all book. Borrow Requests. All things stored into library.db.
// Library.db  created by SQLite3
class DatabaseManager : public QObject
{
    Q_OBJECT
public:
    static DatabaseManager& instance();
    bool connectToDatabase(const QString &path);
    void checkDatabaseConnection();
    void addSampleBooks();
    bool addBook(const QString &title, const QString &author, const QString &category, bool available);
    bool createBorrowRequest(int bookId, int userId);
    bool processBorrowRequest(int requestId, bool approve, int librarianId);
    QList<QVariantMap> getPendingBorrowRequests();

    QSqlDatabase database() const { return m_db; }

private:
    explicit DatabaseManager(QObject *parent = nullptr);
    QSqlDatabase m_db;
};

#endif // DATABASEMANAGER_H
