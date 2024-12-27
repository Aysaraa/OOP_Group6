#ifndef REGISTERDIALOG_H
#define REGISTERDIALOG_H

#include <QDialog>


// RegisterDialog class for the Register Screen.
namespace Ui {
class RegisterDialog;
}

class RegisterDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RegisterDialog(QWidget *parent = nullptr);
    ~RegisterDialog();

signals:
    void registrationSuccessful();

private slots:
    void on_registerPushButton_clicked();

private:
    Ui::RegisterDialog *ui;
};

#endif // REGISTERDIALOG_H
