/********************************************************************************
** Form generated from reading UI file 'logindialog.ui'
**
** Created by: Qt User Interface Compiler version 6.8.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGINDIALOG_H
#define UI_LOGINDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_LoginDialog
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *logoTextLayout;
    QLabel *logoLabel;
    QLabel *logoTextLabel;
    QLabel *titleLabel;
    QLabel *loginLabel;
    QLineEdit *usernameLineEdit;
    QLineEdit *passwordLineEdit;
    QCheckBox *adminLoginCheckBox;
    QPushButton *loginButton;
    QPushButton *registerButton;

    void setupUi(QDialog *LoginDialog)
    {
        if (LoginDialog->objectName().isEmpty())
            LoginDialog->setObjectName("LoginDialog");
        LoginDialog->resize(400, 500);
        verticalLayout = new QVBoxLayout(LoginDialog);
        verticalLayout->setObjectName("verticalLayout");
        logoTextLayout = new QHBoxLayout();
        logoTextLayout->setObjectName("logoTextLayout");
        logoLabel = new QLabel(LoginDialog);
        logoLabel->setObjectName("logoLabel");
        logoLabel->setPixmap(QPixmap(QString::fromUtf8("C:/Users/gue/Documents/LibraryManagement5/aybu.PNG")));
        logoLabel->setAlignment(Qt::AlignCenter);
        logoLabel->setScaledContents(true);
        logoLabel->setMinimumSize(QSize(150, 150));
        logoLabel->setMaximumSize(QSize(200, 200));

        logoTextLayout->addWidget(logoLabel);

        logoTextLabel = new QLabel(LoginDialog);
        logoTextLabel->setObjectName("logoTextLabel");
        logoTextLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);

        logoTextLayout->addWidget(logoTextLabel);


        verticalLayout->addLayout(logoTextLayout);

        titleLabel = new QLabel(LoginDialog);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(titleLabel);

        loginLabel = new QLabel(LoginDialog);
        loginLabel->setObjectName("loginLabel");
        loginLabel->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(loginLabel);

        usernameLineEdit = new QLineEdit(LoginDialog);
        usernameLineEdit->setObjectName("usernameLineEdit");

        verticalLayout->addWidget(usernameLineEdit);

        passwordLineEdit = new QLineEdit(LoginDialog);
        passwordLineEdit->setObjectName("passwordLineEdit");
        passwordLineEdit->setEchoMode(QLineEdit::Password);

        verticalLayout->addWidget(passwordLineEdit);

        adminLoginCheckBox = new QCheckBox(LoginDialog);
        adminLoginCheckBox->setObjectName("adminLoginCheckBox");

        verticalLayout->addWidget(adminLoginCheckBox);

        loginButton = new QPushButton(LoginDialog);
        loginButton->setObjectName("loginButton");

        verticalLayout->addWidget(loginButton);

        registerButton = new QPushButton(LoginDialog);
        registerButton->setObjectName("registerButton");

        verticalLayout->addWidget(registerButton);


        retranslateUi(LoginDialog);

        QMetaObject::connectSlotsByName(LoginDialog);
    } // setupUi

    void retranslateUi(QDialog *LoginDialog)
    {
        LoginDialog->setWindowTitle(QCoreApplication::translate("LoginDialog", "Login", nullptr));
        LoginDialog->setStyleSheet(QCoreApplication::translate("LoginDialog", "\n"
"    background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:1, stop:0 #6a11cb, stop:1 #2575fc);\n"
"    color: white;\n"
"   ", nullptr));
        logoLabel->setStyleSheet(QCoreApplication::translate("LoginDialog", "background: transparent;", nullptr));
        logoTextLabel->setText(QCoreApplication::translate("LoginDialog", "AYBU Library Management", nullptr));
        logoTextLabel->setStyleSheet(QCoreApplication::translate("LoginDialog", "font-size: 16px; font-weight: bold; margin-left: 10px; background: transparent;", nullptr));
        titleLabel->setText(QCoreApplication::translate("LoginDialog", "Library Management System", nullptr));
        titleLabel->setStyleSheet(QCoreApplication::translate("LoginDialog", "font-size: 18px; font-weight: bold;", nullptr));
        loginLabel->setText(QCoreApplication::translate("LoginDialog", "Login", nullptr));
        loginLabel->setStyleSheet(QCoreApplication::translate("LoginDialog", "font-size: 16px;", nullptr));
        usernameLineEdit->setPlaceholderText(QCoreApplication::translate("LoginDialog", "User Name", nullptr));
        usernameLineEdit->setStyleSheet(QCoreApplication::translate("LoginDialog", "padding: 5px; border-radius: 5px; background: white; color: black;", nullptr));
        passwordLineEdit->setPlaceholderText(QCoreApplication::translate("LoginDialog", "Password", nullptr));
        passwordLineEdit->setStyleSheet(QCoreApplication::translate("LoginDialog", "padding: 5px; border-radius: 5px; background: white; color: black;", nullptr));
        adminLoginCheckBox->setText(QCoreApplication::translate("LoginDialog", "Admin Login", nullptr));
        loginButton->setText(QCoreApplication::translate("LoginDialog", "Login!", nullptr));
        loginButton->setStyleSheet(QCoreApplication::translate("LoginDialog", "padding: 10px; border-radius: 5px; background: #0078d7; color: white; font-weight: bold;", nullptr));
        registerButton->setText(QCoreApplication::translate("LoginDialog", "Register", nullptr));
        registerButton->setStyleSheet(QCoreApplication::translate("LoginDialog", "padding: 10px; border-radius: 5px; background: #28a745; color: white; font-weight: bold;", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LoginDialog: public Ui_LoginDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGINDIALOG_H
