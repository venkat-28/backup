/****************************************************************************
** Meta object code from reading C++ file 'password_change.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "password_change.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'password_change.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_password_change_t {
    QByteArrayData data[12];
    char stringdata0[181];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_password_change_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_password_change_t qt_meta_stringdata_password_change = {
    {
QT_MOC_LITERAL(0, 0, 15), // "password_change"
QT_MOC_LITERAL(1, 16, 15), // "on_save_clicked"
QT_MOC_LITERAL(2, 32, 0), // ""
QT_MOC_LITERAL(3, 33, 11), // "showMessage"
QT_MOC_LITERAL(4, 45, 5), // "title"
QT_MOC_LITERAL(5, 51, 4), // "text"
QT_MOC_LITERAL(6, 56, 17), // "QMessageBox::Icon"
QT_MOC_LITERAL(7, 74, 4), // "icon"
QT_MOC_LITERAL(8, 79, 18), // "on_discard_clicked"
QT_MOC_LITERAL(9, 98, 26), // "on_editButton_curr_clicked"
QT_MOC_LITERAL(10, 125, 25), // "on_editButton_new_clicked"
QT_MOC_LITERAL(11, 151, 29) // "on_editButton_confirm_clicked"

    },
    "password_change\0on_save_clicked\0\0"
    "showMessage\0title\0text\0QMessageBox::Icon\0"
    "icon\0on_discard_clicked\0"
    "on_editButton_curr_clicked\0"
    "on_editButton_new_clicked\0"
    "on_editButton_confirm_clicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_password_change[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       6,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   44,    2, 0x08 /* Private */,
       3,    3,   45,    2, 0x08 /* Private */,
       8,    0,   52,    2, 0x08 /* Private */,
       9,    0,   53,    2, 0x08 /* Private */,
      10,    0,   54,    2, 0x08 /* Private */,
      11,    0,   55,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, 0x80000000 | 6,    4,    5,    7,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void password_change::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<password_change *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->on_save_clicked(); break;
        case 1: _t->showMessage((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< QMessageBox::Icon(*)>(_a[3]))); break;
        case 2: _t->on_discard_clicked(); break;
        case 3: _t->on_editButton_curr_clicked(); break;
        case 4: _t->on_editButton_new_clicked(); break;
        case 5: _t->on_editButton_confirm_clicked(); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject password_change::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_meta_stringdata_password_change.data,
    qt_meta_data_password_change,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *password_change::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *password_change::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_password_change.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int password_change::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 6)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 6;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
