#include "numpad.h"
#include "ui_numpad.h"
#include <QWidget>
#include <QDebug>
#include <QMenu>
#include "ui/numpad_tab.h"
#include <QStack>
#include <QDialog>
#include <QListWidget>
#include <QUdpSocket>
#include <QDir>
#include <stdio.h>
#include <QMessageBox>
#include "accountpreferences.h"
#include "ciws_core.h"
#include <QTimer>
#include <QPropertyAnimation>
#include <QPainter>
#include <QStandardItemModel>
#include <QTransform>
#include <QScreen>
#include <ui/UpwardComboBox.h>
#include <configure.h>
#include <config_authentication.h>
#include <QVBoxLayout>
#include <memory>
#include <QProcess>
#include "cust_conf.h"
#include <fstream>
//#include "jsoncpp/json/json.h"
#include<json/json.h>
#include <string.h>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <vector>
#include <unordered_set>
#include <QSpacerItem>
#include <stdlib.h>
#include <QHostAddress>
#include <pthread.h>
#include <QGraphicsProxyWidget>
#include <QGraphicsScene>

using namespace std;

enum
{
    PAD_DOT = '.',
    PAD_AT = '@',
};

Numpad::Numpad(QWidget *parent) : QWidget(parent),
                                  ui(new Ui::Numpad),
                                  core(new Core(this))
{
    //forwarderProcess = nullptr;

    setAttribute(Qt::WA_AcceptTouchEvents);
    ui->setupUi(this);
    loadCustomCheckboxNames();
    ui->hang->setEnabled(false);
    ui->slider->setRange(0, 100);
    ui->slider->setValue(100);
    ui->volume_Label->setText(QString::number(ui->slider->value())+"%");
    ui->volume->setIcon(QIcon(":/image/speaker on-modified.png"));
    connect(core, &Core::call_state_emitter, this, &Numpad::call_state_reciver);

    connect(ui->slider, &QSlider::valueChanged, this, &Numpad::setSystemVolume);
    connect(ui->custconf1, &QPushButton::clicked, this, [this]()
            {
        int index=0;
        string conf_list="cust_conf1";
        cust_conf_click(index,conf_list); });
    connect(ui->custconf2, &QPushButton::clicked, this, [this]()
            {
        int index=1;
        string conf_list="cust_conf2";
        cust_conf_click(index,conf_list); });
    connect(ui->custconf3, &QPushButton::clicked, this, [this]()
            {
        int index=2;
        string conf_list="cust_conf3";
        cust_conf_click(index,conf_list); });
    connect(ui->custconf4, &QPushButton::clicked, this, [this]()
            {
        int index=3;
        string conf_list="cust_conf4";
        cust_conf_click(index,conf_list); });
    connect(ui->custconf5, &QPushButton::clicked, this, [this]()
            {
        int index=4;
        string conf_list="cust_conf5";
        cust_conf_click(index,conf_list); });
    connect(ui->custconf6, &QPushButton::clicked, this, [this]()
            {
        int index=5;
        string conf_list="cust_conf6";
        cust_conf_click(index,conf_list); });
    connect(ui->custconf7, &QPushButton::clicked, this, [this]()
            {
        int index=6;
        string conf_list="cust_conf7";
        cust_conf_click(index,conf_list); });
    connect(ui->custconf8, &QPushButton::clicked, this, [this]()
            {
        int index=7;
        string conf_list="cust_conf8";
        cust_conf_click(index,conf_list); });
    connect(ui->custconf9, &QPushButton::clicked, this, [this]()
            {
        int index=8;
        string conf_list="cust_conf9";
        cust_conf_click(index,conf_list); });
    connect(ui->custconf10, &QPushButton::clicked, this, [this]()
            {
        int index=9;
        string conf_list="cust_conf10";
        cust_conf_click(index,conf_list); });
    connect(ui->custconf11, &QPushButton::clicked, this, [this]()
            {
        int index=10;
        string conf_list="cust_conf11";
        cust_conf_click(index,conf_list); });
    connect(ui->custconf12, &QPushButton::clicked, this, [this]()
            {
        int index=11;
        string conf_list="cust_conf12";
        cust_conf_click(index,conf_list); });
    connect(ui->custconf13, &QPushButton::clicked, this, [this]()
            {
        int index=12;
        string conf_list="cust_conf13";
        cust_conf_click(index,conf_list); });
    connect(ui->custconf14, &QPushButton::clicked, this, [this]()
            {
        int index=13;
        string conf_list="cust_conf14";
        cust_conf_click(index,conf_list); });
    connect(ui->custconf15, &QPushButton::clicked, this, [this]()
            {
        int index=14;
        string conf_list="cust_conf15";
        cust_conf_click(index,conf_list); });
    connect(ui->custconf16, &QPushButton::clicked, this, [this]()
            {
        int index=15;
        string conf_list="cust_conf16";
        cust_conf_click(index,conf_list); });
    checkBoxes.append(ui->ccu);
    checkBoxes.append(ui->sr);
    checkBoxes.append(ui->fcr1);
    checkBoxes.append(ui->fcr2);
    checkBoxes.append(ui->gun1);
    checkBoxes.append(ui->gun2);
    checkBoxes.append(ui->gun3);
    checkBoxes.append(ui->gun4);
    checkBoxes.append(ui->custconf1_check);
    checkBoxes.append(ui->custconf2_check);
    checkBoxes.append(ui->custconf3_check);
    checkBoxes.append(ui->custconf4_check);
    checkBoxes.append(ui->custconf5_check);
    checkBoxes.append(ui->custconf6_check);
    checkBoxes.append(ui->custconf7_check);
    checkBoxes.append(ui->custconf8_check);
    checkBoxes.append(ui->custconf9_check);
    checkBoxes.append(ui->custconf10_check);
    checkBoxes.append(ui->custconf11_check);
    checkBoxes.append(ui->custconf12_check);
    checkBoxes.append(ui->custconf13_check);
    checkBoxes.append(ui->custconf14_check);
    checkBoxes.append(ui->custconf15_check);
    checkBoxes.append(ui->custconf16_check);
    checkBoxes.append(ui->flightID);

    QFile configFile(config_path);
    if (!configFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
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
    core->read_ips(IPs);
    core->read_buddy_list_conf(IDs,IPs,custom_conference_list);
    core->read_buddy_list(IDs);
    qDebug() << IPs;
    const Json::Value default_host = configData["default_host"];
    host = default_host["host"].asString().c_str();
    present_host = default_host["present_host"].asString().c_str();


    initialise();
    connect(ui->hang, &QPushButton::clicked, this, &Numpad::call_off);
    ui->buttonPlus->setVisible(false);
    ui->buttonMinus->setVisible(false);
    ui->volume_Label->setVisible(false);
//    ui->version_info->setVisible(false);
    //connect(ui->buttonPlus, &QPushButton::clicked, this, &Numpad::increaseVolume);
    //connect(ui->buttonMinus, &QPushButton::clicked, this, &Numpad::decreaseVolume);

    setupSlidingWindow();
    if (pthread_create(&peerStatusThread, nullptr, &Numpad::staticThreadFunction_peer_status, this) != 0) {
            qWarning() << "Failed to create peer status thread";
        }else{
        qDebug() << "Thread created successfully!";
    }
}

void Numpad::daemon_peer_status() {
    while (true) {
        qDebug() << "Starting a new round of IP checks...";

        QSet<QString> temp = core->isSipAddressInCall();
        QVector<QString> ipList;

        // Collect all IPs that need to be checked
        for (const QString &sipFormat : IPs) {
            if (!set.contains(sipFormat) && !temp.contains(sipFormat)) {
                QStringList parts = sipFormat.split('@');
                if (parts.size() > 1) {
                    QString ipAddress = parts.last();
                    ipList.append(ipAddress);
                }
            }
        }

        // Ping all IPs one by one
        for (const QString &ip : ipList) {
            IPS_mutex.lock();
            append_ipcheck_id(ip);  // Call function to check IP and update UI
            IPS_mutex.unlock();
        }

        qDebug() << "All IPs checked. Sleeping for 60 seconds...";
        std::this_thread::sleep_for(std::chrono::seconds(60));
    }
}


void Numpad :: monitor_config_file_changes(Numpad *c){
    while (1)
    {
        char value;
        fstream file;
        file.open(file_name, ios::in | ios::out);

        if (!file.is_open()) {
            cerr << "Error opening file." << endl;
        }

        file.seekp(0, std::ios::beg);
        file.get(value);
        if(value=='0'){
            core->read_buddy_list(IDs);
            core->read_ips(IPs);
            file.seekp(0, std::ios::beg);
            file.put('-1');
        }
        file.close();
        sleep(1);
    }
}
void Numpad::setupSlidingWindow() {
    panelVisible = false;   // FIX 3: explicit init — guard in toggleSlidingWindow depends on this
    slidingPanel = new QFrame(this);
    slidingPanel->setFixedWidth(210);
    slidingPanel->setFixedHeight(490);
    slidingPanel->setStyleSheet("background-color: lightgray;");
    slidingPanel->move(-210, 110);

    QLabel *label1 = new QLabel("ON CALL", slidingPanel);
    label1->setAlignment(Qt::AlignCenter);
    label1->setStyleSheet("font: 50 bold 15pt 'Times New Roman';");

    listView = new QListView(slidingPanel);
    model = new QStandardItemModel(this);
    listView->setStyleSheet(
        "QListView {"
        "   border: 1px solid rgb(0, 32, 63);"
        "   border-radius: 5px;"
        "   padding: 5px;"
        "   background-color: #f5f5f5;"
        "}"
        "QListView::item {"
        "    color: white;"
        "    background-color: orange;"
        "    border: 1px solid lightgray;"
        "    padding: 5px;"
        "    font: 12pt 'Times New Roman';"
        "}"
    );
    listView->setModel(model);

    QVBoxLayout *panelLayout = new QVBoxLayout(slidingPanel);
    panelLayout->setContentsMargins(15, 10, 15, 10);
    panelLayout->addWidget(label1);
    panelLayout->addWidget(listView);

    slidingPanel->setLayout(panelLayout);

    animation = new QPropertyAnimation(slidingPanel, "geometry");
    animation->setDuration(400);
}

void Numpad::call_on() {
    toggleSlidingWindow(true);
}

void Numpad::call_off() {
    toggleSlidingWindow(false);
}

void Numpad::toggleSlidingWindow(bool open) {
    // FIX 3: Guard against redundant animation calls.
    // Without this, double call_off() from on_hang_clicked() + LinphoneCallEnd
    // causes the panel to animate closed from an already-closed position,
    // getting stuck at -panelWidth/2 and appearing frozen.
    if (panelVisible == open)
        return;

    int panelWidth = slidingPanel->width();

    if (open) {
        animation->setStartValue(QRect(-panelWidth, 110, panelWidth, 390));
        animation->setEndValue(QRect(0, 110, panelWidth, 390));
    } else {
        animation->setStartValue(QRect(0, 110, panelWidth, 390));
        animation->setEndValue(QRect(-panelWidth, 110, panelWidth, 390));
    }

    animation->start();
    panelVisible = open;
}

void Numpad::append_id(QString str) {
    QStandardItem *item = new QStandardItem();

    if (IPs[IDs[str]].compare(str) != 0) {
        QList<QString> list = str.split(".");
        item->setText("FLIGHT-" + list.at(2));
    } else {
        item->setText(checkBoxes.at(IDs[str])->text());
    }

    item->setFlags(item->flags() & ~Qt::ItemIsEditable);
    if(model->rowCount()==0){
        call_on();
    }
    model->appendRow(item);

    listView->setIconSize(QSize(10, 10));
}

void Numpad::remove_id(QString str) {
    qDebug() << "REMOVING ID";

    for (int row = 0; row < model->rowCount(); ++row) {
        QStandardItem *item = model->item(row);
        QString itemText = item->text();

        if (IPs[IDs[str]] != str) {
            QList<QString> list = str.split(".");
            QString temp = "FLIGHT-" + list.at(2);
            if (item && temp == itemText) {
                model->removeRow(row);
                break;
            }
        } else {
            if (item && checkBoxes.at(IDs[str])->text() == itemText) {
                model->removeRow(row);
                break;
            }
        }
    }
}

void Numpad::setSystemVolume(int value)
{
    QString command = "amixer set \"Mono DAC\" " + QString::number(value) + "%";
    QProcess::execute(command);
    ui->volume_Label->setText(QString::number(value)+"%");
    if (value == 0)
        ui->volume->setIcon(QIcon(":/image/speaker off-modified.png"));
    else
        ui->volume->setIcon(QIcon(":/image/speaker on-modified.png"));
}

void Numpad::increaseVolume()
{
    int currentValue = ui->slider->value();
    int newValue = qMin(currentValue + 20, 100);  // Max volume 100%
    ui->slider->setValue(newValue);
    setSystemVolume(newValue);
}

void Numpad::decreaseVolume()
{
    int currentValue = ui->slider->value();
    int newValue = qMax(currentValue - 20, 0);  // Min volume 0%
    ui->slider->setValue(newValue);
    setSystemVolume(newValue);
}


void Numpad::initialise()
{
    display_logs();
    auto proxies = core->accounts();
    setupProxyList();
    set.clear();
    for (auto proxy : proxies)
    {
        const LinphoneAddress *address = linphone_proxy_config_get_identity_address(proxy);
        set.insert(QString(linphone_address_as_string(address)));
        if (IDs[QString(linphone_address_as_string(address))] == 0 && (IPs[IDs[QString(linphone_address_as_string(address))]] != (linphone_address_as_string(address))))
        {
            continue;
        }
        else
            checkBoxes.at(IDs[QString(linphone_address_as_string(address))])->setEnabled(false);
    }
    qDebug() << set;
}

Numpad::~Numpad()
{
    delete ui;
}

void Numpad::push(int n)
{
    if (n >= 0 && n <= 9)
    {
        n += '0';
    }
    if ((n >= '0' && n <= '9') || (n == PAD_DOT || n == PAD_AT))
    {
        QString text = ui->uri->text();
        text += n;
        ui->uri->setText(text);
    }
}

void Numpad::on_pushButton_clear_clicked()
{
    ui->uri->backspace();
}

void Numpad::on_pushButton_0_clicked()
{
    push(0);
}

void Numpad::on_pushButton_1_clicked()
{
    push(1);
}

void Numpad::on_pushButton_2_clicked()
{
    push(2);
}

void Numpad::on_pushButton_3_clicked()
{
    push(3);
}

void Numpad::on_pushButton_4_clicked()
{
    push(4);
}

void Numpad::on_pushButton_5_clicked()
{
    push(5);
}

void Numpad::on_pushButton_6_clicked()
{
    push(6);
}

void Numpad::on_pushButton_7_clicked()
{
    push(7);
}

void Numpad::on_pushButton_8_clicked()
{
    push(8);
}

void Numpad::on_pushButton_9_clicked()
{
    push(9);
}

void Numpad::on_pushButton_aster_clicked()
{
    push(PAD_DOT);
}

void Numpad::on_pushButton_sharp_clicked()
{
    push(PAD_AT);
}

void Numpad::on_configure_clicked()
{
    config_authentication *configauth = new config_authentication(this);
    configauth->setGeometry(this->geometry());
    configauth->setWindowFlags(Qt::FramelessWindowHint);
    if (configauth->exec() == QDialog::Accepted)
    {
        configure *configWidget = new configure(core, this);
        configWidget->setGeometry(this->geometry());
        configWidget->setWindowFlags(Qt::FramelessWindowHint);
        configWidget->exec();
        core->read_buddy_list(IDs);
        core->read_ips(IPs);
        core->update_changes();
        set.clear();
        enableButtons();
        setupProxyList();
        if(hasIncomingCall){
            ui->hang->setEnabled(true);
        }
    }
}

//void Numpad::display_logs()
//{
//    QFile jsonFile(callLogsFilePath);
//    if (!jsonFile.open(QIODevice::ReadOnly | QIODevice::Text))
//    {
//        qWarning() << "Could not open JSON file for reading";
//        return;
//    }

//    QByteArray jsonData = jsonFile.readAll();
//    jsonFile.close();

//    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData);
//    if (jsonDoc.isNull() || !jsonDoc.isArray())
//    {
//        qWarning() << "Failed to parse JSON data";
//        return;
//    }

//    QJsonArray logArray = jsonDoc.array();
//    ui->tableWidget->setRowCount(0);
//    ui->tableWidget->setColumnWidth(0,140);
//    ui->tableWidget->setColumnWidth(1,135);
//    ui->tableWidget->setColumnWidth(2,125);
//    ui->tableWidget->verticalHeader()->setVisible(false);

//    for (int index = logArray.size() - 1; index >= 0; --index)
//    {
//        const QJsonValue &value = logArray[index];
//        if (value.isObject())
//        {
//            QJsonObject logEntry = value.toObject();
//            QString line[4];
//            line[0] = logEntry["Call ID"].toString();
//            line[1] = logEntry["type"].toString();
//            line[2] = logEntry["timestamp"].toString();
//            line[3] = logEntry["duration"].toString();

//            int newRow = ui->tableWidget->rowCount();
//            ui->tableWidget->insertRow(newRow);

//            for (int i = 0; i < 4; ++i)
//            {
//                QTableWidgetItem *newItem;
//                if (i == 0)
//                {
//                    if (IPs[IDs[line[i]]].compare(line[i]) == 0)
//                        newItem = new QTableWidgetItem(checkBoxes.at(IDs[line[i]])->text());
//                    else
//                    {
//                        QList<QString> str = line[i].split(".");
//                        newItem = new QTableWidgetItem(str.at(str.size() - 2) + "." + str.last());
//                    }
//                }
//                else if (i == 1)
//                {
//                    if (line[3] == "00:00")
//                    {
//                        if (line[i] == "Incoming")
//                        {
//                            newItem = new QTableWidgetItem("Missed Call");
//                        }
//                        else
//                        {
//                            newItem = new QTableWidgetItem("Rejected");
//                        }
//                    }
//                    else
//                        newItem = new QTableWidgetItem(line[i]);
//                    if (newItem->text() == "Outgoing")
//                    {
//                        newItem->setIcon(QIcon(":/image/iconizer-out.svg"));
//                    }
//                    else if (newItem->text() == "Incoming")
//                    {
//                        newItem->setIcon(QIcon(":/image/iconizer-incoming.svg"));
//                    }
//                    else if (newItem->text() == "Missed Call")
//                    {
//                        newItem->setIcon(QIcon(":/image/iconizer-missed_call.svg"));
//                    }
//                    else if (newItem->text() == "Rejected")
//                    {
//                        newItem->setIcon(QIcon(":/image/iconizer-term.svg"));
//                    }
//                }
//                else
//                    newItem = new QTableWidgetItem(line[i]);
//                newItem->setFlags(newItem->flags() & ~Qt::ItemIsEditable);
//                newItem->setTextAlignment(Qt::AlignCenter);
//                newItem->setFont(QFont("Times New Roman", 9));
//                ui->tableWidget->setItem(newRow, i, newItem);
//            }
//        }
//        else
//        {
//            qDebug() << "Malformed log entry:" << value.toString();
//        }
//    }
//}

void Numpad::display_logs()
{
    QFile jsonFile(callLogsFilePath);
    if (!jsonFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qWarning() << "Could not open JSON file for reading";
        return;
    }

    QByteArray jsonData = jsonFile.readAll();
    jsonFile.close();

    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData);
    if (jsonDoc.isNull() || !jsonDoc.isArray())
    {
        qWarning() << "Failed to parse JSON data";
        return;
    }

    QJsonArray logArray = jsonDoc.array();
    ui->tableWidget->setRowCount(0);
    ui->tableWidget->setColumnWidth(0,140);
    ui->tableWidget->setColumnWidth(1,135);
    ui->tableWidget->setColumnWidth(2,125);
    ui->tableWidget->verticalHeader()->setVisible(false);

    for (int index = logArray.size() - 1; index >= 0; --index)
    {
        const QJsonValue &value = logArray[index];
        if (value.isObject())
        {
            QJsonObject logEntry = value.toObject();
            QString line[4];
            line[0] = logEntry["Call ID"].toString();
            line[1] = logEntry["type"].toString();
            line[2] = logEntry["timestamp"].toString();
            line[3] = logEntry["duration"].toString();

            int newRow = ui->tableWidget->rowCount();
            ui->tableWidget->insertRow(newRow);

            // Check for conference call
            if (line[0] == "Conference Call")
            {
                // Special handling for Conference Call
                QTableWidgetItem *newItem = new QTableWidgetItem("Conference Call");
                newItem->setFlags(newItem->flags() & ~Qt::ItemIsEditable);
                newItem->setTextAlignment(Qt::AlignCenter);
                newItem->setFont(QFont("Times New Roman", 9));
                ui->tableWidget->setItem(newRow, 0, newItem);

                // Set other columns (type, timestamp, duration) for conference call
                for (int i = 1; i < 4; ++i)
                {
                    QTableWidgetItem *newItem = new QTableWidgetItem(line[i]);
                    newItem->setFlags(newItem->flags() & ~Qt::ItemIsEditable);
                    newItem->setTextAlignment(Qt::AlignCenter);
                    newItem->setFont(QFont("Times New Roman", 9));
                    ui->tableWidget->setItem(newRow, i, newItem);
                }
            }
            else
            {
                // Handling individual calls
                for (int i = 0; i < 4; ++i)
                {
                    QTableWidgetItem *newItem;
                    if (i == 0)
                    {
                        // Normal calls: handle IPs or individual IDs
                        if (IPs[IDs[line[i]]].compare(line[i]) == 0)
                            newItem = new QTableWidgetItem(checkBoxes.at(IDs[line[i]])->text());
                        else
                        {
                            QList<QString> str = line[i].split(".");
                            newItem = new QTableWidgetItem(str.at(str.size() - 2) + "." + str.last());
                        }
                    }
                    else if (i == 1)
                    {
                        if (line[3] == "00:00:00")
                        {
                            if (line[i] == "Incoming")
                            {
                                newItem = new QTableWidgetItem("Missed Call");
                            }
                            else
                            {
                                newItem = new QTableWidgetItem("Rejected");
                            }
                        }
                        else
                            newItem = new QTableWidgetItem(line[i]);

                        if (newItem->text() == "Outgoing")
                        {
                            newItem->setIcon(QIcon(":/image/iconizer-out.svg"));
                        }
                        else if (newItem->text() == "Incoming")
                        {
                            newItem->setIcon(QIcon(":/image/iconizer-incoming.svg"));
                        }
                        else if (newItem->text() == "Missed Call")
                        {
                            newItem->setIcon(QIcon(":/image/iconizer-missed_call.svg"));
                        }
                        else if (newItem->text() == "Rejected")
                        {
                            newItem->setIcon(QIcon(":/image/iconizer-term.svg"));
                        }
                    }
                    else
                    {
                        newItem = new QTableWidgetItem(line[i]);
                    }

                    newItem->setFlags(newItem->flags() & ~Qt::ItemIsEditable);
                    newItem->setTextAlignment(Qt::AlignCenter);
                    newItem->setFont(QFont("Times New Roman", 9));
                    ui->tableWidget->setItem(newRow, i, newItem);
                }
            }
        }
        else
        {
            qDebug() << "Malformed log entry:" << value.toString();
        }
    }
}

