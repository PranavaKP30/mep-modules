/****************************************************************************
** Meta object code from reading C++ file 'widget.hpp'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../widget.hpp"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'widget.hpp' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_UI__RTWindow_t {
    QByteArrayData data[1];
    char stringdata0[13];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_UI__RTWindow_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_UI__RTWindow_t qt_meta_stringdata_UI__RTWindow = {
    {
QT_MOC_LITERAL(0, 0, 12) // "UI::RTWindow"

    },
    "UI::RTWindow"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_UI__RTWindow[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       0,    0, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

       0        // eod
};

void UI::RTWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    (void)_o;
    (void)_id;
    (void)_c;
    (void)_a;
}

QT_INIT_METAOBJECT const QMetaObject UI::RTWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_UI__RTWindow.data,
    qt_meta_data_UI__RTWindow,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *UI::RTWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *UI::RTWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_UI__RTWindow.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int UI::RTWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    return _id;
}
struct qt_meta_stringdata_UI__Panel_t {
    QByteArrayData data[20];
    char stringdata0[261];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_UI__Panel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_UI__Panel_t qt_meta_stringdata_UI__Panel = {
    {
QT_MOC_LITERAL(0, 0, 9), // "UI::Panel"
QT_MOC_LITERAL(1, 10, 15), // "updateBlockInfo"
QT_MOC_LITERAL(2, 26, 0), // ""
QT_MOC_LITERAL(3, 27, 19), // "updateBlockChannels"
QT_MOC_LITERAL(4, 47, 10), // "IO::Block*"
QT_MOC_LITERAL(5, 58, 5), // "block"
QT_MOC_LITERAL(6, 64, 19), // "showRealTimeDisplay"
QT_MOC_LITERAL(7, 84, 19), // "hideRealTimeDisplay"
QT_MOC_LITERAL(8, 104, 13), // "syncBlockInfo"
QT_MOC_LITERAL(9, 118, 14), // "showChannelTab"
QT_MOC_LITERAL(10, 133, 14), // "showDisplayTab"
QT_MOC_LITERAL(11, 148, 16), // "buildChannelList"
QT_MOC_LITERAL(12, 165, 10), // "screenshot"
QT_MOC_LITERAL(13, 176, 5), // "apply"
QT_MOC_LITERAL(14, 182, 7), // "showTab"
QT_MOC_LITERAL(15, 190, 5), // "index"
QT_MOC_LITERAL(16, 196, 15), // "activateChannel"
QT_MOC_LITERAL(17, 212, 6), // "active"
QT_MOC_LITERAL(18, 219, 19), // "removeBlockChannels"
QT_MOC_LITERAL(19, 239, 21) // "syncChannelProperties"

    },
    "UI::Panel\0updateBlockInfo\0\0"
    "updateBlockChannels\0IO::Block*\0block\0"
    "showRealTimeDisplay\0hideRealTimeDisplay\0"
    "syncBlockInfo\0showChannelTab\0"
    "showDisplayTab\0buildChannelList\0"
    "screenshot\0apply\0showTab\0index\0"
    "activateChannel\0active\0removeBlockChannels\0"
    "syncChannelProperties"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_UI__Panel[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      14,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   84,    2, 0x06 /* Public */,
       3,    1,   85,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       6,    0,   88,    2, 0x0a /* Public */,
       7,    0,   89,    2, 0x0a /* Public */,
       8,    0,   90,    2, 0x08 /* Private */,
       9,    0,   91,    2, 0x08 /* Private */,
      10,    0,   92,    2, 0x08 /* Private */,
      11,    0,   93,    2, 0x08 /* Private */,
      12,    0,   94,    2, 0x08 /* Private */,
      13,    0,   95,    2, 0x08 /* Private */,
      14,    1,   96,    2, 0x08 /* Private */,
      16,    1,   99,    2, 0x08 /* Private */,
      18,    1,  102,    2, 0x08 /* Private */,
      19,    0,  105,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 4,    5,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   15,
    QMetaType::Void, QMetaType::Bool,   17,
    QMetaType::Void, 0x80000000 | 4,    5,
    QMetaType::Void,

       0        // eod
};

void UI::Panel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Panel *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->updateBlockInfo(); break;
        case 1: _t->updateBlockChannels((*reinterpret_cast< IO::Block*(*)>(_a[1]))); break;
        case 2: _t->showRealTimeDisplay(); break;
        case 3: _t->hideRealTimeDisplay(); break;
        case 4: _t->syncBlockInfo(); break;
        case 5: _t->showChannelTab(); break;
        case 6: _t->showDisplayTab(); break;
        case 7: _t->buildChannelList(); break;
        case 8: _t->screenshot(); break;
        case 9: _t->apply(); break;
        case 10: _t->showTab((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 11: _t->activateChannel((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 12: _t->removeBlockChannels((*reinterpret_cast< IO::Block*(*)>(_a[1]))); break;
        case 13: _t->syncChannelProperties(); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 1:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< IO::Block* >(); break;
            }
            break;
        case 12:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< IO::Block* >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (Panel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Panel::updateBlockInfo)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (Panel::*)(IO::Block * );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Panel::updateBlockChannels)) {
                *result = 1;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject UI::Panel::staticMetaObject = { {
    QMetaObject::SuperData::link<Widgets::Panel::staticMetaObject>(),
    qt_meta_stringdata_UI__Panel.data,
    qt_meta_data_UI__Panel,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *UI::Panel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *UI::Panel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_UI__Panel.stringdata0))
        return static_cast<void*>(this);
    return Widgets::Panel::qt_metacast(_clname);
}

int UI::Panel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = Widgets::Panel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 14)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 14)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    }
    return _id;
}

// SIGNAL 0
void UI::Panel::updateBlockInfo()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void UI::Panel::updateBlockChannels(IO::Block * _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
