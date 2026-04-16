#include "password_change.h"
#include "ui_password_change.h"
#include "ciws_core.h"
#include <QFile>
#include <QDebug>
//#include <jsoncpp/json/json.h>
#include<json/json.h>
#include <QMessageBox>
#include <fstream>
#include <numpad_adpass_tab.h>

password_change::password_change(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::password_change)
{
    ui->setupUi(this);
    ui->currpass_lineEdit->setFocusPolicy(Qt::StrongFocus);
    ui->currpass_lineEdit->setFocus();
    ui->newpass_lineEdit->setFocusPolicy(Qt::StrongFocus);
    ui->newpass_lineEdit->setFocus();
    ui->confirmpass_lineEdit->setFocusPolicy(Qt::StrongFocus);
    ui->confirmpass_lineEdit->setFocus();
}

password_change::~password_change()
{
    delete ui;
}

void password_change::on_save_clicked()
{
    QString currentInput = ui->currpass_lineEdit->text();
    QString newPassword = ui->newpass_lineEdit->text();
    QString confirmPassword = ui->confirmpass_lineEdit->text();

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

    QString storedPassword = QString::fromStdString(configData["password"].asString());

    if (currentInput != storedPassword) {
        showMessage("Incorrect Password", "The current password you entered is incorrect.", QMessageBox::Warning);
        return;
    }

    if (newPassword != confirmPassword) {
        showMessage("Mismatch", "New password and confirm password do not match.", QMessageBox::Warning);
        return;
    }

    // Update the password in JSON
    configData["password"] = newPassword.toStdString();

    // Write back to file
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

    showMessage("Success", "Password updated successfully!", QMessageBox::Information);
    this->accept();
}

void password_change::showMessage(const QString &title, const QString &text, QMessageBox::Icon icon)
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


void password_change::on_discard_clicked()
{
    reject();
}


void password_change::on_editButton_curr_clicked()
{
    numpad_adpass_tab *numpad = new numpad_adpass_tab("CURRENT PASSWORD", this);
    numpad->setGeometry(this->geometry());
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ui->currpass_lineEdit->setText(data);
    }
}


void password_change::on_editButton_new_clicked()
{
    numpad_adpass_tab *numpad = new numpad_adpass_tab("NEW PASSWORD", this);
    numpad->setGeometry(this->geometry());
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ui->newpass_lineEdit->setText(data);
    }
}


void password_change::on_editButton_confirm_clicked()
{
    numpad_adpass_tab *numpad = new numpad_adpass_tab("CONFIRM PASSWORD", this);
    numpad->setGeometry(this->geometry());
    if (numpad->exec() == QDialog::Accepted)
    {
        QString data = numpad->getData();
        ui->confirmpass_lineEdit->setText(data);
    }
}