void Numpad::write_logs()
{
    QList<QString> a = core->last_call_log_fetch();
    QJsonObject logEntry;

    // Detect if it's a conference call
    if (a.contains("Conference Call")) {
        logEntry["Call ID"] = "Conference Call";
        logEntry["type"] = a.at(1);
        logEntry["timestamp"] = a.at(2);
        logEntry["duration"] = a.at(3);
    } else {
        // Handle individual calls, especially multiple IDs if necessary
        for (int i = 0; i < a.size(); ++i) {
            logEntry["Call ID"] = a.at(0);  // Adjust if needed for multiple IDs
            logEntry["type"] = a.at(1);
            logEntry["timestamp"] = a.at(2);
            logEntry["duration"] = a.at(3);
        }
    }

    QFile jsonFile(callLogsFilePath);
    QJsonArray logArray;

    if (jsonFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QByteArray jsonData = jsonFile.readAll();
        jsonFile.close();

        QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData);
        if (!jsonDoc.isNull() && jsonDoc.isArray()) {
            logArray = jsonDoc.array();
        }
    }

    logArray.append(logEntry);

    if (jsonFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QJsonDocument newDoc(logArray);
        jsonFile.write(newDoc.toJson());
        jsonFile.close();
        display_logs();  // Ensure logs are updated
    } else {
        qWarning() << "Could not open Call Log file for writing";
    }
}



