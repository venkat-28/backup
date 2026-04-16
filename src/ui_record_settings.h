/********************************************************************************
** Form generated from reading UI file 'record_settings.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_RECORD_SETTINGS_H
#define UI_RECORD_SETTINGS_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_record_settings
{
public:
    QFrame *frame;
    QLabel *label;
    QPushButton *modify;
    QFrame *frame_2;
    QLabel *label_2;
    QLabel *label_3;
    QLineEdit *ipaddr_lineEdit;
    QLineEdit *portno_lineEdit;
    QPushButton *editButton_ipaddr;
    QPushButton *editButton_portno;
    QLabel *label_5;
    QFrame *frame_3;
    QLabel *current_ip_status;
    QLabel *label_6;
    QFrame *frame_4;
    QLabel *current_port_status;
    QPushButton *discard;
    QLabel *label_4;

    void setupUi(QDialog *record_settings)
    {
        if (record_settings->objectName().isEmpty())
            record_settings->setObjectName(QString::fromUtf8("record_settings"));
        record_settings->resize(1024, 600);
        frame = new QFrame(record_settings);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setGeometry(QRect(0, 0, 1031, 91));
        frame->setStyleSheet(QString::fromUtf8("background-color: rgb(0, 32, 63);\n"
""));
        frame->setFrameShape(QFrame::StyledPanel);
        frame->setFrameShadow(QFrame::Raised);
        label = new QLabel(frame);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(171, 27, 641, 41));
        QFont font;
        font.setFamily(QString::fromUtf8("Ubuntu"));
        font.setPointSize(18);
        font.setBold(true);
        font.setItalic(false);
        font.setWeight(75);
        label->setFont(font);
        label->setStyleSheet(QString::fromUtf8("font: 75 bold 18pt \"Ubuntu\";\n"
"color: rgb(255, 255, 255);"));
        label->setAlignment(Qt::AlignCenter);
        modify = new QPushButton(record_settings);
        modify->setObjectName(QString::fromUtf8("modify"));
        modify->setGeometry(QRect(588, 529, 150, 40));
        modify->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"            background-color: green;\n"
"            color: white;\n"
"            font-weight: bold;\n"
"            border-radius: 5px;\n"
"            font-size: 14px;\n"
"        }\n"
""));
        frame_2 = new QFrame(record_settings);
        frame_2->setObjectName(QString::fromUtf8("frame_2"));
        frame_2->setGeometry(QRect(186, 172, 621, 271));
        frame_2->setStyleSheet(QString::fromUtf8("border-radius:8px;\n"
"background-color: rgb(192, 191, 188);"));
        frame_2->setFrameShape(QFrame::StyledPanel);
        frame_2->setFrameShadow(QFrame::Raised);
        label_2 = new QLabel(frame_2);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(44, 49, 231, 30));
        label_2->setStyleSheet(QString::fromUtf8("font: 75 bold 14pt \"Ubuntu\";"));
        label_3 = new QLabel(frame_2);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(41, 116, 201, 30));
        label_3->setStyleSheet(QString::fromUtf8("font: 75 bold 14pt \"Ubuntu\";"));
        ipaddr_lineEdit = new QLineEdit(frame_2);
        ipaddr_lineEdit->setObjectName(QString::fromUtf8("ipaddr_lineEdit"));
        ipaddr_lineEdit->setGeometry(QRect(313, 47, 221, 35));
        ipaddr_lineEdit->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        ipaddr_lineEdit->setEchoMode(QLineEdit::Normal);
        ipaddr_lineEdit->setCursorMoveStyle(Qt::VisualMoveStyle);
        portno_lineEdit = new QLineEdit(frame_2);
        portno_lineEdit->setObjectName(QString::fromUtf8("portno_lineEdit"));
        portno_lineEdit->setGeometry(QRect(313, 112, 221, 35));
        portno_lineEdit->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        portno_lineEdit->setEchoMode(QLineEdit::Normal);
        editButton_ipaddr = new QPushButton(frame_2);
        editButton_ipaddr->setObjectName(QString::fromUtf8("editButton_ipaddr"));
        editButton_ipaddr->setGeometry(QRect(547, 49, 30, 30));
        editButton_ipaddr->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"border:none;\n"
"}"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/image/icons8-edit-24.png"), QSize(), QIcon::Normal, QIcon::Off);
        editButton_ipaddr->setIcon(icon);
        editButton_ipaddr->setIconSize(QSize(40, 40));
        editButton_portno = new QPushButton(frame_2);
        editButton_portno->setObjectName(QString::fromUtf8("editButton_portno"));
        editButton_portno->setGeometry(QRect(548, 116, 30, 30));
        editButton_portno->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"border:none;\n"
"}"));
        editButton_portno->setIcon(icon);
        editButton_portno->setIconSize(QSize(40, 40));
        label_5 = new QLabel(frame_2);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(38, 175, 321, 30));
        label_5->setStyleSheet(QString::fromUtf8("font: 75 bold 14pt \"Ubuntu\";"));
        frame_3 = new QFrame(frame_2);
        frame_3->setObjectName(QString::fromUtf8("frame_3"));
        frame_3->setGeometry(QRect(397, 176, 141, 30));
        frame_3->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 190, 111);"));
        frame_3->setFrameShape(QFrame::StyledPanel);
        frame_3->setFrameShadow(QFrame::Raised);
        current_ip_status = new QLabel(frame_3);
        current_ip_status->setObjectName(QString::fromUtf8("current_ip_status"));
        current_ip_status->setGeometry(QRect(4, 0, 131, 30));
        current_ip_status->setStyleSheet(QString::fromUtf8("font: 75 bold 14pt \"Ubuntu\";\n"
"color: rgb(26, 95, 180);"));
        current_ip_status->setAlignment(Qt::AlignCenter);
        label_6 = new QLabel(frame_2);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setGeometry(QRect(40, 220, 351, 30));
        label_6->setStyleSheet(QString::fromUtf8("font: 75 bold 14pt \"Ubuntu\";"));
        frame_4 = new QFrame(frame_2);
        frame_4->setObjectName(QString::fromUtf8("frame_4"));
        frame_4->setGeometry(QRect(400, 220, 141, 30));
        frame_4->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 190, 111);"));
        frame_4->setFrameShape(QFrame::StyledPanel);
        frame_4->setFrameShadow(QFrame::Raised);
        current_port_status = new QLabel(frame_4);
        current_port_status->setObjectName(QString::fromUtf8("current_port_status"));
        current_port_status->setGeometry(QRect(4, 0, 131, 30));
        current_port_status->setStyleSheet(QString::fromUtf8("font: 75 bold 14pt \"Ubuntu\";\n"
"color: rgb(26, 95, 180);"));
        current_port_status->setAlignment(Qt::AlignCenter);
        frame_3->raise();
        label_2->raise();
        label_3->raise();
        ipaddr_lineEdit->raise();
        portno_lineEdit->raise();
        editButton_ipaddr->raise();
        editButton_portno->raise();
        label_5->raise();
        label_6->raise();
        frame_4->raise();
        discard = new QPushButton(record_settings);
        discard->setObjectName(QString::fromUtf8("discard"));
        discard->setGeometry(QRect(769, 529, 140, 40));
        discard->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"            background-color: grey;\n"
"            color: white;\n"
"            font-weight: bold;\n"
"            border-radius: 5px;\n"
"            font-size: 14px;\n"
"        }"));
        label_4 = new QLabel(record_settings);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(275, 107, 501, 51));
        label_4->setStyleSheet(QString::fromUtf8("font: 75 bold 18pt \"Ubuntu\";\n"
"color: rgb(237, 51, 59);"));

        retranslateUi(record_settings);

        QMetaObject::connectSlotsByName(record_settings);
    } // setupUi

    void retranslateUi(QDialog *record_settings)
    {
        record_settings->setWindowTitle(QCoreApplication::translate("record_settings", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("record_settings", "RECORD SETTINGS PANEL", nullptr));
        modify->setText(QCoreApplication::translate("record_settings", "Modify", nullptr));
        label_2->setText(QCoreApplication::translate("record_settings", "Recorder IP Address", nullptr));
        label_3->setText(QCoreApplication::translate("record_settings", "UDP Port No", nullptr));
        ipaddr_lineEdit->setText(QCoreApplication::translate("record_settings", "10.10.1.100", nullptr));
        portno_lineEdit->setText(QCoreApplication::translate("record_settings", "80", nullptr));
        editButton_ipaddr->setText(QString());
        editButton_portno->setText(QString());
        label_5->setText(QCoreApplication::translate("record_settings", "Currently configured to IP :", nullptr));
        current_ip_status->setText(QCoreApplication::translate("record_settings", "10.10.10.10", nullptr));
        label_6->setText(QCoreApplication::translate("record_settings", "Currently configured Port No :", nullptr));
        current_port_status->setText(QCoreApplication::translate("record_settings", "65523", nullptr));
        discard->setText(QCoreApplication::translate("record_settings", "DISCARD", nullptr));
        label_4->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class record_settings: public Ui_record_settings {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_RECORD_SETTINGS_H
