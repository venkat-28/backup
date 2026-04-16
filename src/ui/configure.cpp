
#include "configure.h"
#include "ui_configure.h"
#include "numpad_tab.h"
#include <QStyle>
#include <QDesktopWidget>
#include <QApplication>
#include <QScreen>
#include <QDebug>
#include <fstream>
//#include "jsoncpp/json/json.h"
  #include<json/json.h>
#include <string.h>
#include <QUdpSocket>
#include <password_change.h>
#include <record_settings.h>

configure::configure(Core *core, QWidget *parent) : QDialog(parent),
                                                    ui(new Ui::configure)
{
    ui->setupUi(this);
    core = core;
    QHash<QString, int> contacts;
    core->read_buddy_list(contacts);
    for (const auto &key : contacts.keys())
    {
        int index = contacts.value(key);
        QList<QString> ar = key.split('.');
        QString ip1;
        if (key.contains('@')) {
            ip1 = key.split('@').last();
        }
        switch (index)
        {
        case 0:
            ui->ccu->setText(ip1);
            break;
        case 1:
            ui->sr->setText(ip1);
            break;
        case 2:
            ui->fcr1->setText(ip1);
            break;
        case 3:
            ui->fcr2->setText(ip1);
            break;
        case 4:
            ui->gun1->setText(ip1);
            break;
        case 5:
            ui->gun2->setText(ip1);
            break;
        case 6:
            ui->gun3->setText(ip1);
            break;
        case 7:
            ui->gun4->setText(ip1);
            break;
        }
    }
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
    const Json::Value user_config = configData["current_user"];
    string regProxy = user_config["identity"].asString();
    string regProxyServer = user_config["sip_address"].asString();
    QList<QString> arr = QString::fromStdString(regProxy).split('.');
    size_t atPosition = regProxy.find('@');
    string afterAt;
    if (atPosition != string::npos) {
        afterAt = regProxy.substr(atPosition + 1);
        ui->ip_self->setText(QString::fromStdString(afterAt));
    }

    int comboIndex = -1;
    if (ui->ccu->text() == QString::fromStdString(afterAt)) {
        comboIndex = 0;
        enable_all();
        ui->label_ccu->setDisabled(true);
        ui->ccu->setDisabled(true);
        ui->editButton_ccu->setDisabled(true);
    }

    else if (ui->sr->text() == QString::fromStdString(afterAt))
    {
        comboIndex = 1;
        enable_all();
        ui->label_sr->setDisabled(true);
        ui->sr->setDisabled(true);
        ui->editButton_sr->setDisabled(true);
    }
    else if (ui->fcr1->text() == QString::fromStdString(afterAt))
    {
        comboIndex = 2;
        enable_all();
        ui->label_fcr1->setDisabled(true);
        ui->fcr1->setDisabled(true);
        ui->editButton_fcr1->setDisabled(true);
    }
    else if (ui->fcr2->text() == QString::fromStdString(afterAt))
    {
        comboIndex = 3;
        enable_all();
        ui->label_fcr2->setDisabled(true);
        ui->fcr2->setDisabled(true);
        ui->editButton_fcr2->setDisabled(true);
    }
    if (comboIndex != -1)
    {
        ui->comboBox->setCurrentIndex(comboIndex);
    }
    QObject::connect(ui->comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
                     this, &configure::onComboBoxSelectionChanged);
}

void configure::on_editButton_ipaddr_clicked()
{
    numpad_tab *numpad = new numpad_tab("IP Address", this);
    numpad->setGeometry(this->geometry());
    numpad->resize(this->size());
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ui->ip_self->setText(data);
    }
}

void configure::on_editButton_ccu_clicked()
{
    numpad_tab *numpad = new numpad_tab("CCU", this);
    numpad->setGeometry(this->geometry());
    numpad->showFullScreen();
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ui->ccu->setText(data);
    }
}

void configure::on_editButton_sr_clicked()
{
    numpad_tab *numpad = new numpad_tab("SR", this);
    numpad->setGeometry(this->geometry());
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ui->sr->setText(data);
    }
}
void configure::on_editButton_fcr1_clicked()
{
    numpad_tab *numpad = new numpad_tab("FCR1", this);
    numpad->setGeometry(this->geometry());
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ui->fcr1->setText(data);
    }
}
void configure::on_editButton_fcr2_clicked()
{
    numpad_tab *numpad = new numpad_tab("FCR2", this);
    numpad->setGeometry(this->geometry());
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ui->fcr2->setText(data);
    }
}
void configure::on_editButton_gun1_clicked()
{
    numpad_tab *numpad = new numpad_tab("GUN1", this);
    numpad->setGeometry(this->geometry());
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ui->gun1->setText(data);
    }
}
void configure::on_editButton_gun2_clicked()
{
    numpad_tab *numpad = new numpad_tab("GUN2", this);
    numpad->setGeometry(this->geometry());
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ui->gun2->setText(data);
    }
}
void configure::on_editButton_gun3_clicked()
{
    numpad_tab *numpad = new numpad_tab("GUN3", this);
    numpad->setGeometry(this->geometry());
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ui->gun3->setText(data);
    }
}
void configure::on_editButton_gun4_clicked()
{
    numpad_tab *numpad = new numpad_tab("GUN4", this);
    numpad->setGeometry(this->geometry());
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ui->gun4->setText(data);
    }
}