//void Numpad::write_logs()
//{
//    QList<QString> a = core->last_call_log_fetch();
//    QJsonObject logEntry;
//    logEntry["Call ID"] = a.at(0);
//    logEntry["type"] = a.at(1);
//    logEntry["timestamp"] = a.at(2);
//    logEntry["duration"] = a.at(3);
//    QFile jsonFile(callLogsFilePath);
//    QJsonArray logArray;
//    if (jsonFile.open(QIODevice::ReadOnly | QIODevice::Text))
//    {
//        QByteArray jsonData = jsonFile.readAll();
//        jsonFile.close();

//        QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData);
//        if (!jsonDoc.isNull() && jsonDoc.isArray())
//        {
//            logArray = jsonDoc.array();
//        }
//    }
//    logArray.append(logEntry);
//    if (jsonFile.open(QIODevice::WriteOnly | QIODevice::Text))
//    {
//        QJsonDocument newDoc(logArray);
//        jsonFile.write(newDoc.toJson());
//        jsonFile.close();
//        display_logs();
//    }
//    else
//    {
//        qWarning() << "Could not open Call Log file for writing";
//    }
//}

LinphoneProxyConfig *Numpad::getCurrentSelectedProxy()
{
    auto proxies = core->accounts();
    int index = ui->account_lineEdit->text().toInt();

    if (proxies.size())
    {
          ui->label_2->setText(linphone_proxy_config_get_identity(proxies.at(index)));
          return proxies.at(index);
    }
    else
        return NULL;
}

void Numpad::setupProxyList()
{
    auto proxies = core->accounts();
    ui->account_lineEdit->clear();
    if (proxies.size() > 0)
    {
        QPixmap pix = QPixmap(22, 22);
        pix.fill(QColor("green"));
        QIcon icon(pix);
        for (auto proxy : proxies)
        {
            QString identity = linphone_proxy_config_get_identity(proxy);
            set.insert(identity);
            if (IDs[identity] == 0 && IPs[IDs[identity]] != (identity))
            {
                continue;
            }
            auto checkbox = checkBoxes.value(IDs[identity]);
            for(int i=0;i<8;i++){
                QCheckBox *ch = checkBoxes.at(i);
                QString str=ch->text();
                QList<QString> list=str.split("(");
                ch->setText(list.at(0));
                ch->setStyleSheet(R"(
                    QCheckBox {
                        color: #00203F;
                        padding-left: 25px;
                        font: 63 bold 14pt "Times New Roman";
                    }
                    QCheckBox::indicator:checked {
                        image: url(:/image/checkbox-svgrepo-com.svg);
                        width: 20px;
                        height: 20px;
                    }

                    QCheckBox::indicator:unchecked {
                        image: url(:/image/icon_uncheck.svg);
                        width: 18px;
                        height: 18px;
                    }
                )");
            }
            if (checkbox)
            {
                QString checkboxName = checkbox->text();
                ui->account_lineEdit->setText(checkboxName);
                checkbox->setText(checkboxName+"( Self )");
                checkbox->setEnabled(false);
                checkbox->setStyleSheet(R"(
                    QCheckBox {
                        color: purple;
                        padding-left: 25px;
                        font: 63 bold 14pt "Times New Roman";
                    }

                    QCheckBox::indicator:checked {
                        imagsete: url(:/image/checkbox-svgrepo-com.svg);
                        width: 20px;
                        height: 20px;
                    }

                    QCheckBox::indicator:unchecked {
                        image: url(:/image/plain_icon_uncheck.svg);
                        width: 18px;
                        height: 18px;
                    }
                )");
            }
            for(int i=8;i<24;i++){
                QCheckBox *ch = checkBoxes.at(i);
                ch->setStyleSheet(R"(
                    QCheckBox {
                        color: #00203F;
                        padding-left: 25px;
                        font: 63 14pt "Times New Roman";
                    }

                    QCheckBox::indicator:checked {
                        image: url(:/image/checkbox-svgrepo-com.svg);
                        width: 20px;
                        height: 20px;
                    }

                    QCheckBox::indicator:unchecked {
                        image: url(:/image/icon_uncheck.svg);
                        width: 18px;
                        height: 18px;
                    }
                )");
            }
            checkBoxes.at(24)->setStyleSheet(R"(
                QCheckBox {
                    color: #00203F;
                    padding-left: 25px;
                    font: 63 bold 14pt "Times New Roman";
                }

                QCheckBox::indicator:checked {
                    image: url(:/image/checkbox-svgrepo-com.svg);
                    width: 20px;
                    height: 20px;
                }

                QCheckBox::indicator:unchecked {
                    image: url(:/image/icon_uncheck.svg);
                    width: 18px;
                    height: 18px;
                }
            )");
        }
    }
    else
    {
        ui->account_lineEdit->setDisabled(true);
    }
}

