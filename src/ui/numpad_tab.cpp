#include "numpad_tab.h"
#include "ui_numpad_tab.h"
#include <QApplication>
#include <QDesktopWidget>
#include <QScreen>
#include <QGuiApplication>
#include <QMessageBox>

numpad_tab::numpad_tab(QString lineEdit, QWidget *parent) : QDialog(parent) ,
                                                            ui(new Ui::numpad_tab)
{
    ui->setupUi(this);
    ui->label->setText("EDITING "+lineEdit);
    connect(ui->pushButton_0, &QPushButton::clicked, this, [this]()
            { appendToLineEdit("0"); });
    connect(ui->pushButton_1, &QPushButton::clicked, this, [this]()
            { appendToLineEdit("1"); });
    connect(ui->pushButton_2, &QPushButton::clicked, this, [this]()
            { appendToLineEdit("2"); });
    connect(ui->pushButton_3, &QPushButton::clicked, this, [this]()
            { appendToLineEdit("3"); });
    connect(ui->pushButton_4, &QPushButton::clicked, this, [this]()
            { appendToLineEdit("4"); });
    connect(ui->pushButton_5, &QPushButton::clicked, this, [this]()
            { appendToLineEdit("5"); });
    connect(ui->pushButton_6, &QPushButton::clicked, this, [this]()
            { appendToLineEdit("6"); });
    connect(ui->pushButton_7, &QPushButton::clicked, this, [this]()
            { appendToLineEdit("7"); });
    connect(ui->pushButton_8, &QPushButton::clicked, this, [this]()
            { appendToLineEdit("8"); });
    connect(ui->pushButton_9, &QPushButton::clicked, this, [this]()
            { appendToLineEdit("9"); });
    connect(ui->pushButton_dot, &QPushButton::clicked, this, [this]()
            { appendToLineEdit("."); });
    connect(ui->pushButton_at, &QPushButton::clicked, this, [this]()
            { appendToLineEdit("@"); });
    connect(ui->pushButton_clear, &QPushButton::clicked, this, &numpad_tab::clearLineEdit);
    QSize widgetSize(1024, 600);
    QPoint widgetPosition(0, 0);
    setGeometry(QRect(widgetPosition, widgetSize));
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    show();
}

numpad_tab::~numpad_tab()
{
    delete ui;
}
QString numpad_tab::getData()
{
    return data;
}

void numpad_tab::showAlert()
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Alert Box");
    msgBox.setText("Each octet should be between 0 and 255!!");
    msgBox.setIcon(QMessageBox::Information);
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.setButtonText(QMessageBox::Ok, "Ok");
    QPoint parentCenter = this->geometry().center();
    QPoint msgBoxCenter = QPoint(200, 200);
    msgBox.move(this->mapToGlobal(msgBoxCenter));
    int ret = msgBox.exec();
    if (ret == QMessageBox::Ok)
    {
        qDebug("User clicked OK");
    }
}

void numpad_tab::on_okButton_clicked()
{
    data = ui->text->text();
    QStringList octets = data.split('.');

//    if (octets.size() != 4) {
//        showAlert();
//        return;
//    }

    bool ok;
    for (const QString &octet : octets) {
        int number = octet.toInt(&ok);
        if (!ok || number < 0 || number > 255) {
            showAlert();
            return;
        }
    }

    accept();
}


void numpad_tab::on_cancelButton_clicked()
{
    reject();
}

void numpad_tab::appendToLineEdit(const QString &text)
{
    ui->text->insert(text);
}

void numpad_tab::clearLineEdit()
{
    ui->text->backspace();
}
