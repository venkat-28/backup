#include "cust_conf.h"
#include "ui_cust_conf.h"
//#include "jsoncpp/json/json.h"
#include<json/json.h>
#include "numpad_tab.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QStringList>
#include <QDebug>
#include "ciws_core.h"
#include "UpwardComboBox.h"
#include <QString>
#include <numpad_adpass_tab.h>

cust_conf::cust_conf(Core *cr, string cs, QWidget *parent) : QDialog(parent),
                                                             ui(new Ui::cust_conf)
{
    core = cr;
    ui->setupUi(this);
    currentSection = cs;
    ui->label->setText("Editing " + QString::fromStdString(currentSection));
    ui->frame_2->setVisible(false);
    names.append("CCU");
    names.append("SR");
    names.append("FCR1");
    names.append("FCR2");
    names.append("GUN1");
    names.append("GUN2");
    names.append("GUN3");
    names.append("GUN4");
    checkBoxes.append(ui->ccu);
    checkBoxes.append(ui->sr);
    checkBoxes.append(ui->fcr1);
    checkBoxes.append(ui->fcr2);
    checkBoxes.append(ui->gun1);
    checkBoxes.append(ui->gun2);
    checkBoxes.append(ui->gun3);
    checkBoxes.append(ui->gun4);
    flight_net.append(ui->ledit1);
    flight_combo.append(ui->combo1);
    flight_check.append(ui->flightID);

    core->read_buddy_list(IDs);
    core->read_ips(IPs);

    connect(ui->setname_pushButton, &QPushButton::clicked, this, &cust_conf::on_setname_pushButton_clicked);

    QFile configFile(config_path);
    if (!configFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        //        qDebug() << "Failed to open the linphone.json file!" << endl;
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
    host = QString::fromStdString(defaultHost["host"].asString());
    present_host = QString::fromStdString(defaultHost["present_host"].asString());

    auto proxies = core->accounts();
    for (auto proxy : proxies)
    {
        const LinphoneAddress *address = linphone_proxy_config_get_identity_address(proxy);
        if (IDs[QString(linphone_address_as_string(address))] == 0 && (IPs[IDs[QString(linphone_address_as_string(address))]] != (linphone_address_as_string(address))))
        {
            continue;
        }
        else
            checkBoxes.at(IDs[QString(linphone_address_as_string(address))])->setEnabled(false);
    }
    Json::Value settings = configData[currentSection];
    if (settings.isArray())
    {
        for (int i = 0; i < settings.size(); ++i)
        {
            checkBoxes.at(IDs[QString::fromStdString(settings[i].asString())])->setChecked(true);
        }
    }

    for (int i = 1; i <= 16; i++)
    {
        string str = "cust_conf";
        if (currentSection == str + std::to_string(i))
            populate_flights("flight_peers_" + std::to_string(i));
    }
//    ui->delete_pushButton->setVisible(false);
//    connect(ui->delete_pushButton, &QPushButton::clicked, this, [=]() {
//        QLayoutItem *item;
//        QVBoxLayout *parentLayout=ui->layout2;
//        while ((item = ui->layout1->takeAt(0)) != nullptr)
//        {
//            if (QWidget *widget = item->widget())
//            {
//                widget->deleteLater();
//            }
//            delete item;
//        }
//        if (parentLayout)
//        {
//            parentLayout->removeItem(ui->layout1);
//            delete ui->layout1;
//        }

//        flight_net.removeOne(ui->ledit1);
//        flight_combo.removeOne(ui->combo1);
//        flight_check.removeOne(ui->flightID);

//        count--;
//        if (count <= 7)
//            ui->addMore->setEnabled(true);
//    });

}

cust_conf::~cust_conf()
{
    delete ui;
}

QList<QString> cust_conf::getData() const
{
    return data;
}

void cust_conf::populate_flights(string fp)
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

    Json::Value settings = configData[fp];
    if (settings.isArray())
    {
        for (int i = 0; i < settings.size(); ++i)
        {
            if (count > 7)
            {
                ui->addMore->setDisabled(true);
                break;
            }

            QString temp = QString::fromStdString(settings[i].asString());
            QList<QString> str = temp.split(".");

            if (i == 0)
            {
                ui->ledit1->setText(str.at(0));
                ui->combo1->setCurrentIndex(str.at(1).toInt());
                ui->flightID->setChecked(true);
            }
            else
            {
                QCheckBox *newCheckBox = new QCheckBox(this);
                QLineEdit *newLineEdit1 = new QLineEdit(this);
                QPushButton *newButton1 = new QPushButton(this);

                newButton1->setIcon(QIcon(":/image/icons8-edit-24.png"));
                newButton1->setIconSize(QSize(40,40));
                newButton1->setStyleSheet(R"(QPushButton{
                                              border:none;
                                              })");
                connect(newButton1, &QPushButton::clicked, [this, newLineEdit1]()
                        { on_editing_clicked(newLineEdit1); });

                QFont font("Times New Roman", 14);
                newCheckBox->setStyleSheet(
                    "QCheckBox {"
                    "    padding-right: 18px;"
                    "    font: 63 14pt 'Times New Roman';"
                    "}"
                    "QCheckBox::indicator:checked {"
                    "    image: url(:/image/checkbox-svgrepo-com.svg);"
                    "    width: 20px;"
                    "    height: 20px;"
                    "}"
                    "QCheckBox::indicator:unchecked {"
                    "    image: url(:/image/checkbox-unchecked-svgrepo-com.svg);"
                    "    width: 18px;"
                    "    height: 18px;"
                    "}");
                newCheckBox->setText("Flight ID");
                newCheckBox->setFont(font);
                newCheckBox->setChecked(true);
                newLineEdit1->setText(str[0]);

                UpwardComboBox *newCombo = new UpwardComboBox(this);
                for (int i = 0; i < names.size(); i++)
                {
                    newCombo->addItem(names.at(i));
                }
                newCombo->setCurrentIndex(str[1].toInt());
                newCombo->setStyleSheet(
                    "QComboBox {"
                    "font-family: Arial;"
                    "font-weight:bold;"
                    "font-size: 14px;"
                    "color: #333333;"
                    "}"
                    "QComboBox QAbstractItemView::item {"
                    "font-family: Arial;"
                    "font-weight:bold;"
                    "font-size: 14px;"
                    "color: #333333;"
                    "}");

//                QPushButton *deleteButton = new QPushButton("Delete", this);
//                deleteButton->setStyleSheet("background-color: red; color:white; font: bold 14pt 'Times New Roman';");

                QHBoxLayout *newLayout = new QHBoxLayout();
                newLayout->addWidget(newCheckBox);
                newLayout->addWidget(newLineEdit1);
                newLayout->addWidget(newButton1);
                newLayout->addWidget(newCombo);
//                newLayout->addWidget(deleteButton);

                QVBoxLayout *parentLayout = ui->layout2;
                if (parentLayout)
                {
                    parentLayout->addLayout(newLayout, 0);
                }

                flight_net.append(newLineEdit1);
                flight_combo.append(newCombo);
                flight_check.append(newCheckBox);
                count++;

//                connect(deleteButton, &QPushButton::clicked, this, [=]() {
//                    QLayoutItem *item;
//                    while ((item = newLayout->takeAt(0)) != nullptr)
//                    {
//                        if (QWidget *widget = item->widget())
//                        {
//                            widget->deleteLater();
//                        }
//                        delete item;
//                    }
//                    if (parentLayout)
//                    {
//                        parentLayout->removeItem(newLayout);
//                        delete newLayout;
//                    }

//                    flight_net.removeOne(newLineEdit1);
//                    flight_combo.removeOne(newCombo);
//                    flight_check.removeOne(newCheckBox);

//                    count--;
//                    if (count <= 7)
//                        ui->addMore->setEnabled(true);
//                });
            }
        }
    }
}




