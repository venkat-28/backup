/********************************************************************************
** Form generated from reading UI file 'configure.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CONFIGURE_H
#define UI_CONFIGURE_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_configure
{
public:
    QFrame *line;
    QLabel *label_2;
    QFrame *line_2;
    QLabel *label_5;
    QWidget *verticalLayoutWidget_2;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_8;
    QLabel *label_gun1;
    QLineEdit *gun1;
    QPushButton *editButton_gun1;
    QHBoxLayout *horizontalLayout_9;
    QLabel *label_gun2;
    QLineEdit *gun2;
    QPushButton *editButton_gun2;
    QHBoxLayout *horizontalLayout_10;
    QLabel *label_gun3;
    QLineEdit *gun3;
    QPushButton *editButton_gun3;
    QHBoxLayout *horizontalLayout_12;
    QLabel *label_gun4;
    QLineEdit *gun4;
    QPushButton *editButton_gun4;
    QPushButton *discard;
    QPushButton *save;
    QFrame *frame;
    QLabel *label;
    QWidget *horizontalLayoutWidget_3;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_sr;
    QLineEdit *sr;
    QPushButton *editButton_sr;
    QWidget *horizontalLayoutWidget_2;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_ccu;
    QLineEdit *ccu;
    QPushButton *editButton_ccu;
    QWidget *horizontalLayoutWidget_4;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_fcr1;
    QLineEdit *fcr1;
    QPushButton *editButton_fcr1;
    QWidget *horizontalLayoutWidget_5;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_fcr2;
    QLineEdit *fcr2;
    QPushButton *editButton_fcr2;
    QFrame *frame_2;
    QComboBox *comboBox_2;
    QLabel *label_4;
    QLineEdit *ip_self;
    QPushButton *editButton_ipaddr;
    QLabel *label_3;
    QComboBox *comboBox;
    QPushButton *change_password;
    QPushButton *record_settings;

    void setupUi(QWidget *configure)
    {
        if (configure->objectName().isEmpty())
            configure->setObjectName(QString::fromUtf8("configure"));
        configure->resize(1024, 600);
        configure->setMinimumSize(QSize(800, 480));
        configure->setMaximumSize(QSize(1024, 600));
        QFont font;
        font.setBold(true);
        font.setWeight(75);
        configure->setFont(font);
        line = new QFrame(configure);
        line->setObjectName(QString::fromUtf8("line"));
        line->setGeometry(QRect(-4, 34, 811, 21));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);
        label_2 = new QLabel(configure);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(355, 86, 331, 31));
        QFont font1;
        font1.setFamily(QString::fromUtf8("Ubuntu"));
        font1.setPointSize(18);
        font1.setBold(true);
        font1.setItalic(false);
        font1.setWeight(75);
        label_2->setFont(font1);
        label_2->setStyleSheet(QString::fromUtf8("font: 75 bold 18pt \"Ubuntu\";"));
        label_2->setAlignment(Qt::AlignCenter);
        line_2 = new QFrame(configure);
        line_2->setObjectName(QString::fromUtf8("line_2"));
        line_2->setGeometry(QRect(-10, 229, 1041, 20));
        line_2->setFrameShape(QFrame::HLine);
        line_2->setFrameShadow(QFrame::Sunken);
        label_5 = new QLabel(configure);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(131, 253, 161, 21));
        QFont font2;
        font2.setFamily(QString::fromUtf8("Ubuntu"));
        font2.setPointSize(16);
        font2.setBold(true);
        font2.setItalic(false);
        font2.setWeight(75);
        label_5->setFont(font2);
        label_5->setStyleSheet(QString::fromUtf8("font: bold 16pt \"Ubuntu\";"));
        label_5->setAlignment(Qt::AlignCenter);
        verticalLayoutWidget_2 = new QWidget(configure);
        verticalLayoutWidget_2->setObjectName(QString::fromUtf8("verticalLayoutWidget_2"));
        verticalLayoutWidget_2->setGeometry(QRect(581, 293, 271, 201));
        verticalLayout_2 = new QVBoxLayout(verticalLayoutWidget_2);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        label_gun1 = new QLabel(verticalLayoutWidget_2);
        label_gun1->setObjectName(QString::fromUtf8("label_gun1"));
        QFont font3;
        font3.setFamily(QString::fromUtf8("Ubuntu"));
        font3.setPointSize(12);
        font3.setBold(true);
        font3.setWeight(75);
        label_gun1->setFont(font3);

        horizontalLayout_8->addWidget(label_gun1);

        gun1 = new QLineEdit(verticalLayoutWidget_2);
        gun1->setObjectName(QString::fromUtf8("gun1"));
        gun1->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_8->addWidget(gun1);

        editButton_gun1 = new QPushButton(verticalLayoutWidget_2);
        editButton_gun1->setObjectName(QString::fromUtf8("editButton_gun1"));
        editButton_gun1->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"border:none;\n"
"}"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/image/icons8-edit-24.png"), QSize(), QIcon::Normal, QIcon::Off);
        editButton_gun1->setIcon(icon);
        editButton_gun1->setIconSize(QSize(40, 40));

        horizontalLayout_8->addWidget(editButton_gun1);


        verticalLayout_2->addLayout(horizontalLayout_8);

        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        label_gun2 = new QLabel(verticalLayoutWidget_2);
        label_gun2->setObjectName(QString::fromUtf8("label_gun2"));
        label_gun2->setFont(font3);

        horizontalLayout_9->addWidget(label_gun2);

        gun2 = new QLineEdit(verticalLayoutWidget_2);
        gun2->setObjectName(QString::fromUtf8("gun2"));
        gun2->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_9->addWidget(gun2);

        editButton_gun2 = new QPushButton(verticalLayoutWidget_2);
        editButton_gun2->setObjectName(QString::fromUtf8("editButton_gun2"));
        editButton_gun2->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"border:none;\n"
"}"));
        editButton_gun2->setIcon(icon);
        editButton_gun2->setIconSize(QSize(40, 40));

        horizontalLayout_9->addWidget(editButton_gun2);


        verticalLayout_2->addLayout(horizontalLayout_9);

        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setObjectName(QString::fromUtf8("horizontalLayout_10"));
        label_gun3 = new QLabel(verticalLayoutWidget_2);
        label_gun3->setObjectName(QString::fromUtf8("label_gun3"));
        label_gun3->setFont(font3);

        horizontalLayout_10->addWidget(label_gun3);

        gun3 = new QLineEdit(verticalLayoutWidget_2);
        gun3->setObjectName(QString::fromUtf8("gun3"));
        gun3->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_10->addWidget(gun3);

        editButton_gun3 = new QPushButton(verticalLayoutWidget_2);
        editButton_gun3->setObjectName(QString::fromUtf8("editButton_gun3"));
        editButton_gun3->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"border:none;\n"
"}"));
        editButton_gun3->setIcon(icon);
        editButton_gun3->setIconSize(QSize(40, 40));

        horizontalLayout_10->addWidget(editButton_gun3);


        verticalLayout_2->addLayout(horizontalLayout_10);

        horizontalLayout_12 = new QHBoxLayout();
        horizontalLayout_12->setObjectName(QString::fromUtf8("horizontalLayout_12"));
        label_gun4 = new QLabel(verticalLayoutWidget_2);
        label_gun4->setObjectName(QString::fromUtf8("label_gun4"));
        label_gun4->setFont(font3);

        horizontalLayout_12->addWidget(label_gun4);

        gun4 = new QLineEdit(verticalLayoutWidget_2);
        gun4->setObjectName(QString::fromUtf8("gun4"));
        gun4->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_12->addWidget(gun4);

        editButton_gun4 = new QPushButton(verticalLayoutWidget_2);
        editButton_gun4->setObjectName(QString::fromUtf8("editButton_gun4"));
        editButton_gun4->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"border:none;\n"
"}"));
        editButton_gun4->setIcon(icon);
        editButton_gun4->setIconSize(QSize(40, 40));

        horizontalLayout_12->addWidget(editButton_gun4);


        verticalLayout_2->addLayout(horizontalLayout_12);

        discard = new QPushButton(configure);
        discard->setObjectName(QString::fromUtf8("discard"));
        discard->setGeometry(QRect(816, 529, 140, 40));
        discard->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"            background-color: grey;\n"
"            color: white;\n"
"            font-weight: bold;\n"
"            border-radius: 5px;\n"
"            font-size: 14px;\n"
"        }"));
        save = new QPushButton(configure);
        save->setObjectName(QString::fromUtf8("save"));
        save->setGeometry(QRect(630, 529, 140, 40));
        save->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"            background-color: green;\n"
"            color: white;\n"
"            font-weight: bold;\n"
"            border-radius: 5px;\n"
"            font-size: 14px;\n"
"        }\n"
""));
        frame = new QFrame(configure);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setGeometry(QRect(0, -7, 1031, 81));
        frame->setStyleSheet(QString::fromUtf8("background-color: rgb(0, 32, 63);\n"
""));
        frame->setFrameShape(QFrame::StyledPanel);
        frame->setFrameShadow(QFrame::Raised);
        label = new QLabel(frame);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(375, 23, 291, 41));
        QFont font4;
        font4.setFamily(QString::fromUtf8("Ubuntu"));
        font4.setPointSize(24);
        font4.setBold(true);
        font4.setItalic(false);
        font4.setWeight(75);
        label->setFont(font4);
        label->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);\n"
"font: bold 24pt \"Ubuntu\";"));
        label->setAlignment(Qt::AlignCenter);
        horizontalLayoutWidget_3 = new QWidget(configure);
        horizontalLayoutWidget_3->setObjectName(QString::fromUtf8("horizontalLayoutWidget_3"));
        horizontalLayoutWidget_3->setGeometry(QRect(177, 351, 241, 42));
        horizontalLayout_3 = new QHBoxLayout(horizontalLayoutWidget_3);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(0, 0, 0, 0);
        label_sr = new QLabel(horizontalLayoutWidget_3);
        label_sr->setObjectName(QString::fromUtf8("label_sr"));
        label_sr->setFont(font3);

        horizontalLayout_3->addWidget(label_sr);

        sr = new QLineEdit(horizontalLayoutWidget_3);
        sr->setObjectName(QString::fromUtf8("sr"));
        sr->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_3->addWidget(sr);

        editButton_sr = new QPushButton(horizontalLayoutWidget_3);
        editButton_sr->setObjectName(QString::fromUtf8("editButton_sr"));
        editButton_sr->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"border:none;\n"
"}"));
        editButton_sr->setIcon(icon);
        editButton_sr->setIconSize(QSize(40, 40));

        horizontalLayout_3->addWidget(editButton_sr);

        horizontalLayoutWidget_2 = new QWidget(configure);
        horizontalLayoutWidget_2->setObjectName(QString::fromUtf8("horizontalLayoutWidget_2"));
        horizontalLayoutWidget_2->setGeometry(QRect(159, 293, 261, 42));
        horizontalLayout_2 = new QHBoxLayout(horizontalLayoutWidget_2);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        label_ccu = new QLabel(horizontalLayoutWidget_2);
        label_ccu->setObjectName(QString::fromUtf8("label_ccu"));
        label_ccu->setFont(font3);

        horizontalLayout_2->addWidget(label_ccu);

        ccu = new QLineEdit(horizontalLayoutWidget_2);
        ccu->setObjectName(QString::fromUtf8("ccu"));
        ccu->setCursor(QCursor(Qt::IBeamCursor));
        ccu->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_2->addWidget(ccu);

        editButton_ccu = new QPushButton(horizontalLayoutWidget_2);
        editButton_ccu->setObjectName(QString::fromUtf8("editButton_ccu"));
        editButton_ccu->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"border:none;\n"
"}"));
        editButton_ccu->setIcon(icon);
        editButton_ccu->setIconSize(QSize(40, 40));

        horizontalLayout_2->addWidget(editButton_ccu);

        horizontalLayoutWidget_4 = new QWidget(configure);
        horizontalLayoutWidget_4->setObjectName(QString::fromUtf8("horizontalLayoutWidget_4"));
        horizontalLayoutWidget_4->setGeometry(QRect(158, 401, 261, 51));
        horizontalLayout_5 = new QHBoxLayout(horizontalLayoutWidget_4);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalLayout_5->setContentsMargins(0, 0, 0, 0);
        label_fcr1 = new QLabel(horizontalLayoutWidget_4);
        label_fcr1->setObjectName(QString::fromUtf8("label_fcr1"));
        label_fcr1->setFont(font3);

        horizontalLayout_5->addWidget(label_fcr1);

        fcr1 = new QLineEdit(horizontalLayoutWidget_4);
        fcr1->setObjectName(QString::fromUtf8("fcr1"));
        fcr1->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_5->addWidget(fcr1);

        editButton_fcr1 = new QPushButton(horizontalLayoutWidget_4);
        editButton_fcr1->setObjectName(QString::fromUtf8("editButton_fcr1"));
        editButton_fcr1->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"border:none;\n"
"}"));
        editButton_fcr1->setIcon(icon);
        editButton_fcr1->setIconSize(QSize(40, 40));

        horizontalLayout_5->addWidget(editButton_fcr1);

        horizontalLayoutWidget_5 = new QWidget(configure);
        horizontalLayoutWidget_5->setObjectName(QString::fromUtf8("horizontalLayoutWidget_5"));
        horizontalLayoutWidget_5->setGeometry(QRect(158, 460, 261, 42));
        horizontalLayout_6 = new QHBoxLayout(horizontalLayoutWidget_5);
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        horizontalLayout_6->setContentsMargins(0, 0, 0, 0);
        label_fcr2 = new QLabel(horizontalLayoutWidget_5);
        label_fcr2->setObjectName(QString::fromUtf8("label_fcr2"));
        label_fcr2->setFont(font3);

        horizontalLayout_6->addWidget(label_fcr2);

        fcr2 = new QLineEdit(horizontalLayoutWidget_5);
        fcr2->setObjectName(QString::fromUtf8("fcr2"));
        fcr2->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_6->addWidget(fcr2);

        editButton_fcr2 = new QPushButton(horizontalLayoutWidget_5);
        editButton_fcr2->setObjectName(QString::fromUtf8("editButton_fcr2"));
        editButton_fcr2->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"border:none;\n"
"}"));
        editButton_fcr2->setIcon(icon);
        editButton_fcr2->setIconSize(QSize(40, 40));

        horizontalLayout_6->addWidget(editButton_fcr2);

        frame_2 = new QFrame(configure);
        frame_2->setObjectName(QString::fromUtf8("frame_2"));
        frame_2->setGeometry(QRect(155, 118, 641, 111));
        frame_2->setStyleSheet(QString::fromUtf8("background-color: rgb(143, 240, 164);\n"
"border-radius : 8px;"));
        frame_2->setFrameShape(QFrame::StyledPanel);
        frame_2->setFrameShadow(QFrame::Raised);
        comboBox_2 = new QComboBox(frame_2);
        comboBox_2->addItem(QString());
        comboBox_2->setObjectName(QString::fromUtf8("comboBox_2"));
        comboBox_2->setGeometry(QRect(245, 69, 99, 27));
        comboBox_2->setStyleSheet(QString::fromUtf8("QComboBox {\n"
"        font-family: Arial;\n"
"		 font-weight:bold;\n"
"        font-size: 14px;\n"
"        color: #333333;\n"
"		border-radius:0px;\n"
"		background-color: rgb(222, 221, 218);\n"
"    }\n"
"    \n"
"    QComboBox QAbstractItemView::item {\n"
"        font-family: Arial;\n"
"		 font-weight:bold;\n"
"        font-size: 14px;\n"
"        color: #333333;\n"
"    }\n"
"\n"
""));
        label_4 = new QLabel(frame_2);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(23, 63, 121, 39));
        label_4->setFont(font3);
        label_4->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        ip_self = new QLineEdit(frame_2);
        ip_self->setObjectName(QString::fromUtf8("ip_self"));
        ip_self->setGeometry(QRect(376, 19, 191, 27));
        QFont font5;
        font5.setPointSize(14);
        font5.setBold(true);
        font5.setWeight(75);
        ip_self->setFont(font5);
        ip_self->setCursor(QCursor(Qt::IBeamCursor));
        ip_self->setContextMenuPolicy(Qt::DefaultContextMenu);
        ip_self->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        editButton_ipaddr = new QPushButton(frame_2);
        editButton_ipaddr->setObjectName(QString::fromUtf8("editButton_ipaddr"));
        editButton_ipaddr->setGeometry(QRect(585, 21, 37, 27));
        editButton_ipaddr->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"border:none;\n"
"}"));
        editButton_ipaddr->setIcon(icon);
        editButton_ipaddr->setIconSize(QSize(40, 40));
        label_3 = new QLabel(frame_2);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(23, 15, 201, 39));
        label_3->setFont(font3);
        comboBox = new QComboBox(frame_2);
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->setObjectName(QString::fromUtf8("comboBox"));
        comboBox->setGeometry(QRect(245, 20, 99, 27));
        comboBox->setStyleSheet(QString::fromUtf8("QComboBox {\n"
"        font-family: Arial;\n"
"		 font-weight:bold;\n"
"        font-size: 14px;\n"
"        color: #333333;\n"
"		border-radius:0px;\n"
"		background-color: rgb(222, 221, 218);\n"
"    }\n"
"    \n"
"    QComboBox QAbstractItemView::item {\n"
"        font-family: Arial;\n"
"		 font-weight:bold;\n"
"        font-size: 14px;\n"
"        color: #333333;\n"
"    }\n"
"\n"
""));
        change_password = new QPushButton(configure);
        change_password->setObjectName(QString::fromUtf8("change_password"));
        change_password->setGeometry(QRect(810, 120, 201, 35));
        change_password->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"            background-color: #b71540;\n"
"            color: white;\n"
"            font-weight: bold;\n"
"            border-radius: 5px;\n"
"            font-size: 14px;\n"
"        }\n"
""));
        record_settings = new QPushButton(configure);
        record_settings->setObjectName(QString::fromUtf8("record_settings"));
        record_settings->setGeometry(QRect(810, 180, 201, 35));
        record_settings->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"            background-color: #1B9CFC;\n"
"            color: white;\n"
"            font-weight: bold;\n"
"            border-radius: 5px;\n"
"            font-size: 14px;\n"
"        }\n"
""));
        frame_2->raise();
        line->raise();
        label_2->raise();
        line_2->raise();
        label_5->raise();
        verticalLayoutWidget_2->raise();
        discard->raise();
        save->raise();
        frame->raise();
        horizontalLayoutWidget_3->raise();
        horizontalLayoutWidget_2->raise();
        horizontalLayoutWidget_4->raise();
        horizontalLayoutWidget_5->raise();
        change_password->raise();
        record_settings->raise();

        retranslateUi(configure);

        QMetaObject::connectSlotsByName(configure);
    } // setupUi

    void retranslateUi(QWidget *configure)
    {
        configure->setWindowTitle(QCoreApplication::translate("configure", "Form", nullptr));
        label_2->setText(QCoreApplication::translate("configure", "SYSTEM CONFIGURATION", nullptr));
        label_5->setText(QCoreApplication::translate("configure", "FLIGHT PEERS", nullptr));
        label_gun1->setText(QCoreApplication::translate("configure", "GUN1 IP:", nullptr));
        editButton_gun1->setText(QString());
        label_gun2->setText(QCoreApplication::translate("configure", "GUN2 IP:", nullptr));
        editButton_gun2->setText(QString());
        label_gun3->setText(QCoreApplication::translate("configure", "GUN3 IP:", nullptr));
        editButton_gun3->setText(QString());
        label_gun4->setText(QCoreApplication::translate("configure", "GUN4 IP:", nullptr));
        editButton_gun4->setText(QString());
        discard->setText(QCoreApplication::translate("configure", "DISCARD", nullptr));
        save->setText(QCoreApplication::translate("configure", "SAVE", nullptr));
        label->setText(QCoreApplication::translate("configure", "CONFIGURE", nullptr));
        label_sr->setText(QCoreApplication::translate("configure", "SR IP:", nullptr));
        editButton_sr->setText(QString());
        label_ccu->setText(QCoreApplication::translate("configure", "CCU IP: ", nullptr));
        editButton_ccu->setText(QString());
        label_fcr1->setText(QCoreApplication::translate("configure", "FCR1 IP:", nullptr));
        editButton_fcr1->setText(QString());
        label_fcr2->setText(QCoreApplication::translate("configure", "FCR2 IP:", nullptr));
        editButton_fcr2->setText(QString());
        comboBox_2->setItemText(0, QCoreApplication::translate("configure", "G711", nullptr));

        label_4->setText(QCoreApplication::translate("configure", "Codec:", nullptr));
        editButton_ipaddr->setText(QString());
        label_3->setText(QCoreApplication::translate("configure", "Current ACB IP :", nullptr));
        comboBox->setItemText(0, QCoreApplication::translate("configure", "CCU", nullptr));
        comboBox->setItemText(1, QCoreApplication::translate("configure", "SR", nullptr));
        comboBox->setItemText(2, QCoreApplication::translate("configure", "FCR1", nullptr));
        comboBox->setItemText(3, QCoreApplication::translate("configure", "FCR2", nullptr));

        change_password->setText(QCoreApplication::translate("configure", "Change Admin Password", nullptr));
        record_settings->setText(QCoreApplication::translate("configure", "Record Settings", nullptr));
    } // retranslateUi

};

namespace Ui {
    class configure: public Ui_configure {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CONFIGURE_H
