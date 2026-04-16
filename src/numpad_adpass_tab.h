#ifndef NUMPAD_ADPASS_TAB_H
#define NUMPAD_ADPASS_TAB_H

#include <QDialog>

namespace Ui {
class numpad_adpass_tab;
}

class numpad_adpass_tab : public QDialog
{
    Q_OBJECT

public:
    QString getData();
    explicit numpad_adpass_tab(QString lineEdit, QWidget *parent = nullptr);
    ~numpad_adpass_tab();
private slots:
    void on_okButton_clicked();
    void appendToLineEdit(const QString &text);
    void clearLineEdit();
    void showAlert();
    void on_cancelButton_clicked();


private:
    Ui::numpad_adpass_tab *ui;
    QString data;
};

#endif // NUMPAD_ADPASS_TAB_H
