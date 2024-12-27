#include "logindialog.h"
#include "ui_logindialog.h"
#include "databasemanager.h"
#include "registerdialog.h"
#include <QMessageBox>
#include <QtSql/QSqlQuery>
#include <QVariant>


// LoginDialog class for the login screen.
// Login Screen will login and the navigating the register screen.
LoginDialog::LoginDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LoginDialog)
{
    ui->setupUi(this);

    // Database connection.
    DatabaseManager::instance().connectToDatabase("library.db");
}

LoginDialog::~LoginDialog()
{
    delete ui;
}

void LoginDialog::on_loginButton_clicked()
{
    // Take the username and password.
    QString username = ui->usernameLineEdit->text();
    QString password = ui->passwordLineEdit->text();

    // Check the database  connection.
    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        QMessageBox::critical(this, "Error", "Database not open");
        return;
    }

    QSqlQuery query(db);
    query.prepare("SELECT id, userType FROM users WHERE username = :username AND password = :password");
    query.bindValue(":username", username);
    query.bindValue(":password", password);

    if (!query.exec()) {
        QMessageBox::critical(this, "Error", "Query failed: " + query.lastError().text());
        return;
    }
    //Take the userid and user type for the main screen.
    if (query.next()) {
        int userId = query.value("id").toInt();
        int userType = query.value("userType").toInt();
        emit loginSuccessful(userId, userType);
        accept();
    } else {
        QMessageBox::warning(this, "Login Failed", "Invalid username or password.");
    }
}

void LoginDialog::on_registerButton_clicked()
{
    // Open the register page
    RegisterDialog regDialog(this);
    if (regDialog.exec() == QDialog::Accepted) {

    }
}