void Numpad::on_ptt_call_clicked()
{
    ptt_var = true;
    ptt_triggered();
    on_call_clicked();
}

void Numpad::ptt_triggered()
{
    QString stateMessage = ptt_var ? "PTT_ON" : "PTT_OFF";
    QUdpSocket socket;
    QString hostAddress = "127.0.0.1";
    quint16 port = 8080;
    qint64 bytesWritten = socket.writeDatagram(stateMessage.toUtf8(), QHostAddress(hostAddress), port);
    if (bytesWritten == -1)
    {
        qDebug() << "Failed to send message via UDP!";
    }
    else
    {
        qDebug() << "UDP message sent: " << stateMessage;
    }
}

void Numpad::on_call_clicked()
{
    if (hasIncomingCall)
    {
        core->accept_call();
        hasIncomingCall = false;
    }
    else
    {
        int k = 0;
        vector<string> conference_list;
        unordered_set<string> conference_set;
        for (int i = 1; i <= 16; i++)
        {
            string temp1 = "custconf" + to_string(i) + "_check";
            string temp2 = "custconf" + to_string(i);
            QWidget *confWidget1 = this->findChild<QWidget *>(QString::fromStdString(temp1));
            QCheckBox *check = qobject_cast<QCheckBox *>(confWidget1);
            QWidget *confWidget2 = this->findChild<QWidget *>(QString::fromStdString(temp2));
            QPushButton *button = qobject_cast<QPushButton *>(confWidget2);

            if (check->isChecked())
            {
                qDebug()<<"Checked";
                for(const auto &i:custom_conference_list){
                    for(const auto &j:i){
                        cout<< j;
                    }
                }
                if (custom_conference_list[i - 1].size() != 0)
                {
                    check->setStyleSheet(R"(
                        QCheckBox {
                            color: green;
                            padding-left: 25px;
                            font: 63 14pt "Times New Roman";
                        }

                        QCheckBox::indicator:checked {
                            image: url(:/image/checkbox-svgrepo-com.svg);
                            width: 20px;
                            height: 20px;
                        }

                        QCheckBox::indicator:unchecked {
                            image: url(:/image/icon_uncheck.svg);
                            width: 18px;
                            height: 18px;
                        }
                    )");
                    conference_list.insert(conference_list.end(), custom_conference_list[i - 1].begin(), custom_conference_list[i - 1].end());
                    check->setEnabled(false);
                    button->setEnabled(false);
                }
            }
        }
        if (ui->flightID->isChecked())
        {
            QString ip = present_host + ui->ledit->text();
            int k = ui->combo->currentIndex();
            QList<QString> str = IPs[k].split(".");
//            ip = ip + "." + str.at(str.size() - 2) + "." + str.last();
            ip = ip + "." + str.last();
            if (validate(ip))
            {
                ui->flightID->setStyleSheet(R"(
                    QCheckBox {
                        color: green;
                        padding-left: 25px;
                        font: 63 14pt "Times New Roman";
                    }

                    QCheckBox::indicator:checked {
                        image: url(:/image/checkbox-svgrepo-com.svg);
                        width: 20px;
                        height: 20px;
                    }

                    QCheckBox::indicator:unchecked {
                        image: url(:/image/icon_uncheck.svg);
                        width: 18px;
                        height: 18px;
                    }
                )");
                ui->flightID->setEnabled(false);
                conference_list.push_back(ip.toStdString().c_str());
            }
        }
        if (ui->uri->text() != "")
        {
            bool ok;
            QString str = ui->uri->text();
            int value = str.toInt(&ok);
            if (ok && value > 0 && value < 9)
            {
                if (!checkBoxes.at(value - 1)->isChecked())
                {
                    conference_list.push_back(IPs[value - 1].toStdString().c_str());
                    checkBoxes.at(value - 1)->setDisabled(true);
                }
            }
            else
            {
                QList<QString> ips = str.split(".");
                if (ips.size() == 4)
                {
                    bool ch = true;
                    for (QString temp : ips)
                    {
                        int value = temp.toInt(&ok);
                        if (!ok || value == 0 || value > 255)
                        {
                            ch = false;
                            break;
                        }
                    }
                    if (ch)
                    {
                        conference_list.push_back("sip:" + str.toStdString());
                    }
                    else
                    {
                        ui->label_2->setText("Invalid Address");
                        QTimer::singleShot(1000, this, [this]()
                                           { ui->label_2->setText(""); });
                        return;
                    }
                }
                else
                {
                    ui->label_2->setText("Invalid Address");
                    QTimer::singleShot(1000, this, [this]()
                                       { ui->label_2->setText(""); });
                    return;
                }
            }
        }

        for (int i = 0; i < 8; i++)
        {
            QCheckBox *temp = checkBoxes.at(i);
            if (temp->isChecked())
            {
                temp->setStyleSheet(R"(
                    QCheckBox {
                        color: green;
                        padding-left: 25px;
                        font: 63 bold 14pt "Times New Roman";
                    }

                    QCheckBox::indicator:checked {
                        image: url(:/image/checkbox-svgrepo-com.svg);
                        font: 63 bold 14pt "Times New Roman";
                        width: 20px;
                        height: 20px;
                    }

                    QCheckBox::indicator:unchecked {
                        image: url(:/image/icon_uncheck.svg);
                        width: 18px;
                        height: 18px;
                    }
                )");
                if (validate(IPs[i]))
                {
                    temp->setEnabled(false);
                    conference_list.push_back(IPs[i].toStdString().c_str());
                }
                else
                {
                    ui->label_2->setText("Invalid Address");
                    QTimer::singleShot(1000, this, [this]()
                                       { ui->label_2->setText(""); });
                    return;
                }
                temp->setEnabled(false);
            }
        }
        for (string str : conference_list)
        {
            qDebug() << QString::fromStdString(str) << "{";
            conference_set.insert(str);
        }
        conference_list.clear();
        for (string str : conference_set)
        {
            qDebug() << QString::fromStdString(str);
            conference_list.push_back(str);
        }
        if (conference_list.size() == 1)
        {
            if (core->makeCall(QString::fromStdString(conference_list[0])))
            {
                QString str;
                if (IPs[IDs[QString::fromStdString(conference_list[0])]] != QString::fromStdString(conference_list[0]))
                    str = "Calling to " + QString::fromStdString(conference_list[0]);
                else
                    str = "Calling to " + checkBoxes.at(IDs[QString::fromStdString(conference_list[0])])->text();
                ui->label_2->setText(str);
            }
        }
        else
        {
            if (core->creat_conference(conference_list))
            {
                ui->label_2->setText("Conference Call");
            }
            else
            {
                if (conference_list.size() == 0)
                {
                    ui->label_2->setText("EMPTY LIST");
                }
                else
                {
                    ui->label_2->setText("Error in Conference");
                    core->terminate_call();
                    enableButtons();
                }
                QTimer::singleShot(1000, this, [this]()
                                   { ui->label_2->setText(""); });
            }
        }
    }
    ui->uri->clear();
}

bool Numpad::validate(QString str)
{
    QList<QString> arr = str.split(".");
    if (arr.size() != 4)
    {
        return false;
    }
    else
    {
        bool ok;
        for (int i = 1; i < arr.size(); i++)
        {
            int value = arr[i].toInt(&ok);
            if (!ok || value == 0 || value > 255)
            {
                return false;
            }
        }
        if (arr[0].contains('@'))
        {
            QString first_part = arr[0].split("@").last();
            int value = first_part.toInt(&ok);
            if (!ok || value == 0 || value > 255)
            {
                return false;
            }
        }
        else
        {
            QString first_part = arr[0].split(":").last();
            int value = first_part.toInt(&ok);
            if (!ok || value == 0 || value > 255)
            {
                return false;
            }
        }
    }
    return true;
}
/*
void Numpad::on_hang_clicked()
{
    enableButtons();
    ui->label_2->setText("");
    count = 0;
    if (!core->is_in_conference())
    {
        qDebug() << "TERMINATION";
        core->terminate_call();
    }
    else
    {
        qDebug() << "CONF TERMINATION";
        core->terminate_conference();
    }
}
*/