void configure::onComboBoxSelectionChanged(int index)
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
    const Json::Value user_config = configData["current_user"];
    std::string regProxy = user_config["identity"].asString();
    size_t atPosition = regProxy.find('@');
    QString baseIP;
    if (atPosition != std::string::npos) {
        std::string afterAt = regProxy.substr(atPosition + 1);
        QList<QString> ipParts = QString::fromStdString(afterAt).split('.');
        if (ipParts.size() >= 2) {
            baseIP = ipParts.at(0) + "." + ipParts.at(1) + ".";
        }
    }
    QComboBox *comboBox = qobject_cast<QComboBox *>(sender());
    if (comboBox)
    {
        if (comboBox->currentText() == "CCU")
        {
            enable_all();
            QString fullIP = ui->ccu->text();
            ui->ip_self->setText(fullIP);

            ui->ccu->setDisabled(true);
            ui->label_ccu->setDisabled(true);
            ui->editButton_ccu->setDisabled(true);
        }
        else if (comboBox->currentText() == "SR")
        {
            enable_all();
            QString fullIP =ui->sr->text();
            ui->ip_self->setText(fullIP);
            ui->sr->setDisabled(true);
            ui->label_sr->setDisabled(true);
            ui->editButton_sr->setDisabled(true);
        }
        else if (comboBox->currentText() == "FCR1")
        {
            enable_all();
            QString fullIP = ui->fcr1->text();
            ui->ip_self->setText(fullIP);
            ui->fcr1->setDisabled(true);
            ui->label_fcr1->setDisabled(true);
            ui->editButton_fcr1->setDisabled(true);
        }
        else if (comboBox->currentText() == "FCR2")
        {
            enable_all();
            QString fullIP = ui->fcr2->text();
            ui->ip_self->setText(fullIP);
            ui->fcr2->setDisabled(true);
            ui->label_fcr2->setDisabled(true);
            ui->editButton_fcr2->setDisabled(true);
        }
    }
}

void configure::enable_all()
{
    ui->ccu->setDisabled(false);
    ui->label_ccu->setEnabled(true);
    ui->editButton_ccu->setDisabled(false);
    ui->sr->setDisabled(false);
    ui->label_sr->setEnabled(true);
    ui->editButton_sr->setDisabled(false);
    ui->fcr1->setDisabled(false);
    ui->label_fcr1->setEnabled(true);
    ui->editButton_fcr1->setDisabled(false);
    ui->fcr2->setDisabled(false);
    ui->label_fcr2->setEnabled(true);
    ui->editButton_fcr2->setDisabled(false);
}

void configure::on_save_clicked()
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

    Json::Value &defaultHost = configData["default_host"];
    QString host = QString::fromStdString(defaultHost["present_host"].asString());
    QString hostServer = QString::fromStdString(defaultHost["host_server"].asString());

    Json::Value &contacts = configData["contacts"];
    contacts[0]["index"] = 0;
    contacts[0]["address"] = ("sip:user@"+ui->ccu->text()).toStdString();

    contacts[1]["index"] = 1;
    contacts[1]["address"] = ("sip:user@"+ ui->sr->text()).toStdString();

    contacts[2]["index"] = 2;
    contacts[2]["address"] = ("sip:user@"+ ui->fcr1->text()).toStdString();

    contacts[3]["index"] = 3;
    contacts[3]["address"] = ("sip:user@" + ui->fcr2->text()).toStdString();

    contacts[4]["index"] = 4;
    contacts[4]["address"] = ("sip:user@"+ ui->gun1->text()).toStdString();

    contacts[5]["index"] = 5;
    contacts[5]["address"] = ("sip:user@" + ui->gun2->text()).toStdString();

    contacts[6]["index"] = 6;
    contacts[6]["address"] = ("sip:user@" + ui->gun3->text()).toStdString();

    contacts[7]["index"] = 7;
    contacts[7]["address"] = ("sip:user@" + ui->gun4->text()).toStdString();

    Json::Value &current_user = configData["current_user"];
    QString ipPart = ui->ip_self->text() ;
    QList<QString> names= {"CCU","SR","FCR1","FCR2"};
    qDebug() << "ON_SAVE" << ipPart;
    current_user["identity"] = ("sip:user@"+ipPart).toStdString();
    current_user["sip_address"] = "sip:"+ipPart.toStdString();
    current_user["name"] = names.at(ui->comboBox->currentIndex()).toStdString();
    string name = names.at(ui->comboBox->currentIndex()).toStdString();
    string identity =(ipPart).toStdString();

    QFile outFile(config_path);
    if (!outFile.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        qDebug() << "Failed to open the JSON file for writing!" << endl;
        return;
    }
    QTextStream outStream(&outFile);
    outStream << QString::fromStdString(configData.toStyledString());
    outFile.close();

    string stateMessage = "IP_SET;"+name+":"+identity;
    cout<< "State Message :" <<stateMessage<<endl;
    QUdpSocket socket;
    QString hostAddress = "127.0.0.1";
    quint16 port = 9000;
    qint64 bytesWritten = socket.writeDatagram(stateMessage.c_str(), QHostAddress(hostAddress), port);
    if (bytesWritten == -1)
    {
        qDebug() << "Failed to send message via UDP!";
    }
    else
    {
        cout << "UDP message sent: " << stateMessage;
    }

    accept();
}

void configure::on_discard_clicked()
{
    reject();
}
configure::~configure()
{
    delete ui;
}

void configure::on_change_password_clicked()
{
    password_change *passwdauth = new password_change(this);
    passwdauth->setGeometry(this->geometry());
    passwdauth->setWindowFlags(Qt::FramelessWindowHint);
    passwdauth->exec();
}


void configure::on_record_settings_clicked()
{
    record_settings *rd = new record_settings(this);
    rd->setGeometry(this->geometry());
    rd->setWindowFlags(Qt::FramelessWindowHint);
    rd->exec();
}

