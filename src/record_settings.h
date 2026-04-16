#ifndef RECORD_SETTINGS_H
#define RECORD_SETTINGS_H

#include <QDialog>
#include <QMessageBox>
#include <QProcess>

namespace Ui {
class record_settings;
}

class record_settings : public QDialog
{
    Q_OBJECT

public:
    explicit record_settings(QWidget *parent = nullptr);
    ~record_settings();

private slots:
    void on_discard_clicked();

    void on_editButton_ipaddr_clicked();

    void on_editButton_portno_clicked();

    void on_modify_clicked();

    void showMessage(const QString &title, const QString &text, QMessageBox::Icon icon);

    void on_record_clicked();

    void on_stop_record_clicked();

private:
    Ui::record_settings *ui;
    QString current_conf_ip;
    QProcess *forwardProcess = nullptr;
};

#endif // RECORD_SETTINGS_H
