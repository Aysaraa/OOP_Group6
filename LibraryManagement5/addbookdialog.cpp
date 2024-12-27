#include "addbookdialog.h"
#include "databasemanager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>


// Add book class ensure the adding new book into library.db.
// Adding book function is just for Librarian user.
AddBookDialog::AddBookDialog(QWidget *parent)
    : QDialog(parent),
    titleLineEdit(new QLineEdit(this)),
    authorLineEdit(new QLineEdit(this)),
    categoryLineEdit(new QLineEdit(this)),
    availableCheckBox(new QCheckBox("Available", this)),
    addButton(new QPushButton("Add", this)),
    cancelButton(new QPushButton("Cancel", this))
{
    setupUi();

    connect(addButton, &QPushButton::clicked, this, &AddBookDialog::onAddButtonClicked);
    connect(cancelButton, &QPushButton::clicked, this, &AddBookDialog::onCancelButtonClicked);
}

AddBookDialog::~AddBookDialog() {}

void AddBookDialog::setupUi()
{
    setWindowTitle("Add New Book");
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    titleLineEdit->setPlaceholderText("Enter book title");
    authorLineEdit->setPlaceholderText("Enter author name");
    categoryLineEdit->setPlaceholderText("Enter category");

    mainLayout->addWidget(titleLineEdit);
    mainLayout->addWidget(authorLineEdit);
    mainLayout->addWidget(categoryLineEdit);
    mainLayout->addWidget(availableCheckBox);

    QHBoxLayout *buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(cancelButton);
    mainLayout->addLayout(buttonLayout);
}

void AddBookDialog::onAddButtonClicked()
{
    QString title = titleLineEdit->text();
    QString author = authorLineEdit->text();
    QString category = categoryLineEdit->text();
    bool available = availableCheckBox->isChecked();

    if (title.isEmpty() || author.isEmpty() || category.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please fill in all the fields.");
        return;
    }

    if (DatabaseManager::instance().addBook(title, author, category, available)) {
        QMessageBox::information(this, "Success", "Book added successfully!");
        accept(); // Dialog menu close
    } else {
        QMessageBox::critical(this, "Database Error", "Failed to add the book.");
    }
}

void AddBookDialog::onCancelButtonClicked()
{
    reject(); // Dialog menu will close.
}