void Numpad::on_hang_clicked()
{
    // FIX 3: If hang button is already disabled (e.g. call already ended and
    // LinphoneCallEnd handler already reset the UI), do nothing.
    // This prevents a second call to enableButtons()/call_off() which causes
    // the sliding window animation to mis-fire and the UI to appear frozen.
    if (!ui->hang->isEnabled())
        return;

    enableButtons();
    ui->label_2->setText("");
    count = 0;

    if (core->is_in_conference())
    {
        core->terminate_conference();
    }
    else
    {
        core->terminate_call();
    }

    // Only animate closed if the panel is actually open right now.
    if (panelVisible) {
        model->clear();
        call_off();
    }
}

void Numpad::disableButtons()
{
    ui->pushButton_0->setEnabled(false);
    ui->pushButton_1->setEnabled(false);
    ui->pushButton_2->setEnabled(false);
    ui->pushButton_3->setEnabled(false);
    ui->pushButton_4->setEnabled(false);
    ui->pushButton_5->setEnabled(false);
    ui->pushButton_6->setEnabled(false);
    ui->pushButton_7->setEnabled(false);
    ui->pushButton_8->setEnabled(false);
    ui->pushButton_9->setEnabled(false);
    ui->pushButton_aster->setEnabled(false);
    ui->pushButton_sharp->setEnabled(false);
    ui->hang->setEnabled(true);
    ui->configure->setDisabled(true);
}
void Numpad::enableButtons()
{
    ui->pushButton_0->setEnabled(true);
    ui->pushButton_1->setEnabled(true);
    ui->pushButton_2->setEnabled(true);
    ui->pushButton_3->setEnabled(true);
    ui->pushButton_4->setEnabled(true);
    ui->pushButton_5->setEnabled(true);
    ui->pushButton_6->setEnabled(true);
    ui->pushButton_7->setEnabled(true);
    ui->pushButton_8->setEnabled(true);
    ui->pushButton_9->setEnabled(true);
    ui->pushButton_aster->setEnabled(true);
    ui->pushButton_sharp->setEnabled(true);
    ui->call->setEnabled(true);
    ui->ptt_call->setEnabled(true);
    ui->hang->setEnabled(false);
    ui->configure->setEnabled(true);
    ui->custconf1->setEnabled(true);
    ui->custconf2->setEnabled(true);
    ui->custconf3->setEnabled(true);
    ui->custconf4->setEnabled(true);
    ui->custconf5->setEnabled(true);
    ui->custconf6->setEnabled(true);
    ui->custconf7->setEnabled(true);
    ui->custconf8->setEnabled(true);
    ui->custconf9->setEnabled(true);
    ui->custconf10->setEnabled(true);
    ui->custconf11->setEnabled(true);
    ui->custconf12->setEnabled(true);
    ui->custconf13->setEnabled(true);
    ui->custconf14->setEnabled(true);
    ui->custconf15->setEnabled(true);
    ui->flightID->setEnabled(true);
    ui->custconf16->setEnabled(true);
    int k = 0;
    checkBoxes[8]->setEnabled(true);
    checkBoxes[9]->setEnabled(true);
    for (int i=0;i<8;i++)
    {
        QCheckBox *temp = checkBoxes.at(i);
        if (!set.contains(IPs[k]))
        {
            if(temp->isChecked()) temp->setChecked(false);
            temp->setEnabled(true);
            temp->setStyleSheet(R"(
                QCheckBox {
                    color: #00203F;
                    padding-left: 25px;
                    font: 63 bold 14pt "Times New Roman";
                }

                QCheckBox::indicator:checked {
                    image: url(:/image/checkbox-svgrepo-com.svg);
                    width: 20px;
                    height: 20px;
                }

                QCheckBox::indicator:unchecked {
                    image: url(:/image/icon_uncheck.svg);
                    width: 18px;
                    height: 18px;
                }
            )");
        }
        k++;
    }
    for (int i=8;i<24;i++)
    {
        QCheckBox *temp = checkBoxes.at(i);
        if(temp->isChecked()) temp->setChecked(false);
        temp->setEnabled(true);
        temp->setStyleSheet(R"(
            QCheckBox {
                color: #00203F;
                padding-left: 25px;
                font: 63 14pt "Times New Roman";
            }

            QCheckBox::indicator:checked {
                image: url(:/image/checkbox-svgrepo-com.svg);
                width: 20px;
                height: 20px;
            }

            QCheckBox::indicator:unchecked {
                image: url(:/image/icon_uncheck.svg);
                width: 18px;
                height: 18px;
            }
        )");
    }
    checkBoxes.at(24)->setStyleSheet(R"(
            QCheckBox {
                color: #00203F;
                padding-left: 25px;
                font: 63 bold 14pt "Times New Roman";
            }

            QCheckBox::indicator:checked {
                image: url(:/image/checkbox-svgrepo-com.svg);
                width: 20px;
                height: 20px;
            }

            QCheckBox::indicator:unchecked {
                image: url(:/image/icon_uncheck.svg);
                width: 18px;
                height: 18px;
            }
        )");
    if(checkBoxes.at(24)->isChecked()) checkBoxes.at(24)->setChecked(false);
}

void Numpad::on_call_end(const char *addr)
{
    QString temp;
    if (timer != nullptr && count == 0)
    {
        timer->stop();
        delete timer;
        timer = nullptr;
        elapsedTime = 0;
        ui->label->setText("");
    }
    if (core->check_final_call())
    {
        enableButtons();
        ui->label_5->setText("CALL");
        ui->ptt_label->setText("PTT CALL");
        if (IPs[IDs[QString(addr)]] != QString(addr))
            ui->label_2->setText("Call Ended - " + QString(addr));
        else
            ui->label_2->setText("Call Ended - " + checkBoxes.at(IDs[QString(addr)])->text());
        QTimer::singleShot(1000, this, [this]()
                           { ui->label_2->setText(""); });
    }
    else
    {
        temp = ui->label_2->text();
        if (IPs[IDs[QString(addr)]] != QString(addr))
            ui->label_2->setText("Call Ended - " + QString(addr));
        else
            ui->label_2->setText("Call Ended - " + checkBoxes.at(IDs[QString(addr)])->text());
        QTimer::singleShot(1000, this, [this, temp]()
                           { ui->label_2->setText(temp); });
        qDebug() << "TEMP VALUE" << temp;
        qDebug() << "Call state: End";
    }
}

