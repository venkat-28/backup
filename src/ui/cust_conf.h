#ifndef CUST_CONF_H
#define CUST_CONF_H

#include <QDialog>
#include <QCheckBox>
#include <QLineEdit>
#include <QComboBox>
#include "linphone/linphonecore.h"
#include "ciws_core.h"
#include <QVBoxLayout>

namespace Ui
{
    class cust_conf;
}

class cust_conf : public QDialog
{
    Q_OBJECT

public:
    cust_conf(Core *cr, string cs, QWidget *parent = 0);
    //     cust_conf(QWidget *parent = 0,QString cs,Core *cr);
    ~cust_conf();
    void on_setname_pushButton_clicked();
    QList<QString> data;
    QList<QString> udata;
    QList<QString> names;
    QList<QString> getData() const;
    QList<QString> ugetData() const;
    string currentSection;
    void populate_flights(string fp);
    void save_other_flights();
    void setConfiguration(const QString &section);
private slots:
    void on_ok_clicked();
    void on_cancel_clicked();
    void on_addMore_clicked();
    void on_edit1_clicked();
    void on_editButton_contact_name_clicked();

signals:
    void nameChanged(const QString &section, const QString &newName);

private:
    Ui::cust_conf *ui;
    void on_editing_clicked(QLineEdit *ld);
    QList<QCheckBox *> checkBoxes;
    QHash<int, QString> IPs;
    QString host;
    QString present_host;
    void updateCustConf(const QVector<QString> &ips);
    QHash<QString, int> IDs;
    QList<QLineEdit *> flight_net;
    QList<QComboBox *> flight_combo;
    QList<QCheckBox *> flight_check;
    int count = 1;
    Core *core;
    QList<QLineEdit *> flight_ip;
    QVBoxLayout *mainLayout;
};

#endif // CUST_CONF_H