void cust_conf::on_addMore_clicked()
{
    if (count > 7)
    {
        ui->addMore->setDisabled(true);
        return;
    }
    QCheckBox *newCheckBox = new QCheckBox("Flight ID", this);
    QLineEdit *newLineEdit1 = new QLineEdit(this);
    QPushButton *newButton1 = new QPushButton(this);
//    QPushButton *deleteButton = new QPushButton("Delete", this);
//    deleteButton->setStyleSheet("background-color: red; color:white; font: bold 14pt 'Times New Roman';");

    newButton1->setIcon(QIcon(":/image/icons8-edit-24.png"));
    newButton1->setIconSize(QSize(40,40));
    newButton1->setStyleSheet(R"(QPushButton{
                                  border:none;
                                  })");
    newCheckBox->setStyleSheet(
        "QCheckBox {"
        "    padding-right: 18px;"
        "    font: 63 14pt 'Times New Roman';"
        "}"
        "QCheckBox::indicator:checked {"
        "    image: url(:/image/checkbox-svgrepo-com.svg);"
        "    width: 20px;"
        "    height: 20px;"
        "}"
        "QCheckBox::indicator:unchecked {"
        "    image: url(:/image/checkbox-unchecked-svgrepo-com.svg);"
        "    width: 18px;"
        "    height: 18px;"
        "}");
    connect(newButton1, &QPushButton::clicked, [this, newLineEdit1]()
            { on_editing_clicked(newLineEdit1); });
    UpwardComboBox *newComboBox = new UpwardComboBox(this);
    newComboBox->addItems({"CCU", "SR", "FCR1", "FCR2", "GUN1", "GUN2", "GUN3", "GUN4"});
    QHBoxLayout *newLayout = new QHBoxLayout();
    QFont font("Times New Roman", 14);
    count++;
    newLayout->addWidget(newCheckBox);
    newLayout->addWidget(newLineEdit1);
    newLayout->addWidget(newButton1);
    newLayout->addWidget(newComboBox);
