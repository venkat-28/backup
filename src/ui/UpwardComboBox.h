#ifndef UPWARDCOMBOBOX_H
#define UPWARDCOMBOBOX_H

#include <QComboBox>
#include <QDebug>
#include <QMouseEvent>
#include <QAbstractItemView>

class UpwardComboBox : public QComboBox
{
    Q_OBJECT

public:
    UpwardComboBox(QWidget *parent = nullptr) : QComboBox(parent) {}

protected:
    void showPopup() override
    {
        QComboBox::showPopup();
        QWidget *popup = this->findChild<QFrame *>();
        popup->move(popup->x(), popup->height() + popup->y());
    }
};

#endif // UPWARDCOMBOBOX_H
