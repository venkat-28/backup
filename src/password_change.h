#ifndef PASSWORD_CHANGE_H
#define PASSWORD_CHANGE_H

#include <QDialog>
#include <QMessageBox>

namespace Ui {
class password_change;
}

class password_change : public QDialog
{
    Q_OBJECT

public:
    explicit password_change(QWidget *parent = nullptr);
    ~password_change();

private slots:
    void on_save_clicked();
    void showMessage(const QString &title, const QString &text, QMessageBox::Icon icon);


    void on_discard_clicked();

    void on_editButton_curr_clicked();

    void on_editButton_new_clicked();

    void on_editButton_confirm_clicked();

private:
    Ui::password_change *ui;
};

#endif // PASSWORD_CHANGE_H
