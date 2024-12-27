#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "databasemanager.h"
#include "addbookdialog.h"
#include <QMessageBox>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlError>
#include <QVariant>
#include <QDateTime>
#include <QDebug>

// MainWindow is a home window.
// Librarian and the member's main window will be different.
// Librarian see the all borrow book requests.
// Member user see the borrow button. Librarian will not.
MainWindow::MainWindow(int userId, int userType, QWidget *parent)
    : QMainWindow(parent),
    currentUserId(userId),
    currentUserType(userType),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // This function will determine the UI for the user type.
    // Librarian and Member have got different main page UI.
    setupUserInterface();
    connect(ui->approveButton, &QPushButton::clicked, this, &MainWindow::on_approveButton_clicked);
    connect(ui->denyButton, &QPushButton::clicked, this, &MainWindow::on_denyButton_clicked);

    // This function load the book categories.
    loadCategories();

    // This function load the book list from the library.db
    loadBooks();
}
MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setCurrentUser(const User &user)
{
    m_currentUser = user;
    // Current user took the user's data for the user type.
}

void MainWindow::on_actionLogout_triggered()
{
    // This will close the screen.
    close();
}

// Search button search the book in the database.
void MainWindow::on_searchButton_clicked()
{
    QString searchText = ui->searchLineEdit->text();
    if (searchText.isEmpty()) {
        loadBooks();
        return;
    }

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        QMessageBox::critical(this, "Error", "Database not open");
        return;
    }

    QSqlQuery query(db);

    query.prepare("SELECT * FROM books WHERE title LIKE :search OR author LIKE :search");
    query.bindValue(":search", "%" + searchText + "%");

    if (!query.exec()) {
        QMessageBox::critical(this, "Error", query.lastError().text());
        return;
    }

    ui->booksListWidget->clear();
    while (query.next()) {
        QString bookLine = QString("%1 by %2 [%3] - %4")
        .arg(query.value("title").toString())
            .arg(query.value("author").toString())
            .arg(query.value("category").toString())
            .arg(query.value("available").toInt() == 1 ? "Available" : "Not Available");
        ui->booksListWidget->addItem(bookLine);
    }
}


// This function ensure the categorized the book.
// In this project have 5 categories.
void MainWindow::on_categoryButton_clicked()
{

    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    QString category = btn->text();
    loadBooks(category);
}

// This categories are 5.
void MainWindow::loadCategories()
{

    ui->categoriesLayout->setSpacing(10);

    QStringList categories = {"Adventure", "Science Fiction", "Romance", "Fantasy", "History"};
    for (const QString &cat : categories) {
        QPushButton *btn = new QPushButton(cat, this);
        btn->setFixedSize(120, 40);
        connect(btn, &QPushButton::clicked, this, &MainWindow::on_categoryButton_clicked);
        ui->categoriesLayout->addWidget(btn);
    }
}

// Take the book list and display on the main screen.
void MainWindow::loadBooks(const QString &category)
{
    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        QMessageBox::critical(this, "Error", "Database not open");
        return;
    }

    QSqlQuery query(db);
    QString queryString = "SELECT * FROM books";
    if (!category.isEmpty()) {
        queryString += " WHERE category = :category";
    }
    query.prepare(queryString);
    if (!category.isEmpty()) {
        query.bindValue(":category", category);
    }

    if (!query.exec()) {
        QMessageBox::critical(this, "Error", query.lastError().text());
        return;
    }

    ui->booksListWidget->clear();
    bookIdMap.clear(); // Haritayı temizle

    while (query.next()) {
        int bookId = query.value("id").toInt(); // Book ID string to int.
        QString bookTitle = query.value("title").toString();
        QString bookAuthor = query.value("author").toString();
        QString bookCategory = query.value("category").toString();
        bool available = query.value("available").toInt() == 1;

        // Book list's details.
        QString bookLine = QString("%1 by %2 [%3] - %4")
                               .arg(bookTitle)
                               .arg(bookAuthor)
                               .arg(bookCategory)
                               .arg(available ? "Available" : "Not Available");

        // Add the list the proper book
        ui->booksListWidget->addItem(bookLine);

        // Haritaya ekle
        bookIdMap.insert(bookLine, bookId);
    }
}




int MainWindow::getSelectedBookId() {
    QListWidgetItem *selectedItem = ui->booksListWidget->currentItem();
    if (!selectedItem) {
        return -1; // Not selected = -1
    }

    QString bookText = selectedItem->text();
    if (bookIdMap.contains(bookText)) {
        return bookIdMap.value(bookText); // Return the selected book ID.
    }

    return -1; // Not proper selected book.
}





