#include "record_settings.h"
#include "ui_record_settings.h"
#include <numpad_adpass_tab.h>
#include <QFile>
#include <ciws_core.h>
//#include <jsoncpp/json/json.h>
#include<json/json.h>
#include <QMessageBox>
#include <fstream>
#include <QProcess>
#include <QDebug>
#include <QTimer>

record_settings::record_settings(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::record_settings)
{
    ui->setupUi(this);
    QFile configFile(config_path);
        if (configFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QString fileContent = configFile.readAll();
            configFile.close();

            Json::Value configData;
            Json::CharReaderBuilder readerBuilder;
            std::string errs;
            std::istringstream jsonStream(fileContent.toStdString());

            if (Json::parseFromStream(readerBuilder, jsonStream, &configData, &errs)) {
                if (configData.isMember("recorder_ip")) {
                    QString recorderIp = QString::fromStdString(configData["recorder_ip"].asString());
                    ui->ipaddr_lineEdit->setText(recorderIp);
                    ui->current_ip_status->setText(recorderIp);
                }
                if (configData.isMember("recorder_port")) {
                    QString recorderPort = QString::fromStdString(configData["recorder_port"].asString());
                    ui->portno_lineEdit->setText(recorderPort);
                    ui->current_port_status->setText(recorderPort);
                }
            }
        }
}

record_settings::~record_settings()
{
    delete ui;
}

void record_settings::on_discard_clicked()
{
    reject();
}



void record_settings::on_editButton_ipaddr_clicked()
{
    numpad_adpass_tab *numpad = new numpad_adpass_tab("DESTINATION IP ADDRESS", this);
    numpad->setGeometry(this->geometry());
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ui->ipaddr_lineEdit->setText(data);
    }
}


void record_settings::on_editButton_portno_clicked()
{
    numpad_adpass_tab *numpad = new numpad_adpass_tab("PORT NUMBER", this);
    numpad->setGeometry(this->geometry());
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ui->portno_lineEdit->setText(data);
    }
}

void record_settings::showMessage(const QString &title, const QString &text, QMessageBox::Icon icon)
{
    QMessageBox msgBox;
    msgBox.setWindowTitle(title);
    msgBox.setText(text);
    msgBox.setIcon(icon);
    msgBox.setParent(this);
    msgBox.setStyleSheet("QMessageBox { border: 2px solid black; border-radius: 10px; }");

    int x = this->x() + 365;
    int y = this->y() + 300;
    msgBox.move(x, y);

    msgBox.exec();
}

void record_settings::on_modify_clicked()
{
        QFile configFile(config_path);
        if (!configFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            showMessage("Error", "Failed to open the configuration file.", QMessageBox::Critical);
            return;
        }

        QString fileContent = configFile.readAll();
        configFile.close();

        Json::Value configData;
        Json::CharReaderBuilder readerBuilder;
        std::string errs;

        std::istringstream jsonStream(fileContent.toStdString());
        if (!Json::parseFromStream(readerBuilder, jsonStream, &configData, &errs)) {
            showMessage("Error", "Failed to parse JSON:\n" + QString::fromStdString(errs), QMessageBox::Critical);
            return;
        }

        QString recorderIp = ui->ipaddr_lineEdit->text();
        QString recorderPort = ui->portno_lineEdit->text();
        configData["recorder_ip"] = recorderIp.toStdString();
        configData["recorder_port"] = recorderPort.toStdString();

        std::ofstream outFile(config_path.toStdString());
        if (!outFile) {
            showMessage("Error", "Failed to write to the configuration file.", QMessageBox::Critical);
            return;
        }

        Json::StreamWriterBuilder writer;
        writer["indentation"] = "  ";
        std::unique_ptr<Json::StreamWriter> jsonWriter(writer.newStreamWriter());
        jsonWriter->write(configData, &outFile);
        outFile.close();

        showMessage("Success", "Recorder IP and Port number Configured successfully!", QMessageBox::Information);
        accept();

}


