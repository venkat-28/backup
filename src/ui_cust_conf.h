/********************************************************************************
** Form generated from reading UI file 'cust_conf.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CUST_CONF_H
#define UI_CUST_CONF_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_cust_conf
{
public:
    QPushButton *ok;
    QPushButton *cancel;
    QPushButton *addMore;
    QLabel *label_2;
    QLabel *label_3;
    QFrame *line;
    QFrame *frame;
    QLabel *label;
    QWidget *gridLayoutWidget_2;
    QGridLayout *gridLayout_2;
    QCheckBox *fcr1;
    QCheckBox *fcr2;
    QCheckBox *gun1;
    QCheckBox *sr;
    QCheckBox *ccu;
    QCheckBox *gun2;
    QCheckBox *gun3;
    QCheckBox *gun4;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QWidget *widget;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *layout2;
    QHBoxLayout *layout1;
    QCheckBox *flightID;
    QLineEdit *ledit1;
    QPushButton *edit1;
    QComboBox *combo1;
    QFrame *frame_2;
    QPushButton *setname_pushButton;
    QLabel *label_4;
    QLineEdit *contact_name_lineEdit;
    QPushButton *editButton_contact_name;

    void setupUi(QDialog *cust_conf)
    {
        if (cust_conf->objectName().isEmpty())
            cust_conf->setObjectName(QString::fromUtf8("cust_conf"));
        cust_conf->resize(1024, 600);
        ok = new QPushButton(cust_conf);
        ok->setObjectName(QString::fromUtf8("ok"));
        ok->setGeometry(QRect(703, 542, 89, 30));
        ok->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"            background-color: #007bff;\n"
"            color: white;\n"
"            font-weight: bold;\n"
"            border-radius: 5px;\n"
"            font-size: 14px;\n"
"        }"));
        cancel = new QPushButton(cust_conf);
        cancel->setObjectName(QString::fromUtf8("cancel"));
        cancel->setGeometry(QRect(803, 542, 89, 30));
        cancel->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"            background-color: grey;\n"
"            color: white;\n"
"            font-weight: bold;\n"
"            border-radius: 5px;\n"
"            font-size: 14px;\n"
"        }\n"
""));
        addMore = new QPushButton(cust_conf);
        addMore->setObjectName(QString::fromUtf8("addMore"));
        addMore->setGeometry(QRect(734, 177, 89, 30));
        addMore->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"            background-color: #007bff;\n"
"            color: white;\n"
"            font-weight: bold;\n"
"            border-radius: 5px;\n"
"            font-size: 14px;\n"
"        }"));
        label_2 = new QLabel(cust_conf);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(162, 168, 231, 51));
        QFont font;
        font.setFamily(QString::fromUtf8("Ubuntu"));
        font.setPointSize(18);
        font.setBold(true);
        font.setItalic(false);
        font.setWeight(75);
        label_2->setFont(font);
        label_2->setStyleSheet(QString::fromUtf8("font: 75 bold 18pt \"Ubuntu\";"));
        label_2->setAlignment(Qt::AlignCenter);
        label_3 = new QLabel(cust_conf);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(666, 125, 201, 41));
        label_3->setFont(font);
        label_3->setStyleSheet(QString::fromUtf8("font: 75 bold 18pt \"Ubuntu\";"));
        label_3->setAlignment(Qt::AlignCenter);
        line = new QFrame(cust_conf);
        line->setObjectName(QString::fromUtf8("line"));
        line->setGeometry(QRect(511, 169, 20, 341));
        line->setFrameShape(QFrame::VLine);
        line->setFrameShadow(QFrame::Sunken);
        frame = new QFrame(cust_conf);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setGeometry(QRect(0, -20, 1031, 111));
        frame->setStyleSheet(QString::fromUtf8("background-color: rgb(0, 32, 63);"));
        frame->setFrameShape(QFrame::StyledPanel);
        frame->setFrameShadow(QFrame::Raised);
        label = new QLabel(frame);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(284, 41, 491, 51));
        QFont font1;
        font1.setFamily(QString::fromUtf8("Ubuntu"));
        font1.setPointSize(22);
        font1.setBold(true);
        font1.setItalic(false);
        font1.setWeight(75);
        label->setFont(font1);
        label->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);\n"
"font: 75 bold 22pt \"Ubuntu\";"));
        label->setAlignment(Qt::AlignCenter);
        gridLayoutWidget_2 = new QWidget(cust_conf);
        gridLayoutWidget_2->setObjectName(QString::fromUtf8("gridLayoutWidget_2"));
        gridLayoutWidget_2->setGeometry(QRect(38, 220, 501, 271));
        gridLayout_2 = new QGridLayout(gridLayoutWidget_2);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        gridLayout_2->setContentsMargins(0, 0, 0, 0);
        fcr1 = new QCheckBox(gridLayoutWidget_2);
        fcr1->setObjectName(QString::fromUtf8("fcr1"));
        QFont font2;
        font2.setFamily(QString::fromUtf8("Times New Roman"));
        font2.setPointSize(14);
        font2.setBold(false);
        font2.setItalic(false);
        font2.setWeight(8);
        fcr1->setFont(font2);
        fcr1->setStyleSheet(QString::fromUtf8("QCheckBox {\n"
"    padding-left: 25px;\n"
"	font: 63 14pt \"Times New Roman\";\n"
"}\n"
"\n"
"QCheckBox::indicator:checked {\n"
"	image: url(:/image/checkbox-svgrepo-com.svg);\n"
"    width: 20px;\n"
"    height: 20px;\n"
"}\n"
"\n"
"QCheckBox::indicator:unchecked {\n"
"	image: url(:/image/checkbox-unchecked-svgrepo-com.svg);\n"
"    width: 18px;\n"
"    height: 18px;\n"
"}\n"
""));

        gridLayout_2->addWidget(fcr1, 1, 0, 1, 1);

        fcr2 = new QCheckBox(gridLayoutWidget_2);
        fcr2->setObjectName(QString::fromUtf8("fcr2"));
        fcr2->setFont(font2);
        fcr2->setStyleSheet(QString::fromUtf8("QCheckBox {\n"
"    padding-left: 25px;\n"
"	font: 63 14pt \"Times New Roman\";\n"
"}\n"
"\n"
"QCheckBox::indicator:checked {\n"
"	image: url(:/image/checkbox-svgrepo-com.svg);\n"
"    width: 20px;\n"
"    height: 20px;\n"
"}\n"
"\n"
"QCheckBox::indicator:unchecked {\n"
"	image: url(:/image/checkbox-unchecked-svgrepo-com.svg);\n"
"    width: 18px;\n"
"    height: 18px;\n"
"}\n"
""));

        gridLayout_2->addWidget(fcr2, 1, 1, 1, 1);

        gun1 = new QCheckBox(gridLayoutWidget_2);
        gun1->setObjectName(QString::fromUtf8("gun1"));
        gun1->setFont(font2);
        gun1->setStyleSheet(QString::fromUtf8("QCheckBox {\n"
"    padding-left: 25px;\n"
"	font: 63 14pt \"Times New Roman\";\n"
"}\n"
"\n"
"QCheckBox::indicator:checked {\n"
"	image: url(:/image/checkbox-svgrepo-com.svg);\n"
"    width: 20px;\n"
"    height: 20px;\n"
"}\n"
"\n"
"QCheckBox::indicator:unchecked {\n"
"	image: url(:/image/checkbox-unchecked-svgrepo-com.svg);\n"
"    width: 18px;\n"
"    height: 18px;\n"
"}\n"
""));

        gridLayout_2->addWidget(gun1, 2, 0, 1, 1);

        sr = new QCheckBox(gridLayoutWidget_2);
        sr->setObjectName(QString::fromUtf8("sr"));
        sr->setFont(font2);
        sr->setStyleSheet(QString::fromUtf8("QCheckBox {\n"
"    padding-left: 25px;\n"
"	font: 63 14pt \"Times New Roman\";\n"
"}\n"
"\n"
"QCheckBox::indicator:checked {\n"
"	image: url(:/image/checkbox-svgrepo-com.svg);\n"
"    width: 20px;\n"
"    height: 20px;\n"
"}\n"
"\n"
"QCheckBox::indicator:unchecked {\n"
"	image: url(:/image/checkbox-unchecked-svgrepo-com.svg);\n"
"    width: 18px;\n"
"    height: 18px;\n"
"}\n"
""));

        gridLayout_2->addWidget(sr, 0, 1, 1, 1);

        ccu = new QCheckBox(gridLayoutWidget_2);
        ccu->setObjectName(QString::fromUtf8("ccu"));
        ccu->setFont(font2);
        ccu->setStyleSheet(QString::fromUtf8("QCheckBox {\n"
"    padding-left: 25px;\n"
"	font: 63 14pt \"Times New Roman\";\n"
"}\n"
"\n"
"QCheckBox::indicator:checked {\n"
"	image: url(:/image/checkbox-svgrepo-com.svg);\n"
"    width: 20px;\n"
"    height: 20px;\n"
"}\n"
"\n"
"QCheckBox::indicator:unchecked {\n"
"	image: url(:/image/checkbox-unchecked-svgrepo-com.svg);\n"
"    width: 18px;\n"
"    height: 18px;\n"
"}\n"
""));

        gridLayout_2->addWidget(ccu, 0, 0, 1, 1);

        gun2 = new QCheckBox(gridLayoutWidget_2);
        gun2->setObjectName(QString::fromUtf8("gun2"));
        gun2->setFont(font2);
        gun2->setStyleSheet(QString::fromUtf8("QCheckBox {\n"
"    padding-left: 25px;\n"
"	font: 63 14pt \"Times New Roman\";\n"
"}\n"
"\n"
"QCheckBox::indicator:checked {\n"
"	image: url(:/image/checkbox-svgrepo-com.svg);\n"
"    width: 20px;\n"
"    height: 20px;\n"
"}\n"
"\n"
"QCheckBox::indicator:unchecked {\n"
"	image: url(:/image/checkbox-unchecked-svgrepo-com.svg);\n"
"    width: 18px;\n"
"    height: 18px;\n"
"}\n"
""));

        gridLayout_2->addWidget(gun2, 2, 1, 1, 1);

        gun3 = new QCheckBox(gridLayoutWidget_2);
        gun3->setObjectName(QString::fromUtf8("gun3"));
        gun3->setFont(font2);
        gun3->setStyleSheet(QString::fromUtf8("QCheckBox {\n"
"    padding-left: 25px;\n"
"	font: 63 14pt \"Times New Roman\";\n"
"}\n"
"\n"
"QCheckBox::indicator:checked {\n"
"	image: url(:/image/checkbox-svgrepo-com.svg);\n"
"    width: 20px;\n"
"    height: 20px;\n"
"}\n"
"\n"
"QCheckBox::indicator:unchecked {\n"
"	image: url(:/image/checkbox-unchecked-svgrepo-com.svg);\n"
"    width: 18px;\n"
"    height: 18px;\n"
"}\n"
""));

        gridLayout_2->addWidget(gun3, 3, 0, 1, 1);

        gun4 = new QCheckBox(gridLayoutWidget_2);
        gun4->setObjectName(QString::fromUtf8("gun4"));
        gun4->setFont(font2);
        gun4->setStyleSheet(QString::fromUtf8("QCheckBox {\n"
"    padding-left: 25px;\n"
"	font: 63 14pt \"Times New Roman\";\n"
"}\n"
"\n"
"QCheckBox::indicator:checked {\n"
"	image: url(:/image/checkbox-svgrepo-com.svg);\n"
"    width: 20px;\n"
"    height: 20px;\n"
"}\n"
"\n"
"QCheckBox::indicator:unchecked {\n"
"	image: url(:/image/checkbox-unchecked-svgrepo-com.svg);\n"
"    width: 18px;\n"
"    height: 18px;\n"
"}\n"
""));

        gridLayout_2->addWidget(gun4, 3, 1, 1, 1);

        scrollArea = new QScrollArea(cust_conf);
        scrollArea->setObjectName(QString::fromUtf8("scrollArea"));
        scrollArea->setGeometry(QRect(600, 210, 351, 301));
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName(QString::fromUtf8("scrollAreaWidgetContents"));
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 349, 299));
        widget = new QWidget(scrollAreaWidgetContents);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(0, 0, 461, 301));
        verticalLayoutWidget = new QWidget(widget);
        verticalLayoutWidget->setObjectName(QString::fromUtf8("verticalLayoutWidget"));
        verticalLayoutWidget->setGeometry(QRect(0, 0, 341, 301));
        layout2 = new QVBoxLayout(verticalLayoutWidget);
        layout2->setObjectName(QString::fromUtf8("layout2"));
        layout2->setContentsMargins(0, 0, 0, 0);
        layout1 = new QHBoxLayout();
        layout1->setObjectName(QString::fromUtf8("layout1"));
        layout1->setSizeConstraint(QLayout::SetDefaultConstraint);
        flightID = new QCheckBox(verticalLayoutWidget);
        flightID->setObjectName(QString::fromUtf8("flightID"));
        flightID->setStyleSheet(QString::fromUtf8("QCheckBox {\n"
"    padding-right: 18px;\n"
"	font: 63 14pt \"Times New Roman\";\n"
"}\n"
"\n"
"QCheckBox::indicator:checked {\n"
"	image: url(:/image/checkbox-svgrepo-com.svg);\n"
"    width: 20px;\n"
"    height: 20px;\n"
"}\n"
"\n"
"QCheckBox::indicator:unchecked {\n"
"	image: url(:/image/checkbox-unchecked-svgrepo-com.svg);\n"
"    width: 18px;\n"
"    height: 18px;\n"
"}\n"
""));

        layout1->addWidget(flightID);

        ledit1 = new QLineEdit(verticalLayoutWidget);
        ledit1->setObjectName(QString::fromUtf8("ledit1"));
        ledit1->setStyleSheet(QString::fromUtf8(""));

        layout1->addWidget(ledit1);

        edit1 = new QPushButton(verticalLayoutWidget);
        edit1->setObjectName(QString::fromUtf8("edit1"));
        edit1->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"border:none;\n"
"}"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/image/icons8-edit-24.png"), QSize(), QIcon::Normal, QIcon::Off);
        edit1->setIcon(icon);
        edit1->setIconSize(QSize(40, 40));

        layout1->addWidget(edit1);

        combo1 = new QComboBox(verticalLayoutWidget);
        combo1->addItem(QString());
        combo1->addItem(QString());
        combo1->addItem(QString());
        combo1->addItem(QString());
        combo1->addItem(QString());
        combo1->addItem(QString());
        combo1->addItem(QString());
        combo1->addItem(QString());
        combo1->setObjectName(QString::fromUtf8("combo1"));
        combo1->setStyleSheet(QString::fromUtf8("                            QComboBox {\n"
"                                    font-family: Arial;\n"
"                                     font-weight:bold;\n"
"                                    font-size: 14px;\n"
"                                    color: #333333;\n"
"                                }\n"
"\n"
"                                QComboBox QAbstractItemView::item {\n"
"                                    font-family: Arial;\n"
"                                    font-weight:bold;\n"
"                                    font-size: 14px;\n"
"                                    color: #333333;\n"
"                                }\n"
"      "));

        layout1->addWidget(combo1);


        layout2->addLayout(layout1);

        scrollArea->setWidget(scrollAreaWidgetContents);
        frame_2 = new QFrame(cust_conf);
        frame_2->setObjectName(QString::fromUtf8("frame_2"));
        frame_2->setGeometry(QRect(40, 74, 471, 91));
        frame_2->setStyleSheet(QString::fromUtf8("border-radius:8px;\n"
"background-color: rgb(192, 191, 188);"));
        frame_2->setFrameShape(QFrame::StyledPanel);
        frame_2->setFrameShadow(QFrame::Raised);
        setname_pushButton = new QPushButton(frame_2);
        setname_pushButton->setObjectName(QString::fromUtf8("setname_pushButton"));
        setname_pushButton->setGeometry(QRect(260, 53, 89, 30));
        setname_pushButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"            background-color: #007bff;\n"
"            color: white;\n"
"            font-weight: bold;\n"
"            border-radius: 5px;\n"
"            font-size: 14px;\n"
"        }"));
        label_4 = new QLabel(frame_2);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(15, 11, 181, 30));
        label_4->setStyleSheet(QString::fromUtf8("font: 75 bold 12pt \"Ubuntu\";"));
        contact_name_lineEdit = new QLineEdit(frame_2);
        contact_name_lineEdit->setObjectName(QString::fromUtf8("contact_name_lineEdit"));
        contact_name_lineEdit->setGeometry(QRect(201, 12, 191, 30));
        contact_name_lineEdit->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        editButton_contact_name = new QPushButton(frame_2);
        editButton_contact_name->setObjectName(QString::fromUtf8("editButton_contact_name"));
        editButton_contact_name->setGeometry(QRect(394, 13, 37, 30));
        editButton_contact_name->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"border:none;\n"
"}"));
        editButton_contact_name->setIcon(icon);
        editButton_contact_name->setIconSize(QSize(40, 40));
        frame_2->raise();
        scrollArea->raise();
        ok->raise();
        cancel->raise();
        addMore->raise();
        label_2->raise();
        label_3->raise();
        frame->raise();
        gridLayoutWidget_2->raise();
        line->raise();

        retranslateUi(cust_conf);

        QMetaObject::connectSlotsByName(cust_conf);
    } // setupUi

    void retranslateUi(QDialog *cust_conf)
    {
        cust_conf->setWindowTitle(QCoreApplication::translate("cust_conf", "Dialog", nullptr));
        ok->setText(QCoreApplication::translate("cust_conf", "OK", nullptr));
        cancel->setText(QCoreApplication::translate("cust_conf", "Cancel", nullptr));
        addMore->setText(QCoreApplication::translate("cust_conf", "Add More", nullptr));
        label_2->setText(QCoreApplication::translate("cust_conf", "SELF FLIGHT", nullptr));
        label_3->setText(QCoreApplication::translate("cust_conf", "OTHER FLIGHT", nullptr));
        label->setText(QCoreApplication::translate("cust_conf", "Editing ", nullptr));
        fcr1->setText(QCoreApplication::translate("cust_conf", "FCR1 (3)", nullptr));
        fcr2->setText(QCoreApplication::translate("cust_conf", "FCR2 (4)", nullptr));
        gun1->setText(QCoreApplication::translate("cust_conf", "GUN1 (5)", nullptr));
        sr->setText(QCoreApplication::translate("cust_conf", "SR (2)", nullptr));
        ccu->setText(QCoreApplication::translate("cust_conf", "CCU (1)", nullptr));
        gun2->setText(QCoreApplication::translate("cust_conf", "GUN2 (6) ", nullptr));
        gun3->setText(QCoreApplication::translate("cust_conf", "GUN3 (7) ", nullptr));
        gun4->setText(QCoreApplication::translate("cust_conf", "GUN4 (8)", nullptr));
        flightID->setText(QCoreApplication::translate("cust_conf", "Flight ID", nullptr));
        edit1->setText(QString());
        combo1->setItemText(0, QCoreApplication::translate("cust_conf", "CCU", nullptr));
        combo1->setItemText(1, QCoreApplication::translate("cust_conf", "SR", nullptr));
        combo1->setItemText(2, QCoreApplication::translate("cust_conf", "FCR1", nullptr));
        combo1->setItemText(3, QCoreApplication::translate("cust_conf", "FCR2", nullptr));
        combo1->setItemText(4, QCoreApplication::translate("cust_conf", "GUN1", nullptr));
        combo1->setItemText(5, QCoreApplication::translate("cust_conf", "GUN2", nullptr));
        combo1->setItemText(6, QCoreApplication::translate("cust_conf", "GUN3", nullptr));
        combo1->setItemText(7, QCoreApplication::translate("cust_conf", "GUN4", nullptr));

        setname_pushButton->setText(QCoreApplication::translate("cust_conf", "Set", nullptr));
        label_4->setText(QCoreApplication::translate("cust_conf", "Contact Name :", nullptr));
        editButton_contact_name->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class cust_conf: public Ui_cust_conf {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CUST_CONF_H
