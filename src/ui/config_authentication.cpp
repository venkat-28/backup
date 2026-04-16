#include "config_authentication.h"
#include "ui_config_authentication.h"
#include<QMessageBox>
#include <QDebug>
#include <fstream>
#include "ciws_core.h"
//#include "jsoncpp/json/json.h"
#include<json/json.h>
#include<QFile>
#include <string.h>

config_authentication::config_authentication(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::config_authentication)
{
    ui->setupUi(this);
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
    connect(ui->pushButton_clear, &QPushButton::clicked, this, &config_authentication::clearLineEdit);
    QSize widgetSize(800, 480);
    QPoint widgetPosition(0, 0);
    setGeometry(QRect(widgetPosition, widgetSize));
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    show();
}

config_authentication::~config_authentication()
{
    delete ui;
}

void config_authentication::showAlert()
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Alert Box");
    msgBox.setText("INCORRECT PASSWORD");
    msgBox.setIcon(QMessageBox::Information);
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.setButtonText(QMessageBox::Ok, "Ok");
    QPoint parentCenter = this->geometry().center();
    QPoint msgBoxCenter = QPoint(250, 200);
    msgBox.move(this->mapToGlobal(msgBoxCenter));
    int ret = msgBox.exec();
    if (ret == QMessageBox::Ok)
    {
        qDebug("User clicked OK");
    }
}

void config_authentication::on_okButton_clicked()
{
    QFile configFile(config_path);
    if (!configFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "Failed to open the linphone.json file!" << endl;
        return;
    }
    QString fileContent = configFile.readAll();
    configFile.close();

    string jsonString = fileContent.toStdString();

    Json::Value configData;
    Json::CharReaderBuilder readerBuilder;
    string errs;

    istringstream jsonStream(jsonString);

    if (!Json::parseFromStream(readerBuilder, jsonStream, &configData, &errs))
    {
        qDebug() << "Failed to parse the JSON file: " << QString::fromStdString(errs) << endl;
        return;
    }

    qDebug() << "Successfully parsed JSON file!";
    const Json::Value user_config = configData["password"];
    string regProxy = user_config.asString();
    cout << "Password :"<<regProxy <<endl;
    if (data.compare(QString::fromStdString(regProxy))!=0)
    {
        showAlert();
        ui->text->clear();
        data.clear();
    }
    else
    {
        accept();
    }
}

void config_authentication::on_cancelButton_clicked()
{
    reject();
}

void config_authentication::appendToLineEdit(const QString &text)
{
    data.append(text);
    ui->text->insert("*");
}

void config_authentication::clearLineEdit()
{
    data.chop(1);
    qDebug() << "password:" <<data;
    ui->text->backspace();
}
