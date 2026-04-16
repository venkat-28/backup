#ifndef CONFIGURE_H
#define CONFIGURE_H

#include <QDialog>
#include "numpad.h"
#include <QFocusEvent>

namespace Ui
{
    class configure;
}

class configure : public QDialog
{
    Q_OBJECT

public:
    explicit configure(Core *core, QWidget *parent = nullptr);
    ~configure();

private slots:
    void on_editButton_ccu_clicked();
    void on_editButton_sr_clicked();
    void on_editButton_fcr1_clicked();
    void on_editButton_fcr2_clicked();
    void on_editButton_gun1_clicked();
    void on_editButton_gun2_clicked();
    void on_editButton_gun3_clicked();
    void on_editButton_gun4_clicked();
    void on_editButton_ipaddr_clicked();
    void on_save_clicked();
    void enable_all();
    void onComboBoxSelectionChanged(int i);
    void on_discard_clicked();

    void on_change_password_clicked();

    void on_record_settings_clicked();

private:
    Ui::configure *ui;
    Numpad *numpad;
    Core *core;
};

#endif
