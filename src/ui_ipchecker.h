/********************************************************************************
** Form generated from reading UI file 'ipchecker.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_IPCHECKER_H
#define UI_IPCHECKER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ipchecker
{
public:

    void setupUi(QWidget *ipchecker)
    {
        if (ipchecker->objectName().isEmpty())
            ipchecker->setObjectName(QString::fromUtf8("ipchecker"));
        ipchecker->resize(400, 300);

        retranslateUi(ipchecker);

        QMetaObject::connectSlotsByName(ipchecker);
    } // setupUi

    void retranslateUi(QWidget *ipchecker)
    {
        ipchecker->setWindowTitle(QCoreApplication::translate("ipchecker", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ipchecker: public Ui_ipchecker {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_IPCHECKER_H