void Numpad::on_call_decline(const char *addr)
{
    QString temp;
    if (timer != nullptr && count == 0)
    {
        timer->stop();
        delete timer;
        timer = nullptr;
        elapsedTime = 0;
        ui->label->setText("");
    }
    if (core->check_final_call())
    {
        enableButtons();
        ui->label_5->setText("CALL");
        ui->ptt_label->setText("PTT CALL");
        if (IPs[IDs[QString(addr)]] != QString(addr))
            ui->label_2->setText("Network Busy - " + QString(addr));
        else
            ui->label_2->setText("Network Busy - " + checkBoxes.at(IDs[QString(addr)])->text());
        QTimer::singleShot(1000, this, [this]()
                           { ui->label_2->setText(""); });
    }
    else
    {
        if (IPs[IDs[QString(addr)]] != QString(addr))
            ui->label_2->setText("Network Busy - " + QString(addr));
        else
            ui->label_2->setText("Network Busy - " + checkBoxes.at(IDs[QString(addr)])->text());
        QTimer::singleShot(1000, this, [this]()
                           { ui->label_2->setText("Conference Call"); });
    }
}
/*
void Numpad::get_state(LinphoneCallState state, const char *addr, const char *message)
{
    switch (state)
    {
    case LinphoneCallIncomingReceived:
        if (core->get_no_calls() > 1)
        {
            income = true;
            core->terminate_incoming();
            break;
        }
        append_id(QString(addr));
        ui->label_5->setText("ANSWER");
        ui->ptt_label->setText("PTT ANSWER");
        {
            // FIX 2: Use the same IP-fallback resolution as on_call() so that
            // the incoming label always shows a contact name, never a raw SIP URL.
            QString addrStr(addr);
            QString displayName;

            if (IDs.contains(addrStr) && IPs[IDs[addrStr]] == addrStr) {
                displayName = checkBoxes.at(IDs[addrStr])->text();
            } else {
                QString addrIP = addrStr.contains('@') ? addrStr.split('@').last() : addrStr;
                addrIP = addrIP.split(':').first();
                for (auto it = IDs.begin(); it != IDs.end(); ++it) {
                    QString knownIP = it.key().contains('@') ? it.key().split('@').last() : it.key();
                    knownIP = knownIP.split(':').first();
                    if (knownIP == addrIP) { displayName = checkBoxes.at(it.value())->text(); break; }
                }
                if (displayName.isEmpty()) displayName = addrStr;
            }
            ui->label_2->setText("Incoming call from " + displayName);
        }
        disableButtons();
        checkBoxes.at(IDs[QString(addr)])->setStyleSheet(R"(
                        QCheckBox {
                            color: green;
                            padding-left: 25px;
                            font: 63 bold 14pt "Times New Roman";
                        }

                        QCheckBox::indicator:checked {
                            image: url(:/image/checkbox-svgrepo-com.svg);
                            width: 20px;
                            height: 20px;
                        }

                        QCheckBox::indicator:unchecked {
                            image: url(:/image/icon_uncheck.svg);
                            width: 18px;
                            height: 18px;
                        }
                    )");
        checkBoxes.at(IDs[QString(addr)])->setDisabled(true);
        hasIncomingCall = true;
        qDebug() << "Call state: Incoming Received";
        break;
    case LinphoneCallOutgoingInit:
        send_udp_active();
        disableButtons();
        qDebug() << "Call state: Outgoing Init";
        break;
    case LinphoneCallOutgoingProgress:
        append_id(QString(addr));
        checkBoxes.at(IDs[QString(addr)])->setStyleSheet(R"(
                        QCheckBox {
                            color: green;
                            padding-left: 25px;
                            font: 63 bold 14pt "Times New Roman";
                        }

                        QCheckBox::indicator:checked {
                            image: url(:/image/checkbox-svgrepo-com.svg);
                            width: 20px;
                            height: 20px;
                        }

                        QCheckBox::indicator:unchecked {
                            image: url(:/image/icon_uncheck.svg);
                            width: 18px;
                            height: 18px;
                        }
                    )");
        qDebug() << "Call state: Outgoing Progress";
        ui->call->setDisabled(true);
        ui->ptt_call->setDisabled(true);
        break;
    case LinphoneCallOutgoingRinging:
        qDebug() << "Call state: Outgoing Ringing";
        break;
    case LinphoneCallConnected:
        count++;
        ui->call->setDisabled(true);
        ui->ptt_call->setDisabled(true);
        qDebug() << "Call state: Connected";
        qDebug() << "Count--" << count;
        disableButtons();
        break;
    case LinphoneCallEnd:
        hasIncomingCall = false;
        //if(model->rowCount()==0){
        //    call_off();
        //}
        remove_id(QString(addr));
        if (core->get_no_calls() == 0)
        {
            ui->call->setDisabled(false);
            ui->ptt_call->setDisabled(false);
            if (ptt_var)
            {
                ptt_var = false;
                ptt_triggered();
            }
            send_udp_inactive();
            // FIX 3: Only animate close if panel is actually visible.
            // Calling call_off() when already closed causes a mis-positioned
            // animation that makes the UI appear stuck on the receiver side.
            model->clear();
            if (panelVisible)
                call_off();
            enableButtons();
        }
        if (income)
        {
            income = false;
            qDebug() << "income :" << income;
        }
        else if (strcmp(message, "Call declined") == 0)
        {
            on_call_decline(addr);
            checkBoxes.at(IDs[QString(addr)])->setChecked(false);
            checkBoxes.at(IDs[QString(addr)])->setStyleSheet(R"(
                QCheckBox {
                    color: #00203F;
                    padding-left: 25px;
                    font: 63 bold 14pt "Times New Roman";
                }
                QCheckBox::indicator:checked {
                    image: url(:/image/checkbox-svgrepo-com.svg);
                    width: 20px;
                    height: 20px;
                }

                QCheckBox::indicator:unchecked {
                    image: url(:/image/icon_uncheck.svg);
                    width: 18px;
                    height: 18px;
                }
            )");
            if(model->rowCount()==0){
                call_off();
            }
            qDebug() << "Call state: CALL DECLINED";
        }
        else
        {
            if (count > 0)
                count--;
            qDebug() << "Count--" << count;
            qDebug() << "Call state: CALL ENDED";
            on_call_end(addr);
            checkBoxes.at(IDs[QString(addr)])->setChecked(false);
            checkBoxes.at(IDs[QString(addr)])->setStyleSheet(R"(
                QCheckBox {
                    color: #00203F;
                    padding-left: 25px;
                    font: 63 bold 14pt "Times New Roman";
                }
                QCheckBox::indicator:checked {
                    image: url(:/image/checkbox-svgrepo-com.svg);
                    width: 20px;
                    height: 20px;
                }

                QCheckBox::indicator:unchecked {
                    image: url(:/image/icon_uncheck.svg);
                    width: 18px;
                    height: 18px;
                }
            )");
            if(model->rowCount()==0){
                call_off();
            }
        }
        write_logs();
        break;
    case LinphoneCallStreamsRunning:
        on_call(addr);
        break;
    case LinphoneCallError:
        remove_id(QString(addr));
        if (core->get_no_calls() == 0)
        {
            ui->call->setDisabled(false);
            ui->ptt_call->setDisabled(false);
            if (ptt_var)
            {
                ptt_var = false;
                ptt_triggered();
            }
            send_udp_inactive();
        }
        if (strcmp(message, "Busy here") == 0)
        {
            on_call_decline(addr);
            checkBoxes.at(IDs[QString(addr)])->setChecked(false);
            checkBoxes.at(IDs[QString(addr)])->setStyleSheet(R"(
                QCheckBox {
                    color: #00203F;
                    padding-left: 25px;
                    font: 63 bold 14pt "Times New Roman";
                }
                QCheckBox::indicator:checked {
                    image: url(:/image/checkbox-svgrepo-com.svg);
                    width: 20px;
                    height: 20px;
                }

                QCheckBox::indicator:unchecked {
                    image: url(:/image/icon_uncheck.svg);
                    width: 18px;
                    height: 18px;
                }
            )");
            if(model->rowCount()==0){
                call_off();
            }
            qDebug() << "Call state: CALL DECLINED";
        }
        else if (strcmp(message, "Request timeout") == 0)
        {
            on_call_decline(addr);
            checkBoxes.at(IDs[QString(addr)])->setChecked(false);
            checkBoxes.at(IDs[QString(addr)])->setStyleSheet(R"(
                QCheckBox {
                    color: #00203F;
                    padding-left: 25px;
                    font: 63 bold 14pt "Times New Roman";
                }
                QCheckBox::indicator:checked {
                    image: url(:/image/checkbox-svgrepo-com.svg);
                    width: 20px;
                    height: 20px;
                }

                QCheckBox::indicator:unchecked {
                    image: url(:/image/icon_uncheck.svg);
                    width: 18px;
                    height: 18px;
                }
            )");
            if(model->rowCount()==0){
                call_off();
            }
            qDebug() << "Call state: CALL DECLINED";
        }
        write_logs();
        break;
    }
}
*/

