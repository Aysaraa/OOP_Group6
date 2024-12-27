/********************************************************************************
** Form generated from reading UI file 'registerdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.8.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REGISTERDIALOG_H
#define UI_REGISTERDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_RegisterDialog
{
public:
    QLineEdit *usernameLineEdit;
    QLineEdit *passwordLineEdit;
    QLineEdit *fullnameLineEdit;
    QLineEdit *emailLineEdit;
    QCheckBox *librarianCheckBox;
    QPushButton *registerPushButton;

    void setupUi(QDialog *RegisterDialog)
    {
        if (RegisterDialog->objectName().isEmpty())
            RegisterDialog->setObjectName("RegisterDialog");
        RegisterDialog->resize(360, 300);
        usernameLineEdit = new QLineEdit(RegisterDialog);
        usernameLineEdit->setObjectName("usernameLineEdit");
        usernameLineEdit->setGeometry(QRect(100, 30, 171, 25));
        passwordLineEdit = new QLineEdit(RegisterDialog);
        passwordLineEdit->setObjectName("passwordLineEdit");
        passwordLineEdit->setGeometry(QRect(100, 70, 171, 25));
        passwordLineEdit->setEchoMode(QLineEdit::Password);
        fullnameLineEdit = new QLineEdit(RegisterDialog);
        fullnameLineEdit->setObjectName("fullnameLineEdit");
        fullnameLineEdit->setGeometry(QRect(100, 110, 171, 25));
        emailLineEdit = new QLineEdit(RegisterDialog);
        emailLineEdit->setObjectName("emailLineEdit");
        emailLineEdit->setGeometry(QRect(100, 150, 171, 25));
        librarianCheckBox = new QCheckBox(RegisterDialog);
        librarianCheckBox->setObjectName("librarianCheckBox");
        librarianCheckBox->setGeometry(QRect(100, 190, 161, 20));
        registerPushButton = new QPushButton(RegisterDialog);
        registerPushButton->setObjectName("registerPushButton");
        registerPushButton->setGeometry(QRect(140, 230, 80, 25));

        retranslateUi(RegisterDialog);

        QMetaObject::connectSlotsByName(RegisterDialog);
    } // setupUi

    void retranslateUi(QDialog *RegisterDialog)
    {
        RegisterDialog->setWindowTitle(QCoreApplication::translate("RegisterDialog", "Register", nullptr));
        usernameLineEdit->setPlaceholderText(QCoreApplication::translate("RegisterDialog", "Username", nullptr));
        passwordLineEdit->setPlaceholderText(QCoreApplication::translate("RegisterDialog", "Password", nullptr));
        fullnameLineEdit->setPlaceholderText(QCoreApplication::translate("RegisterDialog", "Full Name", nullptr));
        emailLineEdit->setPlaceholderText(QCoreApplication::translate("RegisterDialog", "Email", nullptr));
        librarianCheckBox->setText(QCoreApplication::translate("RegisterDialog", "Register as Librarian", nullptr));
        registerPushButton->setText(QCoreApplication::translate("RegisterDialog", "Register", nullptr));
    } // retranslateUi

};

namespace Ui {
    class RegisterDialog: public Ui_RegisterDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REGISTERDIALOG_H
