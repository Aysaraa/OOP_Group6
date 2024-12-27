/********************************************************************************
** Form generated from reading UI file 'addbookdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.8.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADDBOOKDIALOG_H
#define UI_ADDBOOKDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>

QT_BEGIN_NAMESPACE

class Ui_addbookdialog
{
public:
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *addbookdialog)
    {
        if (addbookdialog->objectName().isEmpty())
            addbookdialog->setObjectName("addbookdialog");
        addbookdialog->resize(400, 300);
        buttonBox = new QDialogButtonBox(addbookdialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setGeometry(QRect(30, 240, 341, 32));
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);

        retranslateUi(addbookdialog);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, addbookdialog, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, addbookdialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(addbookdialog);
    } // setupUi

    void retranslateUi(QDialog *addbookdialog)
    {
        addbookdialog->setWindowTitle(QCoreApplication::translate("addbookdialog", "Dialog", nullptr));
    } // retranslateUi

};

namespace Ui {
    class addbookdialog: public Ui_addbookdialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADDBOOKDIALOG_H