void Numpad::get_state(LinphoneCallState state, const char *addr, const char *message)
{
    switch (state)
    {
    case LinphoneCallIncomingReceived:
        // ═════════════════════════════════════════════════════════════
        // DISABLE RECORDING BUTTON - Incoming call
        // ═════════════════════════════════════════════════════════════
        ui->radioButton->setEnabled(false);
        qDebug() << "[RECORDING] Button disabled - Incoming call received";

        if (core->get_no_calls() > 1)
        {
            income = true;
            core->terminate_incoming();
            break;
        }
        append_id(QString(addr));
        ui->label_5->setText("ANSWER");
        ui->ptt_label->setText("PTT ANSWER");
        {
            QString addrStr(addr);
            QString displayName;

            if (IDs.contains(addrStr) && IPs[IDs[addrStr]] == addrStr) {
                displayName = checkBoxes.at(IDs[addrStr])->text();
            } else {
                QString addrIP = addrStr.contains('@') ? addrStr.split('@').last() : addrStr;
                addrIP = addrIP.split(':').first();
                for (auto it = IDs.begin(); it != IDs.end(); ++it) {
                    QString knownIP = it.key().contains('@') ? it.key().split('@').last() : it.key();
                    knownIP = knownIP.split(':').first();
                    if (knownIP == addrIP) { displayName = checkBoxes.at(it.value())->text(); break; }
                }
                if (displayName.isEmpty()) displayName = addrStr;
            }
            ui->label_2->setText("Incoming call from " + displayName);
        }
        disableButtons();
        checkBoxes.at(IDs[QString(addr)])->setStyleSheet(R"(
                        QCheckBox {
                            color: green;
                            padding-left: 25px;
                            font: 63 bold 14pt "Times New Roman";
                        }

                        QCheckBox::indicator:checked {
                            image: url(:/image/checkbox-svgrepo-com.svg);
                            width: 20px;
                            height: 20px;
                        }

                        QCheckBox::indicator:unchecked {
                            image: url(:/image/icon_uncheck.svg);
                            width: 18px;
                            height: 18px;
                        }
                    )");
        checkBoxes.at(IDs[QString(addr)])->setDisabled(true);
        hasIncomingCall = true;
        qDebug() << "Call state: Incoming Received";
        break;

    case LinphoneCallOutgoingInit:
        // ═════════════════════════════════════════════════════════════
        // DISABLE RECORDING BUTTON - Outgoing init
        // ═════════════════════════════════════════════════════════════
        ui->radioButton->setEnabled(false);
        qDebug() << "[RECORDING] Button disabled - Outgoing call init";

        send_udp_active();
        disableButtons();
        qDebug() << "Call state: Outgoing Init";
        break;

    case LinphoneCallOutgoingProgress:
        append_id(QString(addr));
        checkBoxes.at(IDs[QString(addr)])->setStyleSheet(R"(
                        QCheckBox {
                            color: green;
                            padding-left: 25px;
                            font: 63 bold 14pt "Times New Roman";
                        }

                        QCheckBox::indicator:checked {
                            image: url(:/image/checkbox-svgrepo-com.svg);
                            width: 20px;
                            height: 20px;
                        }

                        QCheckBox::indicator:unchecked {
                            image: url(:/image/icon_uncheck.svg);
                            width: 18px;
                            height: 18px;
                        }
                    )");
        qDebug() << "Call state: Outgoing Progress";
        ui->call->setDisabled(true);
        ui->ptt_call->setDisabled(true);
        break;

    case LinphoneCallOutgoingRinging:
        qDebug() << "Call state: Outgoing Ringing";
        break;

    case LinphoneCallConnected:
        count++;
        ui->call->setDisabled(true);
        ui->ptt_call->setDisabled(true);
        qDebug() << "Call state: Connected";
        qDebug() << "Count--" << count;
        disableButtons();
        break;

    case LinphoneCallEnd:
        // ═════════════════════════════════════════════════════════════
        // ENABLE RECORDING BUTTON - Call ended
        // ═════════════════════════════════════════════════════════════
        ui->radioButton->setEnabled(true);
        qDebug() << "[RECORDING] Button enabled - Call ended";

        hasIncomingCall = false;
        remove_id(QString(addr));
        if (core->get_no_calls() == 0)
        {
            ui->call->setDisabled(false);
            ui->ptt_call->setDisabled(false);
            if (ptt_var)
            {
                ptt_var = false;
                ptt_triggered();
            }
            send_udp_inactive();
            model->clear();
            if (panelVisible)
                call_off();
            enableButtons();
        }
        if (income)
        {
            income = false;
            qDebug() << "income :" << income;
        }
        else if (strcmp(message, "Call declined") == 0)
        {
            on_call_decline(addr);
            checkBoxes.at(IDs[QString(addr)])->setChecked(false);
            checkBoxes.at(IDs[QString(addr)])->setStyleSheet(R"(
                QCheckBox {
                    color: #00203F;
                    padding-left: 25px;
                    font: 63 bold 14pt "Times New Roman";
                }
                QCheckBox::indicator:checked {
                    image: url(:/image/checkbox-svgrepo-com.svg);
                    width: 20px;
                    height: 20px;
                }

                QCheckBox::indicator:unchecked {
                    image: url(:/image/icon_uncheck.svg);
                    width: 18px;
                    height: 18px;
                }
            )");
            if(model->rowCount()==0){
                call_off();
            }
            qDebug() << "Call state: CALL DECLINED";
        }
        else
        {
            if (count > 0)
                count--;
            qDebug() << "Count--" << count;
            qDebug() << "Call state: CALL ENDED";
            on_call_end(addr);
            checkBoxes.at(IDs[QString(addr)])->setChecked(false);
            checkBoxes.at(IDs[QString(addr)])->setStyleSheet(R"(
                QCheckBox {
                    color: #00203F;
                    padding-left: 25px;
                    font: 63 bold 14pt "Times New Roman";
                }
                QCheckBox::indicator:checked {
                    image: url(:/image/checkbox-svgrepo-com.svg);
                    width: 20px;
                    height: 20px;
                }

                QCheckBox::indicator:unchecked {
                    image: url(:/image/icon_uncheck.svg);
                    width: 18px;
                    height: 18px;
                }
            )");
            if(model->rowCount()==0){
                call_off();
            }
        }
        write_logs();
        break;

    case LinphoneCallStreamsRunning:
        on_call(addr);
        break;

    case LinphoneCallError:
        // ═════════════════════════════════════════════════════════════
        // ENABLE RECORDING BUTTON - Call error
        // ═════════════════════════════════════════════════════════════
        ui->radioButton->setEnabled(true);
        qDebug() << "[RECORDING] Button enabled - Call error";

        remove_id(QString(addr));
        if (core->get_no_calls() == 0)
        {
            ui->call->setDisabled(false);
            ui->ptt_call->setDisabled(false);
            if (ptt_var)
            {
                ptt_var = false;
                ptt_triggered();
            }
            send_udp_inactive();
        }
        if (strcmp(message, "Busy here") == 0)
        {
            on_call_decline(addr);
            checkBoxes.at(IDs[QString(addr)])->setChecked(false);
            checkBoxes.at(IDs[QString(addr)])->setStyleSheet(R"(
                QCheckBox {
                    color: #00203F;
                    padding-left: 25px;
                    font: 63 bold 14pt "Times New Roman";
                }
                QCheckBox::indicator:checked {
                    image: url(:/image/checkbox-svgrepo-com.svg);
                    width: 20px;
                    height: 20px;
                }

                QCheckBox::indicator:unchecked {
                    image: url(:/image/icon_uncheck.svg);
                    width: 18px;
                    height: 18px;
                }
            )");
            if(model->rowCount()==0){
                call_off();
            }
            qDebug() << "Call state: CALL DECLINED";
        }
        else if (strcmp(message, "Request timeout") == 0)
        {
            on_call_decline(addr);
            checkBoxes.at(IDs[QString(addr)])->setChecked(false);
            checkBoxes.at(IDs[QString(addr)])->setStyleSheet(R"(
                QCheckBox {
                    color: #00203F;
                    padding-left: 25px;
                    font: 63 bold 14pt "Times New Roman";
                }
                QCheckBox::indicator:checked {
                    image: url(:/image/checkbox-svgrepo-com.svg);
                    width: 20px;
                    height: 20px;
                }

                QCheckBox::indicator:unchecked {
                    image: url(:/image/icon_uncheck.svg);
                    width: 18px;
                    height: 18px;
                }
            )");
            if(model->rowCount()==0){
                call_off();
            }
            qDebug() << "Call state: CALL DECLINED";
        }
        write_logs();
        break;

    case LinphoneCallReleased:
        // ═════════════════════════════════════════════════════════════
        // ENABLE RECORDING BUTTON - Call released
        // ═════════════════════════════════════════════════════════════
        ui->radioButton->setEnabled(true);
        qDebug() << "[RECORDING] Button enabled - Call released";

        //c->logprintf();
        core->logprintf();
        qDebug() << "Call released.";
        break;

    default:
        qDebug() << "Unhandled Call State:" << state;
        break;
    }
}

int Numpad :: send_udp_active(){
    string stateMessage = "core_call_state;true";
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
    return 0;
}

int Numpad :: send_udp_inactive(){
    string stateMessage = "core_call_state;false";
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
    return 0;
}


void Numpad::on_call(const char *addr)
{
    // FIX 2: The 'addr' at LinphoneCallStreamsRunning in a conference is the
    // conference focus URI (e.g. sip:conference-factory@192.168.x.x), NOT a
    // contact address. IDs has no entry for it, so naive lookup returns 0 and
    // we fall through to printing the raw SIP URL.
    //
    // Resolution strategy:
    //   1. Try exact match in IDs (works for 1:1 calls, same as before).
    //   2. If no exact match, strip to IP and scan IDs keys by IP part only.
    //   3. If in conference and still unresolved, show "Conference Call".

    QString addrStr(addr);
    QString displayName;

    // Step 1: exact match
    if (IDs.contains(addrStr) && IPs[IDs[addrStr]] == addrStr) {
        displayName = checkBoxes.at(IDs[addrStr])->text();
    } else {
        // Step 2: IP-only fallback (strips sip:user@ prefix and :port suffix)
        QString addrIP = addrStr.contains('@') ? addrStr.split('@').last() : addrStr;
        addrIP = addrIP.split(':').first();

        for (auto it = IDs.begin(); it != IDs.end(); ++it) {
            QString knownKey = it.key();
            QString knownIP = knownKey.contains('@') ? knownKey.split('@').last() : knownKey;
            knownIP = knownIP.split(':').first();
            if (knownIP == addrIP) {
                displayName = checkBoxes.at(it.value())->text();
                break;
            }
        }

        // Step 3: conference focus URI or completely unknown address
        if (displayName.isEmpty()) {
            displayName = core->is_in_conference() ? "Conference Call" : addrStr;
        }
    }

    QString str = (displayName == "Conference Call")
                      ? "Conference Call"
                      : "Call Connected to " + displayName;
    ui->label_2->setText(str);

    // After streams are running, if we're in a conference settle the label.
    if (core->is_in_conference()) {
        QTimer::singleShot(1000, this, [this]() {
            if (core->is_in_conference())
                ui->label_2->setText("Conference Call");
        });
    }

    if (timer == nullptr)
    {
        timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, &Numpad::updateTimer);
        timer->start(1000);
        ui->label->setText("00:00:00");
    }
}

void Numpad::updateTimer()
{
    elapsedTime++;
    int hours = elapsedTime / 3600;
    int minutes = (elapsedTime % 3600) / 60;
    int seconds = elapsedTime % 60;
    QString timeString = QString("%1:%2:%3")
                             .arg(hours, 2, 10, QChar('0'))
                             .arg(minutes, 2, 10, QChar('0'))
                             .arg(seconds, 2, 10, QChar('0'));
    ui->label->setText(timeString);
}

void Numpad::call_state_reciver(char *address, LinphoneCallState state, const char *message)
{
    get_state(state, address, message);
}

void Numpad::on_volume_clicked()
{
    if (svol)
    {
        ui->volume->setIcon(QIcon(":/image/icons8-no-audio-50.png"));

        ui->slider->setMinimum(0);
        ui->slider->setValue(0);
        setSystemVolume(0);
        svol = false;
    }
    else
    {
        ui->volume->setIcon(QIcon(":/image/icons8-volume-50(1).png"));
        ui->slider->setMaximum(100);
        ui->slider->setValue(100);
        setSystemVolume(100);
        svol = true;
    }
}


