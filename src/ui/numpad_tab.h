#ifndef NUMPAD_TAB_H
#define NUMPAD_TAB_H

#include <QDialog>
#include <QLineEdit>

namespace Ui
{
    class numpad_tab;
}

class numpad_tab : public QDialog
{
    Q_OBJECT

public:
    QString getData();
    explicit numpad_tab(QString lineEdit, QWidget *parent = nullptr);
    ~numpad_tab();
private slots:
    void on_okButton_clicked();
    void appendToLineEdit(const QString &text);
    void clearLineEdit();
    void showAlert();
    void on_cancelButton_clicked();

private:
    Ui::numpad_tab *ui;
    QString data;
};

#endif
