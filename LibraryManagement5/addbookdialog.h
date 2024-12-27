#ifndef ADDBOOKDIALOG_H
#define ADDBOOKDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>

// AddBookDialog class for the librarian user.
// AddBookDialog class ensure the adding new book for the database.
class AddBookDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddBookDialog(QWidget *parent = nullptr);
    ~AddBookDialog();

private slots:
    void onAddButtonClicked();
    void onCancelButtonClicked();

private:
    QLineEdit *titleLineEdit;
    QLineEdit *authorLineEdit;
    QLineEdit *categoryLineEdit;
    QCheckBox *availableCheckBox;
    QPushButton *addButton;
    QPushButton *cancelButton;

    void setupUi();
};

#endif // ADDBOOKDIALOG_H
