/********************************************************************************
** Form generated from reading UI file 'password_change.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PASSWORD_CHANGE_H
#define UI_PASSWORD_CHANGE_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_password_change
{
public:
    QFrame *frame;
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;
    QLineEdit *currpass_lineEdit;
    QLineEdit *newpass_lineEdit;
    QLineEdit *confirmpass_lineEdit;
    QPushButton *editButton_curr;
    QPushButton *editButton_new;
    QPushButton *editButton_confirm;
    QPushButton *save;
    QPushButton *discard;
    QFrame *frame_2;
    QLabel *label_4;

    void setupUi(QDialog *password_change)
    {
        if (password_change->objectName().isEmpty())
            password_change->setObjectName(QString::fromUtf8("password_change"));
        password_change->resize(1024, 600);
        password_change->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        frame = new QFrame(password_change);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setGeometry(QRect(190, 116, 621, 321));
        frame->setStyleSheet(QString::fromUtf8("border-radius:8px;\n"
"background-color: rgb(192, 191, 188);"));
        frame->setFrameShape(QFrame::StyledPanel);
        frame->setFrameShadow(QFrame::Raised);
        label = new QLabel(frame);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(29, 82, 251, 30));
        label->setStyleSheet(QString::fromUtf8("font: 75 bold 14pt \"Ubuntu\";"));
        label_2 = new QLabel(frame);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(32, 144, 251, 30));
        label_2->setStyleSheet(QString::fromUtf8("font: 75 bold 14pt \"Ubuntu\";"));
        label_3 = new QLabel(frame);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(31, 216, 251, 30));
        label_3->setStyleSheet(QString::fromUtf8("font: 75 bold 14pt \"Ubuntu\";"));
        currpass_lineEdit = new QLineEdit(frame);
        currpass_lineEdit->setObjectName(QString::fromUtf8("currpass_lineEdit"));
        currpass_lineEdit->setGeometry(QRect(291, 75, 221, 35));
        currpass_lineEdit->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        currpass_lineEdit->setEchoMode(QLineEdit::PasswordEchoOnEdit);
        currpass_lineEdit->setCursorMoveStyle(Qt::VisualMoveStyle);
        newpass_lineEdit = new QLineEdit(frame);
        newpass_lineEdit->setObjectName(QString::fromUtf8("newpass_lineEdit"));
        newpass_lineEdit->setGeometry(QRect(291, 140, 221, 35));
        newpass_lineEdit->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        newpass_lineEdit->setEchoMode(QLineEdit::PasswordEchoOnEdit);
        confirmpass_lineEdit = new QLineEdit(frame);
        confirmpass_lineEdit->setObjectName(QString::fromUtf8("confirmpass_lineEdit"));
        confirmpass_lineEdit->setGeometry(QRect(291, 212, 221, 35));
        confirmpass_lineEdit->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        confirmpass_lineEdit->setEchoMode(QLineEdit::PasswordEchoOnEdit);
        editButton_curr = new QPushButton(frame);
        editButton_curr->setObjectName(QString::fromUtf8("editButton_curr"));
        editButton_curr->setGeometry(QRect(525, 77, 30, 30));
        editButton_curr->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"border:none;\n"
"}"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/image/icons8-edit-24.png"), QSize(), QIcon::Normal, QIcon::Off);
        editButton_curr->setIcon(icon);
        editButton_curr->setIconSize(QSize(40, 40));
        editButton_new = new QPushButton(frame);
        editButton_new->setObjectName(QString::fromUtf8("editButton_new"));
        editButton_new->setGeometry(QRect(526, 142, 30, 30));
        editButton_new->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"border:none;\n"
"}"));
        editButton_new->setIcon(icon);
        editButton_new->setIconSize(QSize(40, 40));
        editButton_confirm = new QPushButton(frame);
        editButton_confirm->setObjectName(QString::fromUtf8("editButton_confirm"));
        editButton_confirm->setGeometry(QRect(527, 215, 30, 30));
        editButton_confirm->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"border:none;\n"
"}"));
        editButton_confirm->setIcon(icon);
        editButton_confirm->setIconSize(QSize(40, 40));
        save = new QPushButton(password_change);
        save->setObjectName(QString::fromUtf8("save"));
        save->setGeometry(QRect(594, 520, 140, 40));
        save->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"            background-color: green;\n"
"            color: white;\n"
"            font-weight: bold;\n"
"            border-radius: 5px;\n"
"            font-size: 14px;\n"
"        }\n"
""));
        discard = new QPushButton(password_change);
        discard->setObjectName(QString::fromUtf8("discard"));
        discard->setGeometry(QRect(780, 520, 140, 40));
        discard->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"            background-color: grey;\n"
"            color: white;\n"
"            font-weight: bold;\n"
"            border-radius: 5px;\n"
"            font-size: 14px;\n"
"        }"));
        frame_2 = new QFrame(password_change);
        frame_2->setObjectName(QString::fromUtf8("frame_2"));
        frame_2->setGeometry(QRect(-5, -10, 1031, 81));
        frame_2->setStyleSheet(QString::fromUtf8("background-color: rgb(0, 32, 63);\n"
""));
        frame_2->setFrameShape(QFrame::StyledPanel);
        frame_2->setFrameShadow(QFrame::Raised);
        label_4 = new QLabel(frame_2);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(207, 23, 571, 41));
        QFont font;
        font.setFamily(QString::fromUtf8("Ubuntu"));
        font.setPointSize(24);
        font.setBold(true);
        font.setItalic(false);
        font.setWeight(75);
        label_4->setFont(font);
        label_4->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);\n"
"font: bold 24pt \"Ubuntu\";"));
        label_4->setAlignment(Qt::AlignCenter);

        retranslateUi(password_change);

        QMetaObject::connectSlotsByName(password_change);
    } // setupUi

    void retranslateUi(QDialog *password_change)
    {
        password_change->setWindowTitle(QCoreApplication::translate("password_change", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("password_change", "Current Password", nullptr));
        label_2->setText(QCoreApplication::translate("password_change", "New Password", nullptr));
        label_3->setText(QCoreApplication::translate("password_change", "Confirm Password", nullptr));
        editButton_curr->setText(QString());
        editButton_new->setText(QString());
        editButton_confirm->setText(QString());
        save->setText(QCoreApplication::translate("password_change", "SAVE", nullptr));
        discard->setText(QCoreApplication::translate("password_change", "DISCARD", nullptr));
        label_4->setText(QCoreApplication::translate("password_change", "CHANGE ADMIN PASSWORD", nullptr));
    } // retranslateUi

};

namespace Ui {
    class password_change: public Ui_password_change {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PASSWORD_CHANGE_H