//void Numpad ::cust_conf_click(int index, string conf_list)
//{
//    cust_conf *conf = new cust_conf(core, conf_list, this);
//    QPoint parentCenter = this->geometry().center();
//    QPoint msgBoxCenter = QPoint(0, 0);
//    conf->move(this->mapToGlobal(msgBoxCenter));
//    if (conf->exec() == QDialog::Accepted)
//    {
//        custom_conference_list[index].clear();
//        for (QString str : conf->getData())
//        {
//            custom_conference_list[index].push_back(str.toStdString().c_str());
//        }
//    }
//}

void Numpad::cust_conf_click(int index, std::string conf_list)
{
    cust_conf *conf = new cust_conf(core, conf_list, this);

    // Connect signal before showing the dialog
    connect(conf, &cust_conf::nameChanged, this, [=](const QString &section, const QString &newName) {
        updateCheckboxName(section, newName);
    });

    QPoint parentCenter = this->geometry().center();
    QPoint msgBoxCenter = QPoint(0, 0);
    conf->move(this->mapToGlobal(msgBoxCenter));

    if (conf->exec() == QDialog::Accepted)
    {
        custom_conference_list[index].clear();
        for (QString str : conf->getData())
        {
            custom_conference_list[index].push_back(str.toStdString().c_str());
        }
    }
}

void Numpad::updateCheckboxName(const QString &section, const QString &newName)
{
    if (section == "cust_conf1")
        ui->custconf1_check->setText("Conf -" + newName);
    else if (section == "cust_conf2")
        ui->custconf2_check->setText("Conf -" + newName);
    else if (section == "cust_conf3")
        ui->custconf3_check->setText("Conf -" + newName);
    else if (section == "cust_conf4")
        ui->custconf4_check->setText("Conf -" + newName);
    else if (section == "cust_conf5")
        ui->custconf5_check->setText("Conf -" + newName);
    else if (section == "cust_conf6")
        ui->custconf6_check->setText("Conf -" + newName);
    else if (section == "cust_conf7")
        ui->custconf7_check->setText("Conf -" + newName);
    else if (section == "cust_conf8")
        ui->custconf8_check->setText("Conf -" + newName);
    else if (section == "cust_conf9")
        ui->custconf9_check->setText("Conf -" + newName);
    else if (section == "cust_conf10")
        ui->custconf10_check->setText("Conf -" + newName);
    else if (section == "cust_conf11")
        ui->custconf11_check->setText("Conf -" + newName);
    else if (section == "cust_conf12")
        ui->custconf12_check->setText("Conf -" + newName);
    else if (section == "cust_conf13")
        ui->custconf13_check->setText("Conf -" + newName);
    else if (section == "cust_conf14")
        ui->custconf14_check->setText("Conf -" + newName);
    else if (section == "cust_conf15")
        ui->custconf15_check->setText("Conf -" + newName);
    else if (section == "cust_conf16")
        ui->custconf16_check->setText("Conf -" + newName);
}


void Numpad::append_ipcheck_id(QString ip) {
    QString fullIP = "sip:user@" + ip;
    bool active = isIPActive(ip);

    // Queue the actual UI update in the main thread safely
    QMetaObject::invokeMethod(this, [=]() {
        QCheckBox *checkbox = checkBoxes.value(IDs.value(fullIP));
        if (!checkbox) return;

        QString style = active
            ? R"(
                QCheckBox {
                    color: #00203F;
                    padding-left: 25px;
                    font: 63 bold 14pt "Times New Roman";
                }
                QCheckBox::indicator:checked {
                    image: url(:/image/checkbox-svgrepo-com.svg);
                    width: 20px;
                    height: 20px;
                }

                QCheckBox::indicator:unchecked {
                    image: url(:/image/icon_uncheck.svg);
                    width: 18px;
                    height: 18px;
                }
            )"
            : R"(
                QCheckBox {
                    color: #c9c5c5;
                    padding-left: 25px;
                    font: 63 bold 14pt "Times New Roman";
                }
                QCheckBox::indicator:checked {
                    image: url(:/image/checkbox-svgrepo-com.svg);
                    width: 20px;
                    height: 20px;
                }

                QCheckBox::indicator:unchecked {
                    image: url(:/image/icon_uncheck.svg);
                    width: 18px;
                    height: 18px;
                }
            )";

        checkbox->setStyleSheet(style);
        checkbox->setEnabled(active);
    }, Qt::QueuedConnection);  // 👈 This ensures the lambda runs on the main/UI thread
}

bool Numpad::isIPActive(const QString &ip) {
    QProcess process;
    QString command = "ping -c 1 -w 1 " + ip;  // Only wait for 1 sec max
    process.start(command);
    bool finished = process.waitForFinished(2000);  // 2 seconds max total

    if (!finished) {
        qDebug() << "Ping timed out!";
        return false;
    }

    QString output = process.readAllStandardOutput();
    qDebug() <<"output :"<<output;
//    return output.contains("1 received");
    return output.contains("1 packets received");
}



void Numpad::on_version_info_clicked() {
    QString compilerInfo =
            #if defined(__GNUC__)
                QString("GCC ") + __VERSION__
            #elif defined(_MSC_VER)
                QString("MSVC ") + QString::number(_MSC_VER)
            #elif defined(__clang__)
                QString("Clang ") + __clang_version__
            #else
                "Unknown Compiler"
            #endif
        ;

        QString versionInfo = QString(
            "Executable Version: %1\n")
            .arg(APP_VERSION);

        QMessageBox msgBox;
        msgBox.setWindowTitle("Version Info");
        msgBox.setText(versionInfo);
        msgBox.setIcon(QMessageBox::Information);
        msgBox.setParent(this);
        msgBox.setStyleSheet("QMessageBox { border: 2px solid black; border-radius: 10px; }");


        int x = this->x() + 365;
        int y = this->y() + 300;
        msgBox.move(x, y);

        msgBox.exec();
}


void Numpad::on_edit_clicked()
{
    numpad_tab *numpad = new numpad_tab("FLIGHT", this);
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ui->ledit->setText(data);
    }
}

void Numpad::loadCustomCheckboxNames()
{
    QFile configFile(config_path);
    if (!configFile.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QString fileContent = configFile.readAll();
    configFile.close();

    Json::Value root;
    Json::CharReaderBuilder readerBuilder;
    std::string errs;
    std::istringstream s(fileContent.toStdString());

    if (Json::parseFromStream(readerBuilder, s, &root, &errs))
    {
        const Json::Value &names = root["custom_names"];

        if (names.isObject())
        {
            if (names.isMember("cust_conf1"))
                ui->custconf1_check->setText("Conf - " + QString::fromStdString(names["cust_conf1"].asString()));
            if (names.isMember("cust_conf2"))
                ui->custconf2_check->setText("Conf - " + QString::fromStdString(names["cust_conf2"].asString()));
            if (names.isMember("cust_conf3"))
                ui->custconf3_check->setText("Conf - " + QString::fromStdString(names["cust_conf3"].asString()));
            if (names.isMember("cust_conf4"))
                ui->custconf4_check->setText("Conf - " + QString::fromStdString(names["cust_conf4"].asString()));
            if (names.isMember("cust_conf5"))
                ui->custconf5_check->setText("Conf - " + QString::fromStdString(names["cust_conf5"].asString()));
            if (names.isMember("cust_conf6"))
                ui->custconf6_check->setText("Conf - " + QString::fromStdString(names["cust_conf6"].asString()));
            if (names.isMember("cust_conf7"))
                ui->custconf7_check->setText("Conf - " + QString::fromStdString(names["cust_conf7"].asString()));
            if (names.isMember("cust_conf8"))
                ui->custconf8_check->setText("Conf - " + QString::fromStdString(names["cust_conf8"].asString()));
            if (names.isMember("cust_conf9"))
                ui->custconf9_check->setText("Conf - " + QString::fromStdString(names["cust_conf9"].asString()));
            if (names.isMember("cust_conf10"))
                ui->custconf10_check->setText("Conf - " + QString::fromStdString(names["cust_conf10"].asString()));
            if (names.isMember("cust_conf11"))
                ui->custconf11_check->setText("Conf - " + QString::fromStdString(names["cust_conf11"].asString()));
            if (names.isMember("cust_conf12"))
                ui->custconf12_check->setText("Conf - " + QString::fromStdString(names["cust_conf12"].asString()));
            if (names.isMember("cust_conf13"))
                ui->custconf13_check->setText("Conf - " + QString::fromStdString(names["cust_conf13"].asString()));
            if (names.isMember("cust_conf14"))
                ui->custconf14_check->setText("Conf - " + QString::fromStdString(names["cust_conf14"].asString()));
            if (names.isMember("cust_conf15"))
                ui->custconf15_check->setText("Conf - " + QString::fromStdString(names["cust_conf15"].asString()));
            if (names.isMember("cust_conf16"))
                ui->custconf16_check->setText("Conf - " + QString::fromStdString(names["cust_conf16"].asString()));
        }
    }
}


void Numpad::on_radioButton_clicked()
{
    if (ui->radioButton->isChecked()) {
        core->pipeRecordEnabled = true;
        core->record_var = false; // Disable wav recording
        qDebug() << "Pipe recording enabled.";
    } else {
        core->pipeRecordEnabled = false;
        qDebug() << "Pipe recording disabled.";
    }
}
