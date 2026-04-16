/********************************************************************************
** Form generated from reading UI file 'linphonewindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LINPHONEWINDOW_H
#define UI_LINPHONEWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "QtQuickWidgets/QQuickWidget"

QT_BEGIN_NAMESPACE

class Ui_LinphoneWindow
{
public:
    QWidget *centralWidget;
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout;
    QWidget *leftSideWidget;
    QGridLayout *gridLayout_2;
    QHBoxLayout *searchBarLayout;
    QLineEdit *searchBar;
    QPushButton *addConversationBtn;
    QWidget *accountWidget;
    QGridLayout *gridLayout_3;
    QHBoxLayout *accountLayout;
    QComboBox *accountCombo;
    QToolButton *accountOptions;
    QListWidget *itemchatroomlist;
    QVBoxLayout *messageVLayout;
    QQuickWidget *quickChatList;
    QHBoxLayout *horizontalLayout_2;
    QLineEdit *messageBox;
    QPushButton *sendMessage;
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *LinphoneWindow)
    {
        if (LinphoneWindow->objectName().isEmpty())
            LinphoneWindow->setObjectName(QString::fromUtf8("LinphoneWindow"));
        LinphoneWindow->resize(903, 616);
        centralWidget = new QWidget(LinphoneWindow);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        gridLayout = new QGridLayout(centralWidget);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setSizeConstraint(QLayout::SetDefaultConstraint);
        leftSideWidget = new QWidget(centralWidget);
        leftSideWidget->setObjectName(QString::fromUtf8("leftSideWidget"));
        leftSideWidget->setMaximumSize(QSize(250, 16777215));
        gridLayout_2 = new QGridLayout(leftSideWidget);
        gridLayout_2->setSpacing(6);
        gridLayout_2->setContentsMargins(11, 11, 11, 11);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        searchBarLayout = new QHBoxLayout();
        searchBarLayout->setSpacing(6);
        searchBarLayout->setObjectName(QString::fromUtf8("searchBarLayout"));
        searchBar = new QLineEdit(leftSideWidget);
        searchBar->setObjectName(QString::fromUtf8("searchBar"));

        searchBarLayout->addWidget(searchBar);

        addConversationBtn = new QPushButton(leftSideWidget);
        addConversationBtn->setObjectName(QString::fromUtf8("addConversationBtn"));

        searchBarLayout->addWidget(addConversationBtn);


        gridLayout_2->addLayout(searchBarLayout, 0, 0, 1, 1);

        accountWidget = new QWidget(leftSideWidget);
        accountWidget->setObjectName(QString::fromUtf8("accountWidget"));
        accountWidget->setMinimumSize(QSize(0, 25));
        accountWidget->setMaximumSize(QSize(16777215, 25));
        gridLayout_3 = new QGridLayout(accountWidget);
        gridLayout_3->setSpacing(6);
        gridLayout_3->setContentsMargins(11, 11, 11, 11);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        gridLayout_3->setContentsMargins(0, 0, 0, 0);
        accountLayout = new QHBoxLayout();
        accountLayout->setSpacing(6);
        accountLayout->setObjectName(QString::fromUtf8("accountLayout"));
        accountCombo = new QComboBox(accountWidget);
        accountCombo->setObjectName(QString::fromUtf8("accountCombo"));
        accountCombo->setDuplicatesEnabled(true);

        accountLayout->addWidget(accountCombo);

        accountOptions = new QToolButton(accountWidget);
        accountOptions->setObjectName(QString::fromUtf8("accountOptions"));

        accountLayout->addWidget(accountOptions);


        gridLayout_3->addLayout(accountLayout, 0, 0, 1, 1);


        gridLayout_2->addWidget(accountWidget, 2, 0, 1, 1);

        itemchatroomlist = new QListWidget(leftSideWidget);
        itemchatroomlist->setObjectName(QString::fromUtf8("itemchatroomlist"));
        itemchatroomlist->setAlternatingRowColors(true);

        gridLayout_2->addWidget(itemchatroomlist, 1, 0, 1, 1);


        horizontalLayout->addWidget(leftSideWidget);

        messageVLayout = new QVBoxLayout();
        messageVLayout->setSpacing(6);
        messageVLayout->setObjectName(QString::fromUtf8("messageVLayout"));
        quickChatList = new QQuickWidget(centralWidget);
        quickChatList->setObjectName(QString::fromUtf8("quickChatList"));
        quickChatList->setMinimumSize(QSize(0, 0));
        quickChatList->setResizeMode(QQuickWidget::SizeRootObjectToView);
        quickChatList->setSource(QUrl(QString::fromUtf8("file:///Users/gui13/Dev/qlinphone/ui/qml/ChatListForm.ui.qml")));

        messageVLayout->addWidget(quickChatList);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        messageBox = new QLineEdit(centralWidget);
        messageBox->setObjectName(QString::fromUtf8("messageBox"));

        horizontalLayout_2->addWidget(messageBox);

        sendMessage = new QPushButton(centralWidget);
        sendMessage->setObjectName(QString::fromUtf8("sendMessage"));
        sendMessage->setEnabled(false);

        horizontalLayout_2->addWidget(sendMessage);


        messageVLayout->addLayout(horizontalLayout_2);


        horizontalLayout->addLayout(messageVLayout);


        gridLayout->addLayout(horizontalLayout, 0, 1, 1, 1);

        LinphoneWindow->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(LinphoneWindow);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 903, 22));
        LinphoneWindow->setMenuBar(menuBar);
        mainToolBar = new QToolBar(LinphoneWindow);
        mainToolBar->setObjectName(QString::fromUtf8("mainToolBar"));
        LinphoneWindow->addToolBar(Qt::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(LinphoneWindow);
        statusBar->setObjectName(QString::fromUtf8("statusBar"));
        LinphoneWindow->setStatusBar(statusBar);

        retranslateUi(LinphoneWindow);
        QObject::connect(messageBox, SIGNAL(returnPressed()), sendMessage, SLOT(click()));

        QMetaObject::connectSlotsByName(LinphoneWindow);
    } // setupUi

    void retranslateUi(QMainWindow *LinphoneWindow)
    {
        LinphoneWindow->setWindowTitle(QCoreApplication::translate("LinphoneWindow", "LinphoneWindow", nullptr));
        searchBar->setPlaceholderText(QCoreApplication::translate("LinphoneWindow", "Add a conversation...", nullptr));
        addConversationBtn->setText(QCoreApplication::translate("LinphoneWindow", "+", nullptr));
        accountCombo->setCurrentText(QString());
        accountOptions->setText(QCoreApplication::translate("LinphoneWindow", "...", nullptr));
        sendMessage->setText(QCoreApplication::translate("LinphoneWindow", "Send", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LinphoneWindow: public Ui_LinphoneWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LINPHONEWINDOW_H
