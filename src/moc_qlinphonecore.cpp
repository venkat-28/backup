/****************************************************************************
** Meta object code from reading C++ file 'qlinphonecore.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.7.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "qlinphonecore.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'qlinphonecore.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.7.0. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
struct qt_meta_stringdata_QLinphoneCore_t {
    QByteArrayData data[16];
    char stringdata0[187];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_QLinphoneCore_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_QLinphoneCore_t qt_meta_stringdata_QLinphoneCore = {
    {
QT_MOC_LITERAL(0, 0, 13), // "QLinphoneCore"
QT_MOC_LITERAL(1, 14, 16), // "callStateChanged"
QT_MOC_LITERAL(2, 31, 0), // ""
QT_MOC_LITERAL(3, 32, 13), // "LinphoneCall*"
QT_MOC_LITERAL(4, 46, 4), // "call"
QT_MOC_LITERAL(5, 51, 17), // "LinphoneCallState"
QT_MOC_LITERAL(6, 69, 5), // "state"
QT_MOC_LITERAL(7, 75, 7), // "message"
QT_MOC_LITERAL(8, 83, 24), // "registrationStateChanged"
QT_MOC_LITERAL(9, 108, 7), // "QLProxy"
QT_MOC_LITERAL(10, 116, 3), // "cfg"
QT_MOC_LITERAL(11, 120, 25), // "LinphoneRegistrationState"
QT_MOC_LITERAL(12, 146, 18), // "call_state_emitter"
QT_MOC_LITERAL(13, 165, 5), // "char*"
QT_MOC_LITERAL(14, 171, 7), // "address"
QT_MOC_LITERAL(15, 179, 7) // "iterate"

    },
    "QLinphoneCore\0callStateChanged\0\0"
    "LinphoneCall*\0call\0LinphoneCallState\0"
    "state\0message\0registrationStateChanged\0"
    "QLProxy\0cfg\0LinphoneRegistrationState\0"
    "call_state_emitter\0char*\0address\0"
    "iterate"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_QLinphoneCore[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       4,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    3,   34,    2, 0x06 /* Public */,
       8,    2,   41,    2, 0x06 /* Public */,
      12,    2,   46,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      15,    0,   51,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3, 0x80000000 | 5, QMetaType::QString,    4,    6,    7,
    QMetaType::Void, 0x80000000 | 9, 0x80000000 | 11,   10,    6,
    QMetaType::Void, 0x80000000 | 13, 0x80000000 | 5,   14,    6,

 // slots: parameters
    QMetaType::Void,

       0        // eod
};

void QLinphoneCore::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        QLinphoneCore *_t = static_cast<QLinphoneCore *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->callStateChanged((*reinterpret_cast< LinphoneCall*(*)>(_a[1])),(*reinterpret_cast< LinphoneCallState(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3]))); break;
        case 1: _t->registrationStateChanged((*reinterpret_cast< QLProxy(*)>(_a[1])),(*reinterpret_cast< LinphoneRegistrationState(*)>(_a[2]))); break;
        case 2: _t->call_state_emitter((*reinterpret_cast< char*(*)>(_a[1])),(*reinterpret_cast< LinphoneCallState(*)>(_a[2]))); break;
        case 3: _t->iterate(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        void **func = reinterpret_cast<void **>(_a[1]);
        {
            typedef void (QLinphoneCore::*_t)(LinphoneCall * , LinphoneCallState , const QString & );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&QLinphoneCore::callStateChanged)) {
                *result = 0;
                return;
            }
        }
        {
            typedef void (QLinphoneCore::*_t)(QLProxy , LinphoneRegistrationState );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&QLinphoneCore::registrationStateChanged)) {
                *result = 1;
                return;
            }
        }
        {
            typedef void (QLinphoneCore::*_t)(char * , LinphoneCallState );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&QLinphoneCore::call_state_emitter)) {
                *result = 2;
                return;
            }
        }
    }
}

const QMetaObject QLinphoneCore::staticMetaObject = {
    { &QObject::staticMetaObject, qt_meta_stringdata_QLinphoneCore.data,
      qt_meta_data_QLinphoneCore,  qt_static_metacall, Q_NULLPTR, Q_NULLPTR}
};


const QMetaObject *QLinphoneCore::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *QLinphoneCore::qt_metacast(const char *_clname)
{
    if (!_clname) return Q_NULLPTR;
    if (!strcmp(_clname, qt_meta_stringdata_QLinphoneCore.stringdata0))
        return static_cast<void*>(const_cast< QLinphoneCore*>(this));
    return QObject::qt_metacast(_clname);
}

int QLinphoneCore::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 4)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 4;
    }
    return _id;
}

// SIGNAL 0
void QLinphoneCore::callStateChanged(LinphoneCall * _t1, LinphoneCallState _t2, const QString & _t3)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void QLinphoneCore::registrationStateChanged(QLProxy _t1, LinphoneRegistrationState _t2)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void QLinphoneCore::call_state_emitter(char * _t1, LinphoneCallState _t2)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
QT_END_MOC_NAMESPACE
