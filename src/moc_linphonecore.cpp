/****************************************************************************
** Meta object code from reading C++ file 'linphonecore.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "linphonecore.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'linphonecore.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_Core_t {
    QByteArrayData data[17];
    char stringdata0[190];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_Core_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_Core_t qt_meta_stringdata_Core = {
    {
QT_MOC_LITERAL(0, 0, 4), // "Core"
QT_MOC_LITERAL(1, 5, 16), // "callStateChanged"
QT_MOC_LITERAL(2, 22, 0), // ""
QT_MOC_LITERAL(3, 23, 13), // "LinphoneCall*"
QT_MOC_LITERAL(4, 37, 4), // "call"
QT_MOC_LITERAL(5, 42, 17), // "LinphoneCallState"
QT_MOC_LITERAL(6, 60, 5), // "state"
QT_MOC_LITERAL(7, 66, 7), // "message"
QT_MOC_LITERAL(8, 74, 24), // "registrationStateChanged"
QT_MOC_LITERAL(9, 99, 7), // "QLProxy"
QT_MOC_LITERAL(10, 107, 3), // "cfg"
QT_MOC_LITERAL(11, 111, 25), // "LinphoneRegistrationState"
QT_MOC_LITERAL(12, 137, 18), // "call_state_emitter"
QT_MOC_LITERAL(13, 156, 5), // "char*"
QT_MOC_LITERAL(14, 162, 7), // "address"
QT_MOC_LITERAL(15, 170, 11), // "const char*"
QT_MOC_LITERAL(16, 182, 7) // "iterate"

    },
    "Core\0callStateChanged\0\0LinphoneCall*\0"
    "call\0LinphoneCallState\0state\0message\0"
    "registrationStateChanged\0QLProxy\0cfg\0"
    "LinphoneRegistrationState\0call_state_emitter\0"
    "char*\0address\0const char*\0iterate"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Core[] = {

 // content:
       8,       // revision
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
      12,    3,   46,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      16,    0,   53,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3, 0x80000000 | 5, QMetaType::QString,    4,    6,    7,
    QMetaType::Void, 0x80000000 | 9, 0x80000000 | 11,   10,    6,
    QMetaType::Void, 0x80000000 | 13, 0x80000000 | 5, 0x80000000 | 15,   14,    6,    7,

 // slots: parameters
    QMetaType::Void,

       0        // eod
};

void Core::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Core *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->callStateChanged((*reinterpret_cast< LinphoneCall*(*)>(_a[1])),(*reinterpret_cast< LinphoneCallState(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3]))); break;
        case 1: _t->registrationStateChanged((*reinterpret_cast< QLProxy(*)>(_a[1])),(*reinterpret_cast< LinphoneRegistrationState(*)>(_a[2]))); break;
        case 2: _t->call_state_emitter((*reinterpret_cast< char*(*)>(_a[1])),(*reinterpret_cast< LinphoneCallState(*)>(_a[2])),(*reinterpret_cast< const char*(*)>(_a[3]))); break;
        case 3: _t->iterate(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (Core::*)(LinphoneCall * , LinphoneCallState , const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Core::callStateChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (Core::*)(QLProxy , LinphoneRegistrationState );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Core::registrationStateChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (Core::*)(char * , LinphoneCallState , const char * );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Core::call_state_emitter)) {
                *result = 2;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject Core::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_Core.data,
    qt_meta_data_Core,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *Core::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Core::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Core.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int Core::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
void Core::callStateChanged(LinphoneCall * _t1, LinphoneCallState _t2, const QString & _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void Core::registrationStateChanged(QLProxy _t1, LinphoneRegistrationState _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void Core::call_state_emitter(char * _t1, LinphoneCallState _t2, const char * _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
