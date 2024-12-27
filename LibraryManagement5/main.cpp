#include "mainwindow.h"
#include "logindialog.h"
#include "databasemanager.h"

#include <QApplication>
#include <QtSql/QSqlDatabase>
#include <QDir>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);


    //***Database Connection Part***
    // Dynamic Path way
    // The database's(library.db) actual location: C:\\Users\\gue\\Documents\\LibraryManagement5\\library.db
    QString appDir = QCoreApplication::applicationDirPath();
    QString dbPath = QDir::cleanPath(appDir + "/../../library.db");
    // Connect to database

    // If any mistake change the actual location:
    // library.db will exist in the root file.
    // connectToDatabase("C:\\Users\\gue\\Documents\\LibraryManagement5\\library.db")
    if (!DatabaseManager::instance().connectToDatabase(dbPath)) {
        qDebug() << "ERROR: to connect to the database. ";
        return -1; // If the database connection failed the app will close.
    }
    //qDebug() << "Working directory:" << QDir::currentPath();

    // Check the database connection
    DatabaseManager::instance().checkDatabaseConnection();

    // Login UI will come.
    LoginDialog loginDialog;

    int userId = -1; // User ID initialize.
    // User Type ensure the user mode
    // User Type: 0 = Normal User
    // User Type: 1 = Librarian User
    int userType = -1; // Kullanıcı türü (0: Normal User, 1: Librarian)

    // Take the user id and user type by the login dialog.
    QObject::connect(&loginDialog, &LoginDialog::loginSuccessful, [&](int id, int type) {
        userId = id;
        userType = type;
    });

    if (loginDialog.exec() == QDialog::Accepted) {
        // MainWindow (Main UI) will start with the user information.
        MainWindow w(userId, userType);
        w.show();
        return a.exec();
    }

    // If any error exist the window will close.
    return 0;
}