/*void record_settings::on_record_clicked()
{
        if (forwardProcess) {
            QMessageBox::information(this, "Info", "Forwarder already running.");
            return;
        }

        QString ip = ui->ipaddr_lineEdit->text().trimmed();
        QString port = ui->portno_lineEdit->text().trimmed();

        QString program = "/home/user/Pictures/final_capturing/Final_packet_capturing/udp_forwarder_pc";
        QStringList arguments{ip, port};

        forwardProcess = new QProcess(this);
        forwardProcess->setProgram(program);
        forwardProcess->setArguments(arguments);

        connect(forwardProcess, &QProcess::readyReadStandardOutput, [=]() {
            qDebug() << "OUT:" << forwardProcess->readAllStandardOutput();
        });
        connect(forwardProcess, &QProcess::readyReadStandardError, [=]() {
            qDebug() << "ERR:" << forwardProcess->readAllStandardError();
        });
        connect(forwardProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                this, [=](int exitCode, QProcess::ExitStatus status) {
            qDebug() << "Process finished. ExitCode:" << exitCode << " Status:" << status;
            forwardProcess->deleteLater();
            forwardProcess = nullptr;
        });

        qDebug() << "Starting process:" << program << arguments;
        forwardProcess->start();

        if (!forwardProcess->waitForStarted(3000)) {
            QMessageBox::critical(this, "Error", "Failed to start udp_forwarder_pc.");
            forwardProcess->deleteLater();
            forwardProcess = nullptr;
        }

}*/

void record_settings::on_record_clicked()
{
    if (forwardProcess) {
        showMessage("Info", "Forwarder already running.", QMessageBox::Information);
        return;
    }

    QString ip = ui->ipaddr_lineEdit->text().trimmed();
    QString port = ui->portno_lineEdit->text().trimmed();

    if (ip.isEmpty() || port.isEmpty()) {
        showMessage("Error", "Please enter both IP and Port.", QMessageBox::Critical);
        return;
    }

//    QString program = "/home/user/Pictures/final_capturing/Final_packet_capturing/udp_forwarder_pc";
    QString program = "/home/root/ciws/udp_forwarder";
    QStringList arguments{ip, port};

    forwardProcess = new QProcess(this);
    forwardProcess->setProgram(program);
    forwardProcess->setArguments(arguments);

    connect(forwardProcess, &QProcess::readyReadStandardOutput, [=]() {
        QString output = forwardProcess->readAllStandardOutput();
        qDebug() << "OUT:" << output;
        if (output.contains("Start Recording ")) {
            showMessage("Success", "Call Recording started successfully!", QMessageBox::Information);
        }
    });

    connect(forwardProcess, &QProcess::readyReadStandardError, [=]() {
        QString err = forwardProcess->readAllStandardError();
        qDebug() << "ERR:" << err;
        if (!err.isEmpty()) {
            showMessage("Error", err, QMessageBox::Critical);
        }
    });

    connect(forwardProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, [=](int exitCode, QProcess::ExitStatus status) {
        qDebug() << "Process finished. ExitCode:" << exitCode << " Status:" << status;
        forwardProcess->deleteLater();
        forwardProcess = nullptr;
    });

    qDebug() << "Starting process:" << program << arguments;
    forwardProcess->start();

    if (!forwardProcess->waitForStarted(3000)) {
        showMessage("Error", "Failed to start Record.", QMessageBox::Critical);
        forwardProcess->deleteLater();
        forwardProcess = nullptr;
        return;
    }

    QTimer::singleShot(1000, this, [=]() {
        if (forwardProcess && forwardProcess->state() == QProcess::Running) {
            showMessage("Success", "Call Recording started successfully!", QMessageBox::Information);
        }
    });
}


void record_settings::on_stop_record_clicked()
{
    if (forwardProcess) {
        forwardProcess->terminate();

        if (!forwardProcess->waitForFinished(2000)) {
            forwardProcess->kill();
            forwardProcess->waitForFinished();
        }

        showMessage("Info", "Call Recording stopped successfully.", QMessageBox::Information);

        forwardProcess->deleteLater();
        forwardProcess = nullptr;
    } else {
        showMessage("Info", "No recording is currently started.", QMessageBox::Information);
    }
}

