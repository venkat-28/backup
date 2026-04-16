#ifndef CONFIG_AUTHENTICATION_H
#define CONFIG_AUTHENTICATION_H

#include <QDialog>

namespace Ui {
class config_authentication;
}

class config_authentication : public QDialog
{
    Q_OBJECT

public:
    explicit config_authentication(QWidget *parent = nullptr);
    ~config_authentication();
private slots:
    void on_okButton_clicked();
    void appendToLineEdit(const QString &text);
    void clearLineEdit();
    void showAlert();
    void on_cancelButton_clicked();

private:
    QString data;
    Ui::config_authentication *ui;
};

#endif // CONFIG_AUTHENTICATION_H
