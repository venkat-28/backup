/********************************************************************************
** Form generated from reading UI file 'numpad_adpass_tab.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_NUMPAD_ADPASS_TAB_H
#define UI_NUMPAD_ADPASS_TAB_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_numpad_adpass_tab
{
public:
    QLineEdit *text;
    QPushButton *cancelButton;
    QWidget *gridLayoutWidget;
    QGridLayout *gridLayout;
    QPushButton *pushButton_2;
    QPushButton *pushButton_8;
    QPushButton *pushButton_at;
    QPushButton *pushButton_3;
    QPushButton *pushButton_9;
    QPushButton *pushButton_6;
    QPushButton *pushButton_5;
    QPushButton *pushButton_4;
    QPushButton *pushButton_7;
    QPushButton *pushButton_0;
    QPushButton *pushButton_1;
    QPushButton *pushButton_dot;
    QPushButton *pushButton_clear;
    QFrame *frame;
    QLabel *label;
    QPushButton *okButton;

    void setupUi(QDialog *numpad_adpass_tab)
    {
        if (numpad_adpass_tab->objectName().isEmpty())
            numpad_adpass_tab->setObjectName(QString::fromUtf8("numpad_adpass_tab"));
        numpad_adpass_tab->resize(1024, 600);
        text = new QLineEdit(numpad_adpass_tab);
        text->setObjectName(QString::fromUtf8("text"));
        text->setGeometry(QRect(215, 113, 471, 30));
        text->setEchoMode(QLineEdit::Normal);
        cancelButton = new QPushButton(numpad_adpass_tab);
        cancelButton->setObjectName(QString::fromUtf8("cancelButton"));
        cancelButton->setGeometry(QRect(865, 550, 101, 30));
        cancelButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"            background-color: grey;\n"
"            color: white;\n"
"            font-weight: bold;\n"
"            border-radius: 5px;\n"
"            font-size: 14px;\n"
"        }"));
        gridLayoutWidget = new QWidget(numpad_adpass_tab);
        gridLayoutWidget->setObjectName(QString::fromUtf8("gridLayoutWidget"));
        gridLayoutWidget->setGeometry(QRect(60, 165, 911, 371));
        gridLayout = new QGridLayout(gridLayoutWidget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        pushButton_2 = new QPushButton(gridLayoutWidget);
        pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));
        pushButton_2->setMinimumSize(QSize(67, 67));
        QFont font;
        font.setFamily(QString::fromUtf8("Ubuntu"));
        font.setPointSize(14);
        font.setBold(true);
        font.setWeight(75);
        pushButton_2->setFont(font);
        pushButton_2->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"   	background-color: qradialgradient(spread:pad, cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5, stop:0 rgba(255, 255, 255, 255), stop:0.945274 rgba(199, 240, 221, 255));\n"
"\n"
"    border-style: solid;\n"
"    border-width: 1px;\n"
"	border-color: rgb(0, 32, 63);\n"
"    border-radius: 30px; \n"
"    max-width: 65px;\n"
"    max-height: 65px;\n"
"    min-width: 65px;\n"
"    min-height: 65px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"	color: rgb(255, 255, 255);\n"
"	background-color: rgb(0, 32, 63);\n"
"    border-color: rgba(0, 0, 0, 255); \n"
"}"));

        gridLayout->addWidget(pushButton_2, 0, 1, 1, 1);

        pushButton_8 = new QPushButton(gridLayoutWidget);
        pushButton_8->setObjectName(QString::fromUtf8("pushButton_8"));
        pushButton_8->setMinimumSize(QSize(67, 67));
        pushButton_8->setFont(font);
        pushButton_8->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"   	background-color: qradialgradient(spread:pad, cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5, stop:0 rgba(255, 255, 255, 255), stop:0.945274 rgba(199, 240, 221, 255));\n"
"\n"
"    border-style: solid;\n"
"    border-width: 1px;\n"
"	border-color: rgb(0, 32, 63);\n"
"    border-radius: 30px; \n"
"    max-width: 65px;\n"
"    max-height: 65px;\n"
"    min-width: 65px;\n"
"    min-height: 65px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"	color: rgb(255, 255, 255);\n"
"	background-color: rgb(0, 32, 63);\n"
"    border-color: rgba(0, 0, 0, 255); \n"
"}"));

        gridLayout->addWidget(pushButton_8, 2, 1, 1, 1);

        pushButton_at = new QPushButton(gridLayoutWidget);
        pushButton_at->setObjectName(QString::fromUtf8("pushButton_at"));
        pushButton_at->setMinimumSize(QSize(67, 67));
        pushButton_at->setFont(font);
        pushButton_at->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"   	background-color: qradialgradient(spread:pad, cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5, stop:0 rgba(255, 255, 255, 255), stop:0.945274 rgba(199, 240, 221, 255));\n"
"\n"
"    border-style: solid;\n"
"    border-width: 1px;\n"
"	border-color: rgb(0, 32, 63);\n"
"    border-radius: 30px; \n"
"    max-width: 65px;\n"
"    max-height: 65px;\n"
"    min-width: 65px;\n"
"    min-height: 65px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"	color: rgb(255, 255, 255);\n"
"	background-color: rgb(0, 32, 63);\n"
"    border-color: rgba(0, 0, 0, 255); \n"
"}"));

        gridLayout->addWidget(pushButton_at, 3, 2, 1, 1);

        pushButton_3 = new QPushButton(gridLayoutWidget);
        pushButton_3->setObjectName(QString::fromUtf8("pushButton_3"));
        pushButton_3->setMinimumSize(QSize(67, 67));
        pushButton_3->setFont(font);
        pushButton_3->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"   	background-color: qradialgradient(spread:pad, cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5, stop:0 rgba(255, 255, 255, 255), stop:0.945274 rgba(199, 240, 221, 255));\n"
"\n"
"    border-style: solid;\n"
"    border-width: 1px;\n"
"	border-color: rgb(0, 32, 63);\n"
"    border-radius: 30px; \n"
"    max-width: 65px;\n"
"    max-height: 65px;\n"
"    min-width: 65px;\n"
"    min-height: 65px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"	color: rgb(255, 255, 255);\n"
"	background-color: rgb(0, 32, 63);\n"
"    border-color: rgba(0, 0, 0, 255); \n"
"}"));

        gridLayout->addWidget(pushButton_3, 0, 2, 1, 1);

        pushButton_9 = new QPushButton(gridLayoutWidget);
        pushButton_9->setObjectName(QString::fromUtf8("pushButton_9"));
        pushButton_9->setMinimumSize(QSize(67, 67));
        pushButton_9->setFont(font);
        pushButton_9->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"   	background-color: qradialgradient(spread:pad, cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5, stop:0 rgba(255, 255, 255, 255), stop:0.945274 rgba(199, 240, 221, 255));\n"
"\n"
"    border-style: solid;\n"
"    border-width: 1px;\n"
"	border-color: rgb(0, 32, 63);\n"
"    border-radius: 30px; \n"
"    max-width: 65px;\n"
"    max-height: 65px;\n"
"    min-width: 65px;\n"
"    min-height: 65px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"	color: rgb(255, 255, 255);\n"
"	background-color: rgb(0, 32, 63);\n"
"    border-color: rgba(0, 0, 0, 255); \n"
"}"));

        gridLayout->addWidget(pushButton_9, 2, 2, 1, 1);

        pushButton_6 = new QPushButton(gridLayoutWidget);
        pushButton_6->setObjectName(QString::fromUtf8("pushButton_6"));
        pushButton_6->setMinimumSize(QSize(67, 67));
        pushButton_6->setFont(font);
        pushButton_6->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"   	background-color: qradialgradient(spread:pad, cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5, stop:0 rgba(255, 255, 255, 255), stop:0.945274 rgba(199, 240, 221, 255));\n"
"\n"
"    border-style: solid;\n"
"    border-width: 1px;\n"
"	border-color: rgb(0, 32, 63);\n"
"    border-radius: 30px; \n"
"    max-width: 65px;\n"
"    max-height: 65px;\n"
"    min-width: 65px;\n"
"    min-height: 65px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"	color: rgb(255, 255, 255);\n"
"	background-color: rgb(0, 32, 63);\n"
"    border-color: rgba(0, 0, 0, 255); \n"
"}"));

        gridLayout->addWidget(pushButton_6, 1, 2, 1, 1);

        pushButton_5 = new QPushButton(gridLayoutWidget);
        pushButton_5->setObjectName(QString::fromUtf8("pushButton_5"));
        QSizePolicy sizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(pushButton_5->sizePolicy().hasHeightForWidth());
        pushButton_5->setSizePolicy(sizePolicy);
        pushButton_5->setMinimumSize(QSize(67, 67));
        pushButton_5->setMaximumSize(QSize(67, 67));
        pushButton_5->setFont(font);
        pushButton_5->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"   	background-color: qradialgradient(spread:pad, cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5, stop:0 rgba(255, 255, 255, 255), stop:0.945274 rgba(199, 240, 221, 255));\n"
"\n"
"    border-style: solid;\n"
"    border-width: 1px;\n"
"	border-color: rgb(0, 32, 63);\n"
"    border-radius: 30px; \n"
"    max-width: 65px;\n"
"    max-height: 65px;\n"
"    min-width: 65px;\n"
"    min-height: 65px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"	color: rgb(255, 255, 255);\n"
"	background-color: rgb(0, 32, 63);\n"
"    border-color: rgba(0, 0, 0, 255); \n"
"}"));

        gridLayout->addWidget(pushButton_5, 1, 1, 1, 1);

        pushButton_4 = new QPushButton(gridLayoutWidget);
        pushButton_4->setObjectName(QString::fromUtf8("pushButton_4"));
        pushButton_4->setMinimumSize(QSize(67, 67));
        pushButton_4->setFont(font);
        pushButton_4->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"   	background-color: qradialgradient(spread:pad, cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5, stop:0 rgba(255, 255, 255, 255), stop:0.945274 rgba(199, 240, 221, 255));\n"
"\n"
"    border-style: solid;\n"
"    border-width: 1px;\n"
"	border-color: rgb(0, 32, 63);\n"
"    border-radius: 30px; \n"
"    max-width: 65px;\n"
"    max-height: 65px;\n"
"    min-width: 65px;\n"
"    min-height: 65px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"	color: rgb(255, 255, 255);\n"
"	background-color: rgb(0, 32, 63);\n"
"    border-color: rgba(0, 0, 0, 255); \n"
"}"));

        gridLayout->addWidget(pushButton_4, 1, 0, 1, 1);

        pushButton_7 = new QPushButton(gridLayoutWidget);
        pushButton_7->setObjectName(QString::fromUtf8("pushButton_7"));
        pushButton_7->setMinimumSize(QSize(67, 67));
        pushButton_7->setFont(font);
        pushButton_7->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"   	background-color: qradialgradient(spread:pad, cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5, stop:0 rgba(255, 255, 255, 255), stop:0.945274 rgba(199, 240, 221, 255));\n"
"\n"
"    border-style: solid;\n"
"    border-width: 1px;\n"
"	border-color: rgb(0, 32, 63);\n"
"    border-radius: 30px; \n"
"    max-width: 65px;\n"
"    max-height: 65px;\n"
"    min-width: 65px;\n"
"    min-height: 65px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"	color: rgb(255, 255, 255);\n"
"	background-color: rgb(0, 32, 63);\n"
"    border-color: rgba(0, 0, 0, 255); \n"
"}"));

        gridLayout->addWidget(pushButton_7, 2, 0, 1, 1);

        pushButton_0 = new QPushButton(gridLayoutWidget);
        pushButton_0->setObjectName(QString::fromUtf8("pushButton_0"));
        pushButton_0->setMinimumSize(QSize(67, 67));
        pushButton_0->setFont(font);
        pushButton_0->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"   	background-color: qradialgradient(spread:pad, cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5, stop:0 rgba(255, 255, 255, 255), stop:0.945274 rgba(199, 240, 221, 255));\n"
"\n"
"    border-style: solid;\n"
"    border-width: 1px;\n"
"	border-color: rgb(0, 32, 63);\n"
"    border-radius: 30px; \n"
"    max-width: 65px;\n"
"    max-height: 65px;\n"
"    min-width: 65px;\n"
"    min-height: 65px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"	color: rgb(255, 255, 255);\n"
"	background-color: rgb(0, 32, 63);\n"
"    border-color: rgba(0, 0, 0, 255); \n"
"}"));

        gridLayout->addWidget(pushButton_0, 3, 1, 1, 1);

        pushButton_1 = new QPushButton(gridLayoutWidget);
        pushButton_1->setObjectName(QString::fromUtf8("pushButton_1"));
        pushButton_1->setMinimumSize(QSize(67, 67));
        pushButton_1->setMaximumSize(QSize(67, 67));
        pushButton_1->setFont(font);
        pushButton_1->setLayoutDirection(Qt::RightToLeft);
        pushButton_1->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"   	background-color: qradialgradient(spread:pad, cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5, stop:0 rgba(255, 255, 255, 255), stop:0.945274 rgba(199, 240, 221, 255));\n"
"\n"
"    border-style: solid;\n"
"    border-width: 1px;\n"
"	border-color: rgb(0, 32, 63);\n"
"    border-radius: 30px; \n"
"    max-width: 65px;\n"
"    max-height: 65px;\n"
"    min-width: 65px;\n"
"    min-height: 65px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"	color: rgb(255, 255, 255);\n"
"	background-color: rgb(0, 32, 63);\n"
"    border-color: rgba(0, 0, 0, 255); \n"
"}"));
        pushButton_1->setAutoRepeat(true);

        gridLayout->addWidget(pushButton_1, 0, 0, 1, 1);

        pushButton_dot = new QPushButton(gridLayoutWidget);
        pushButton_dot->setObjectName(QString::fromUtf8("pushButton_dot"));
        pushButton_dot->setMinimumSize(QSize(67, 67));
        pushButton_dot->setFont(font);
        pushButton_dot->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"   	background-color: qradialgradient(spread:pad, cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5, stop:0 rgba(255, 255, 255, 255), stop:0.945274 rgba(199, 240, 221, 255));\n"
"\n"
"    border-style: solid;\n"
"    border-width: 1px;\n"
"	border-color: rgb(0, 32, 63);\n"
"    border-radius: 30px; \n"
"    max-width: 65px;\n"
"    max-height: 65px;\n"
"    min-width: 65px;\n"
"    min-height: 65px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"	color: rgb(255, 255, 255);\n"
"	background-color: rgb(0, 32, 63);\n"
"    border-color: rgba(0, 0, 0, 255); \n"
"}"));

        gridLayout->addWidget(pushButton_dot, 3, 0, 1, 1);

        pushButton_clear = new QPushButton(numpad_adpass_tab);
        pushButton_clear->setObjectName(QString::fromUtf8("pushButton_clear"));
        pushButton_clear->setGeometry(QRect(706, 112, 84, 30));
        QFont font1;
        font1.setFamily(QString::fromUtf8("Sans"));
        font1.setPointSize(11);
        font1.setBold(true);
        font1.setWeight(75);
        pushButton_clear->setFont(font1);
        pushButton_clear->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 120, 0);\n"
"background-color: rgb(172, 240, 209);\n"
"color: rgb(36, 31, 49);\n"
"color: rgb(0, 5, 5);"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/image/clear.png"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton_clear->setIcon(icon);
        pushButton_clear->setIconSize(QSize(18, 18));
        frame = new QFrame(numpad_adpass_tab);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setGeometry(QRect(-3, 0, 1031, 91));
        frame->setStyleSheet(QString::fromUtf8("background-color: rgb(0, 32, 63);\n"
""));
        frame->setFrameShape(QFrame::StyledPanel);
        frame->setFrameShadow(QFrame::Raised);
        label = new QLabel(frame);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(187, 29, 641, 41));
        QFont font2;
        font2.setFamily(QString::fromUtf8("Ubuntu"));
        font2.setPointSize(18);
        font2.setBold(true);
        font2.setItalic(false);
        font2.setWeight(75);
        label->setFont(font2);
        label->setStyleSheet(QString::fromUtf8("font: 75 bold 18pt \"Ubuntu\";\n"
"color: rgb(255, 255, 255);"));
        label->setAlignment(Qt::AlignCenter);
        okButton = new QPushButton(numpad_adpass_tab);
        okButton->setObjectName(QString::fromUtf8("okButton"));
        okButton->setGeometry(QRect(732, 550, 101, 30));
        okButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"            background-color: #007bff;\n"
"            color: white;\n"
"            font-weight: bold;\n"
"            border-radius: 5px;\n"
"            font-size: 14px;\n"
"        }"));

        retranslateUi(numpad_adpass_tab);

        QMetaObject::connectSlotsByName(numpad_adpass_tab);
    } // setupUi

    void retranslateUi(QDialog *numpad_adpass_tab)
    {
        numpad_adpass_tab->setWindowTitle(QCoreApplication::translate("numpad_adpass_tab", "Dialog", nullptr));
        cancelButton->setText(QCoreApplication::translate("numpad_adpass_tab", "CANCEL", nullptr));
        pushButton_2->setText(QCoreApplication::translate("numpad_adpass_tab", "2", nullptr));
        pushButton_8->setText(QCoreApplication::translate("numpad_adpass_tab", "8", nullptr));
        pushButton_at->setText(QCoreApplication::translate("numpad_adpass_tab", "@", nullptr));
        pushButton_3->setText(QCoreApplication::translate("numpad_adpass_tab", "3", nullptr));
        pushButton_9->setText(QCoreApplication::translate("numpad_adpass_tab", "9", nullptr));
        pushButton_6->setText(QCoreApplication::translate("numpad_adpass_tab", "6", nullptr));
        pushButton_5->setText(QCoreApplication::translate("numpad_adpass_tab", "5", nullptr));
        pushButton_4->setText(QCoreApplication::translate("numpad_adpass_tab", "4", nullptr));
        pushButton_7->setText(QCoreApplication::translate("numpad_adpass_tab", "7", nullptr));
        pushButton_0->setText(QCoreApplication::translate("numpad_adpass_tab", "0", nullptr));
        pushButton_1->setText(QCoreApplication::translate("numpad_adpass_tab", "1", nullptr));
        pushButton_dot->setText(QCoreApplication::translate("numpad_adpass_tab", ".", nullptr));
        pushButton_clear->setText(QCoreApplication::translate("numpad_adpass_tab", "CLEAR", nullptr));
        label->setText(QCoreApplication::translate("numpad_adpass_tab", "Label", nullptr));
        okButton->setText(QCoreApplication::translate("numpad_adpass_tab", "OK", nullptr));
    } // retranslateUi

};

namespace Ui {
    class numpad_adpass_tab: public Ui_numpad_adpass_tab {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_NUMPAD_ADPASS_TAB_H
