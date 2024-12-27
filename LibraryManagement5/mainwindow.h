#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "user.h"
#include <QMap>
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE


// MainWindow Class ensure the Main Home Screen.
// Main Screen will be different for the different user type's.
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(int userId, int userType, QWidget *parent = nullptr);
    ~MainWindow();

    void setCurrentUser(const User &user);

private slots:
    void on_actionLogout_triggered();
    void on_searchButton_clicked();
    void on_borrowButton_clicked();

    void on_categoryButton_clicked();
    void on_addBookButton_clicked();
private:
    Ui::MainWindow *ui;
    User m_currentUser;
    QMap<QString, int> bookIdMap;
    int currentUserId;
    int currentUserType;

    void on_approveButton_clicked();
    void loadPendingRequests();
    void loadCategories();
    void setupUserInterface();
    int getSelectedBookId();
    void on_denyButton_clicked();
    void loadBooks(const QString &category = QString());

};

#endif // MAINWINDOW_H