void MainWindow::on_borrowButton_clicked() {
    // Find the selected book ID.
    int bookId = getSelectedBookId();
    qDebug() << "Selected Book ID:" << bookId;

    if (bookId == -1) {
        QMessageBox::warning(this, "Error", "Please select a book to borrow.");
        return;
    }

    // Check the book availible or not.
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("SELECT available FROM books WHERE id = :bookId");
    query.bindValue(":bookId", bookId);

    if (!query.exec() || !query.next()) {
        QMessageBox::warning(this, "Error", "Failed to fetch book availability.");
        return;
    }

    bool available = query.value("available").toBool();
    if (!available) {
        QMessageBox::warning(this, "Error", "This book is currently not available for borrowing.");
        return;
    }

    // Take the user ID.
    if (currentUserId == -1) {
        QMessageBox::critical(this, "Error", "No user logged in. Cannot borrow books.");
        return;
    }

    // Create a borrow request.
    if (DatabaseManager::instance().createBorrowRequest(bookId, currentUserId)) {
        QMessageBox::information(this, "Success", "Borrow request sent!");
    } else {
        QMessageBox::warning(this, "Error", "Failed to send borrow request.");
    }
}


// The main UI is different for two type of user.
// Librarian and Member have a different UI.
// This function ensure the difference.
void MainWindow::setupUserInterface() {
    if (currentUserType == 1) { // Librarian UI.
        ui->pendingRequestsTable->show();
        ui->approveButton->show();
        ui->denyButton->show();
        ui->borrowButton->hide(); // Borrow button hidden from the librarian.
        ui->addBookButton->show(); // Show the add book button for the librarian user.
        qDebug() << "Librarian Login!";
        loadPendingRequests(); // Show the
    } else {
        ui->pendingRequestsTable->hide();
        ui->approveButton->hide();
        ui->denyButton->hide();
        ui->addBookButton->hide(); // Add book button will hide for the normal user.
        ui->borrowButton->show();
    }
}


void MainWindow::on_approveButton_clicked() {

    // Take the sellect book.
    int currentRow = ui->pendingRequestsTable->currentRow();
    if (currentRow == -1) {
        QMessageBox::warning(this, "Error", "No request selected.");
        return;
    }



    // Take the request id.
    int requestId = ui->pendingRequestsTable->item(currentRow, 0)->text().toInt();
    qDebug() << "Selected Request ID:" << requestId;
    // Accept the borrow.
    if (DatabaseManager::instance().processBorrowRequest(requestId, true, currentUserId)) {
        QMessageBox::information(this, "Success", "Request approved!");
        // Update the sql table for the not availible.
        // Update the borrow request table.
        loadPendingRequests();
    } else {
        QMessageBox::warning(this, "Error", "Failed to approve request.");
    }
}


void MainWindow::on_denyButton_clicked() {
    qDebug() << "Deny button clicked.";
    int currentRow = ui->pendingRequestsTable->currentRow();
    if (currentRow == -1) {
        QMessageBox::warning(this, "Error", "No request selected.");
        return;
    }

    int requestId = ui->pendingRequestsTable->item(currentRow, 0)->text().toInt();
    qDebug() << "Selected Request ID for Deny:" << requestId;

    if (DatabaseManager::instance().processBorrowRequest(requestId, false, currentUserId)) {
        QMessageBox::information(this, "Success", "Request denied!");
        loadPendingRequests(); // Update the
    } else {
        QMessageBox::warning(this, "Error", "Failed to deny request.");
    }
}


void MainWindow::on_addBookButton_clicked() {
    // Check the user librarian or not.
    if (currentUserType != 1) {
        QMessageBox::warning(this, "Error", "Only librarians can add books.");
        return;
    }

    AddBookDialog addBookDialog(this);
    if (addBookDialog.exec() == QDialog::Accepted) {
        loadBooks(); //Load books function update the book table for the new book.
    }
}

void MainWindow::loadPendingRequests() {
    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        QMessageBox::critical(this, "Error", "Database not open");
        qDebug() << "Database is not open!";
        return;
    }
    qDebug() << "Connected to database:" << db.databaseName();

    QSqlQuery query(db);
    query.prepare("SELECT br.id AS requestId, b.title AS bookTitle, u.username AS requester, br.requestDate "
                  "FROM borrowRequests br "
                  "JOIN books b ON br.bookId = b.id "
                  "JOIN users u ON br.userId = u.id "
                  "WHERE br.status = 'Pending'");

    if (!query.exec()) {
        qDebug() << "Query failed:" << query.lastError().text();
        QMessageBox::critical(this, "Error", query.lastError().text());
        return;
    }

    int count = 0;
    ui->pendingRequestsTable->setRowCount(0); // Tabloyu temizle
    while (query.next()) {
        int row = ui->pendingRequestsTable->rowCount();
        ui->pendingRequestsTable->insertRow(row);

        ui->pendingRequestsTable->setItem(row, 0, new QTableWidgetItem(query.value("requestId").toString()));   // Display the borrow request id
        ui->pendingRequestsTable->setItem(row, 1, new QTableWidgetItem(query.value("bookTitle").toString()));  //  Display the book name
        ui->pendingRequestsTable->setItem(row, 2, new QTableWidgetItem(query.value("requester").toString()));  //  Display the user name
        ui->pendingRequestsTable->setItem(row, 3, new QTableWidgetItem(query.value("requestDate").toString())); // Display the timestamp.

        qDebug() << "Row added:"
                 << query.value("requestId").toString()
                 << query.value("bookTitle").toString()
                 << query.value("requester").toString()
                 << query.value("requestDate").toString();

        count++;
    }

    qDebug() << "Total Pending Requests Found:" << count;
    qDebug() << "Rows in table after loading:" << ui->pendingRequestsTable->rowCount();
}

