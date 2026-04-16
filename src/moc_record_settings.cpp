/****************************************************************************
** Meta object code from reading C++ file 'record_settings.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "record_settings.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'record_settings.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_record_settings_t {
    QByteArrayData data[13];
    char stringdata0[199];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_record_settings_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_record_settings_t qt_meta_stringdata_record_settings = {
    {
QT_MOC_LITERAL(0, 0, 15), // "record_settings"
QT_MOC_LITERAL(1, 16, 18), // "on_discard_clicked"
QT_MOC_LITERAL(2, 35, 0), // ""
QT_MOC_LITERAL(3, 36, 28), // "on_editButton_ipaddr_clicked"
QT_MOC_LITERAL(4, 65, 28), // "on_editButton_portno_clicked"
QT_MOC_LITERAL(5, 94, 17), // "on_modify_clicked"
QT_MOC_LITERAL(6, 112, 11), // "showMessage"
QT_MOC_LITERAL(7, 124, 5), // "title"
QT_MOC_LITERAL(8, 130, 4), // "text"
QT_MOC_LITERAL(9, 135, 17), // "QMessageBox::Icon"
QT_MOC_LITERAL(10, 153, 4), // "icon"
QT_MOC_LITERAL(11, 158, 17), // "on_record_clicked"
QT_MOC_LITERAL(12, 176, 22) // "on_stop_record_clicked"

    },
    "record_settings\0on_discard_clicked\0\0"
    "on_editButton_ipaddr_clicked\0"
    "on_editButton_portno_clicked\0"
    "on_modify_clicked\0showMessage\0title\0"
    "text\0QMessageBox::Icon\0icon\0"
    "on_record_clicked\0on_stop_record_clicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_record_settings[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   49,    2, 0x08 /* Private */,
       3,    0,   50,    2, 0x08 /* Private */,
       4,    0,   51,    2, 0x08 /* Private */,
       5,    0,   52,    2, 0x08 /* Private */,
       6,    3,   53,    2, 0x08 /* Private */,
      11,    0,   60,    2, 0x08 /* Private */,
      12,    0,   61,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, 0x80000000 | 9,    7,    8,   10,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void record_settings::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<record_settings *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->on_discard_clicked(); break;
        case 1: _t->on_editButton_ipaddr_clicked(); break;
        case 2: _t->on_editButton_portno_clicked(); break;
        case 3: _t->on_modify_clicked(); break;
        case 4: _t->showMessage((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< QMessageBox::Icon(*)>(_a[3]))); break;
        case 5: _t->on_record_clicked(); break;
        case 6: _t->on_stop_record_clicked(); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject record_settings::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_meta_stringdata_record_settings.data,
    qt_meta_data_record_settings,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *record_settings::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *record_settings::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_record_settings.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int record_settings::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 7;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
