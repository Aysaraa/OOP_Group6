#include "registerdialog.h"
#include "databasemanager.h"
#include "ui_registerdialog.h"
#include "databasemanager.h"
#include <QMessageBox>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlError>


// Register Dialog class for the Register UI screen.
// Member and User registration will ensure in this class.
RegisterDialog::RegisterDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::RegisterDialog)
{
    ui->setupUi(this);
}

RegisterDialog::~RegisterDialog()
{
    delete ui;
}
// Register Button ensure the registration function.
// Take the user information and add into library.db users table.
void RegisterDialog::on_registerPushButton_clicked()
{
    DatabaseManager::instance().checkDatabaseConnection();
    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        QMessageBox::critical(this, "Error", "Database not open.");
        return;
    }


    QString username = ui->usernameLineEdit->text();
    QString password = ui->passwordLineEdit->text();
    QString fullname = ui->fullnameLineEdit->text();
    QString email    = ui->emailLineEdit->text();
    bool isLibrarian = ui->librarianCheckBox->isChecked();
    int userType = isLibrarian ? 1 : 0;

    QSqlQuery query(db);
    query.prepare(
        "INSERT INTO users (username, password, fullname, email, userType) "
        "VALUES (:username, :password, :fullname, :email, :userType)"
        );
    query.bindValue(":username", username);
    query.bindValue(":password", password);
    query.bindValue(":fullname", fullname);
    query.bindValue(":email", email);
    query.bindValue(":userType", userType);

    if (!query.exec()) {
        qDebug() << "SQL Error:" << query.lastError().text();
        QMessageBox::critical(this, "Error", "Registration failed: " + query.lastError().text());
        return;
    }

    QMessageBox::information(this, "Success", "Registration successful!");
    accept();
}


