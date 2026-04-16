/********************************************************************************
** Form generated from reading UI file 'accountpreferences.ui'
**
** Created by: Qt User Interface Compiler version 5.15.13
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ACCOUNTPREFERENCES_H
#define UI_ACCOUNTPREFERENCES_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_AccountPreferences
{
public:
    QGridLayout *gridLayout_2;
    QLabel *label_6;
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_5;
    QSpinBox *registrationPeriod;
    QVBoxLayout *verticalLayout;
    QCheckBox *enableRegistration;
    QCheckBox *publishPresence;
    QCheckBox *enableAVPF;
    QDialogButtonBox *buttonBox;
    QHBoxLayout *serverLayout;
    QLabel *label;
    QLineEdit *server;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_3;
    QLineEdit *identity;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_4;
    QComboBox *transport;
    QHBoxLayout *horizontalLayout;
    QLabel *label_2;
    QLineEdit *route;
    QSpacerItem *verticalSpacer;

    void setupUi(QDialog *AccountPreferences)
    {
        if (AccountPreferences->objectName().isEmpty())
            AccountPreferences->setObjectName(QString::fromUtf8("AccountPreferences"));
        AccountPreferences->setWindowModality(Qt::WindowModal);
        AccountPreferences->resize(448, 377);
        gridLayout_2 = new QGridLayout(AccountPreferences);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        label_6 = new QLabel(AccountPreferences);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setAlignment(Qt::AlignCenter);

        gridLayout_2->addWidget(label_6, 0, 0, 1, 1);

        gridLayout = new QGridLayout();
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label_5 = new QLabel(AccountPreferences);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(label_5->sizePolicy().hasHeightForWidth());
        label_5->setSizePolicy(sizePolicy);
        label_5->setMinimumSize(QSize(200, 0));

        horizontalLayout_2->addWidget(label_5);

        registrationPeriod = new QSpinBox(AccountPreferences);
        registrationPeriod->setObjectName(QString::fromUtf8("registrationPeriod"));
        registrationPeriod->setMaximum(999999);
        registrationPeriod->setValue(3600);

        horizontalLayout_2->addWidget(registrationPeriod);


        gridLayout->addLayout(horizontalLayout_2, 2, 0, 1, 1);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        enableRegistration = new QCheckBox(AccountPreferences);
        enableRegistration->setObjectName(QString::fromUtf8("enableRegistration"));

        verticalLayout->addWidget(enableRegistration);

        publishPresence = new QCheckBox(AccountPreferences);
        publishPresence->setObjectName(QString::fromUtf8("publishPresence"));

        verticalLayout->addWidget(publishPresence);

        enableAVPF = new QCheckBox(AccountPreferences);
        enableAVPF->setObjectName(QString::fromUtf8("enableAVPF"));

        verticalLayout->addWidget(enableAVPF);


        gridLayout->addLayout(verticalLayout, 5, 0, 1, 1);

        buttonBox = new QDialogButtonBox(AccountPreferences);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        gridLayout->addWidget(buttonBox, 7, 0, 1, 1);

        serverLayout = new QHBoxLayout();
        serverLayout->setObjectName(QString::fromUtf8("serverLayout"));
        label = new QLabel(AccountPreferences);
        label->setObjectName(QString::fromUtf8("label"));
        sizePolicy.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy);
        label->setMinimumSize(QSize(200, 0));

        serverLayout->addWidget(label);

        server = new QLineEdit(AccountPreferences);
        server->setObjectName(QString::fromUtf8("server"));
        server->setMinimumSize(QSize(200, 0));

        serverLayout->addWidget(server);


        gridLayout->addLayout(serverLayout, 1, 0, 1, 1);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_3 = new QLabel(AccountPreferences);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        sizePolicy.setHeightForWidth(label_3->sizePolicy().hasHeightForWidth());
        label_3->setSizePolicy(sizePolicy);
        label_3->setMinimumSize(QSize(200, 0));

        horizontalLayout_3->addWidget(label_3);

        identity = new QLineEdit(AccountPreferences);
        identity->setObjectName(QString::fromUtf8("identity"));
        identity->setMinimumSize(QSize(200, 0));

        horizontalLayout_3->addWidget(identity);


        gridLayout->addLayout(horizontalLayout_3, 0, 0, 1, 1);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_4 = new QLabel(AccountPreferences);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        sizePolicy.setHeightForWidth(label_4->sizePolicy().hasHeightForWidth());
        label_4->setSizePolicy(sizePolicy);
        label_4->setMinimumSize(QSize(200, 0));

        horizontalLayout_4->addWidget(label_4);

        transport = new QComboBox(AccountPreferences);
        transport->addItem(QString());
        transport->addItem(QString());
        transport->addItem(QString());
        transport->setObjectName(QString::fromUtf8("transport"));

        horizontalLayout_4->addWidget(transport);


        gridLayout->addLayout(horizontalLayout_4, 3, 0, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label_2 = new QLabel(AccountPreferences);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        sizePolicy.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy);
        label_2->setMinimumSize(QSize(200, 0));

        horizontalLayout->addWidget(label_2);

        route = new QLineEdit(AccountPreferences);
        route->setObjectName(QString::fromUtf8("route"));
        route->setMinimumSize(QSize(200, 0));

        horizontalLayout->addWidget(route);


        gridLayout->addLayout(horizontalLayout, 4, 0, 1, 1);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridLayout->addItem(verticalSpacer, 6, 0, 1, 1);


        gridLayout_2->addLayout(gridLayout, 2, 0, 1, 1);

        QWidget::setTabOrder(identity, server);
        QWidget::setTabOrder(server, registrationPeriod);
        QWidget::setTabOrder(registrationPeriod, transport);
        QWidget::setTabOrder(transport, route);
        QWidget::setTabOrder(route, enableRegistration);
        QWidget::setTabOrder(enableRegistration, publishPresence);
        QWidget::setTabOrder(publishPresence, enableAVPF);

        retranslateUi(AccountPreferences);
        QObject::connect(buttonBox, SIGNAL(accepted()), AccountPreferences, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), AccountPreferences, SLOT(reject()));

        QMetaObject::connectSlotsByName(AccountPreferences);
    } // setupUi

    void retranslateUi(QDialog *AccountPreferences)
    {
        AccountPreferences->setWindowTitle(QCoreApplication::translate("AccountPreferences", "Account Parameters", nullptr));
        label_6->setText(QCoreApplication::translate("AccountPreferences", "Configure your SIP Account", nullptr));
        label_5->setText(QCoreApplication::translate("AccountPreferences", "Registration period", nullptr));
        registrationPeriod->setSuffix(QCoreApplication::translate("AccountPreferences", "s", nullptr));
        enableRegistration->setText(QCoreApplication::translate("AccountPreferences", "Enable Registration", nullptr));
        publishPresence->setText(QCoreApplication::translate("AccountPreferences", "Publish Presence", nullptr));
        enableAVPF->setText(QCoreApplication::translate("AccountPreferences", "Enable AVPF", nullptr));
        label->setText(QCoreApplication::translate("AccountPreferences", "Server", nullptr));
        label_3->setText(QCoreApplication::translate("AccountPreferences", "Identity", nullptr));
        label_4->setText(QCoreApplication::translate("AccountPreferences", "Transport", nullptr));
        transport->setItemText(0, QCoreApplication::translate("AccountPreferences", "UDP", nullptr));
        transport->setItemText(1, QCoreApplication::translate("AccountPreferences", "TCP", nullptr));
        transport->setItemText(2, QCoreApplication::translate("AccountPreferences", "TLS", nullptr));

        transport->setCurrentText(QCoreApplication::translate("AccountPreferences", "UDP", nullptr));
        label_2->setText(QCoreApplication::translate("AccountPreferences", "Route (optional)", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AccountPreferences: public Ui_AccountPreferences {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ACCOUNTPREFERENCES_H