//    newLayout->addWidget(deleteButton);
    newCheckBox->setFont(font);
    QVBoxLayout *parentLayout = ui->layout2;
    if (parentLayout)
    {
        parentLayout->addLayout(newLayout, 0);
    }
//    connect(deleteButton, &QPushButton::clicked, this, [=]() {
//        int index = flight_check.indexOf(newCheckBox);
//        if (index != -1) {
//            flight_check.removeAt(index);
//            flight_net.removeAt(index);
//            flight_combo.removeAt(index);
//        }

//        while (newLayout->count() > 0) {
//            QLayoutItem *item = newLayout->takeAt(0);
//            if (item->widget()) {
//                item->widget()->deleteLater();
//            }
//            delete item;
//        }
//        parentLayout->removeItem(newLayout);
//        delete newLayout;

//        count--;
//        ui->addMore->setEnabled(true);
//    });


    flight_net.append(newLineEdit1);
    flight_combo.append(newComboBox);
    flight_check.append(newCheckBox);
}



void cust_conf::on_editing_clicked(QLineEdit *ld)
{
    numpad_tab *numpad = new numpad_tab("EDITING", this);
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ld->setText(data);
    }
}

void cust_conf::on_edit1_clicked()
{
    numpad_tab *numpad = new numpad_tab("EDITING", this);
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ui->ledit1->setText(data);
    }
}

void cust_conf::save_other_flights()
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
    qDebug() << "Successfully parsed JSON file config";
    for (int i = 1; i <= 16; i++)
    {
        if (currentSection.compare("cust_conf" + std::to_string(i)) == 0)
        {
            Json::Value &settings = configData["flight_peers_" + std::to_string(i)];
            settings.clear();
            for (int i = 0; i < flight_check.size(); i++)
            {
                if (flight_check.at(i)->isChecked() && flight_net.at(i)->text().size() != 0)
                {
                    QString value = QString("%2.%3").arg(flight_net.at(i)->text(),
                                                         QString::number(flight_combo.at(i)->currentIndex()));
                    qDebug() << " Value : " << value ;
                    Json::Value jsonValue = Json::Value(value.toStdString());
                    settings.append(jsonValue);
                }
            }
            if (configFile.open(QIODevice::WriteOnly | QIODevice::Text))
            {
                QTextStream outStream(&configFile);
                outStream << QString::fromStdString(configData.toStyledString());
                configFile.close();
            }
            else
            {
                qDebug() << "Failed to write to the JSON file";
            }
        }
    }
}

void cust_conf::on_ok_clicked()
{
    save_other_flights();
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
    Json::Value &settings = configData[currentSection];
    settings.clear();
    for (int i = 0; i < checkBoxes.size(); ++i)
    {
        if (checkBoxes[i]->isChecked())
        {
            data.append(IPs[i]);
            Json::Value jsonValue = Json::Value(IPs[i].toStdString());
            settings.append(jsonValue);
            qDebug() << settings.size();
        }
    }
    if (configFile.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream outStream(&configFile);
        outStream << QString::fromStdString(configData.toStyledString());
        configFile.close();
    }
    else
    {
        qDebug() << "Failed to write to the JSON file";
    }

    for (int i = 0; i < flight_check.size(); i++)
    {
        if (flight_check[i]->isChecked() && flight_net.at(i)->text().size() != 0)
        {
            QString ip = present_host + flight_net.at(i)->text();
            int k = flight_combo.at(i)->currentIndex();
            QList<QString> str = IPs[k].split(".");
            ip = ip +"." + str.last();
            data.append(ip);
        }
    }
    accept();
}

void cust_conf::on_cancel_clicked()
{
    reject();
}

void cust_conf::on_setname_pushButton_clicked()
{
    QString name = ui->contact_name_lineEdit->text().trimmed();
        if (!name.isEmpty())
        {
            // Update JSON file
            QFile configFile(config_path);
            if (configFile.open(QIODevice::ReadOnly | QIODevice::Text))
            {
                QString fileContent = configFile.readAll();
                configFile.close();

                Json::Value root;
                Json::CharReaderBuilder readerBuilder;
                std::string errs;
                std::istringstream s(fileContent.toStdString());
                if (Json::parseFromStream(readerBuilder, s, &root, &errs))
                {
                    root["custom_names"][currentSection.c_str()] = name.toStdString();

                    // Write back
                    QFile outFile(config_path);
                    if (outFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate))
                    {
                        Json::StreamWriterBuilder writer;
                        std::string updated = Json::writeString(writer, root);
                        outFile.write(QString::fromStdString(updated).toUtf8());
                        outFile.close();
                    }
                }
            }

            emit nameChanged(currentSection.c_str(), name);
            accept();
        }
}

void cust_conf::on_editButton_contact_name_clicked()
{
    numpad_adpass_tab *numpad = new numpad_adpass_tab("CONTACT NAME", this);
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ui->contact_name_lineEdit->setText(data);
    }
}

