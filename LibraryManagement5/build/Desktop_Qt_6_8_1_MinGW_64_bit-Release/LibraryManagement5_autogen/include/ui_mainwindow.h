/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLineEdit *searchLineEdit;
    QPushButton *searchButton;
    QSpacerItem *horizontalSpacer;
    QHBoxLayout *mainLayout;
    QVBoxLayout *leftLayout;
    QScrollArea *bookListScrollArea;
    QWidget *scrollAreaWidgetContents;
    QVBoxLayout *bookListLayout;
    QFrame *bookListFrame;
    QVBoxLayout *bookFrameLayout;
    QListWidget *booksListWidget;
    QPushButton *borrowButton;
    QWidget *categoriesContainer;
    QVBoxLayout *categoriesLayout;
    QVBoxLayout *rightLayout;
    QTableWidget *pendingRequestsTable;
    QHBoxLayout *adminButtonsLayout;
    QPushButton *approveButton;
    QPushButton *denyButton;
    QPushButton *addBookButton;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1000, 700);
        MainWindow->setStyleSheet(QString::fromUtf8("\n"
"    QMainWindow {\n"
"      background: qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:1, stop:0 #6a11cb, stop:1 #2575fc);\n"
"    }\n"
"    QWidget#centralwidget {\n"
"      background: transparent;\n"
"    }\n"
"    QScrollArea {\n"
"      background: transparent;\n"
"    }\n"
"    QScrollArea > QWidget > QWidget {\n"
"      background: transparent;\n"
"    }\n"
"   "));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        searchLineEdit = new QLineEdit(centralwidget);
        searchLineEdit->setObjectName("searchLineEdit");
        searchLineEdit->setMinimumSize(QSize(200, 30));

        horizontalLayout->addWidget(searchLineEdit);

        searchButton = new QPushButton(centralwidget);
        searchButton->setObjectName("searchButton");
        searchButton->setMinimumSize(QSize(80, 30));

        horizontalLayout->addWidget(searchButton);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);


        verticalLayout->addLayout(horizontalLayout);

        mainLayout = new QHBoxLayout();
        mainLayout->setObjectName("mainLayout");
        leftLayout = new QVBoxLayout();
        leftLayout->setObjectName("leftLayout");
        bookListScrollArea = new QScrollArea(centralwidget);
        bookListScrollArea->setObjectName("bookListScrollArea");
        bookListScrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        bookListLayout = new QVBoxLayout(scrollAreaWidgetContents);
        bookListLayout->setObjectName("bookListLayout");
        bookListFrame = new QFrame(scrollAreaWidgetContents);
        bookListFrame->setObjectName("bookListFrame");
        bookListFrame->setFrameShape(QFrame::NoFrame);
        bookListFrame->setFrameShadow(QFrame::Raised);
        bookFrameLayout = new QVBoxLayout(bookListFrame);
        bookFrameLayout->setObjectName("bookFrameLayout");
        booksListWidget = new QListWidget(bookListFrame);
        booksListWidget->setObjectName("booksListWidget");
        booksListWidget->setStyleSheet(QString::fromUtf8("\n"
"                   QListWidget {\n"
"                    background-color: rgba(245, 245, 245, 180);\n"
"                    border: none;\n"
"                    border-radius: 8px;\n"
"                   }\n"
"                   QListWidget::item {\n"
"                    background-color: rgba(255, 255, 255, 200);\n"
"                    border-radius: 8px;\n"
"                    margin: 5px;\n"
"                    padding: 10px;\n"
"                   }\n"
"                   QListWidget::item:selected {\n"
"                    background-color: #e3f2fd;\n"
"                    color: #1976d2;\n"
"                   }\n"
"                  "));
        booksListWidget->setSpacing(8);

        bookFrameLayout->addWidget(booksListWidget);


        bookListLayout->addWidget(bookListFrame);

        bookListScrollArea->setWidget(scrollAreaWidgetContents);

        leftLayout->addWidget(bookListScrollArea);

        borrowButton = new QPushButton(centralwidget);
        borrowButton->setObjectName("borrowButton");
        borrowButton->setMinimumSize(QSize(100, 30));

        leftLayout->addWidget(borrowButton);

        categoriesContainer = new QWidget(centralwidget);
        categoriesContainer->setObjectName("categoriesContainer");
        categoriesLayout = new QVBoxLayout(categoriesContainer);
        categoriesLayout->setObjectName("categoriesLayout");
        categoriesLayout->setContentsMargins(0, 0, 0, 0);

        leftLayout->addWidget(categoriesContainer);


        mainLayout->addLayout(leftLayout);

        rightLayout = new QVBoxLayout();
        rightLayout->setObjectName("rightLayout");
        pendingRequestsTable = new QTableWidget(centralwidget);
        if (pendingRequestsTable->columnCount() < 4)
            pendingRequestsTable->setColumnCount(4);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        pendingRequestsTable->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        pendingRequestsTable->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        pendingRequestsTable->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        pendingRequestsTable->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        pendingRequestsTable->setObjectName("pendingRequestsTable");
        pendingRequestsTable->setStyleSheet(QString::fromUtf8("\n"
"            QTableWidget {\n"
"              background-color: rgba(255, 255, 255, 180);\n"
"              border-radius: 8px;\n"
"            }\n"
"           "));
        pendingRequestsTable->setColumnCount(4);
        pendingRequestsTable->horizontalHeader()->setDefaultSectionSize(120);

        rightLayout->addWidget(pendingRequestsTable);

        adminButtonsLayout = new QHBoxLayout();
        adminButtonsLayout->setObjectName("adminButtonsLayout");
        approveButton = new QPushButton(centralwidget);
        approveButton->setObjectName("approveButton");

        adminButtonsLayout->addWidget(approveButton);

        denyButton = new QPushButton(centralwidget);
        denyButton->setObjectName("denyButton");

        adminButtonsLayout->addWidget(denyButton);

        addBookButton = new QPushButton(centralwidget);
        addBookButton->setObjectName("addBookButton");

        adminButtonsLayout->addWidget(addBookButton);


        rightLayout->addLayout(adminButtonsLayout);


        mainLayout->addLayout(rightLayout);


        verticalLayout->addLayout(mainLayout);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1000, 21));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Library Management", nullptr));
        searchLineEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "Search for a book...", nullptr));
        searchButton->setText(QCoreApplication::translate("MainWindow", "Search", nullptr));
        borrowButton->setText(QCoreApplication::translate("MainWindow", "Borrow", nullptr));
        QTableWidgetItem *___qtablewidgetitem = pendingRequestsTable->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("MainWindow", "Request ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = pendingRequestsTable->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("MainWindow", "Book ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = pendingRequestsTable->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("MainWindow", "User ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = pendingRequestsTable->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("MainWindow", "Request Date", nullptr));
        approveButton->setText(QCoreApplication::translate("MainWindow", "Approve", nullptr));
        denyButton->setText(QCoreApplication::translate("MainWindow", "Deny", nullptr));
        addBookButton->setText(QCoreApplication::translate("MainWindow", "Add Book", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
