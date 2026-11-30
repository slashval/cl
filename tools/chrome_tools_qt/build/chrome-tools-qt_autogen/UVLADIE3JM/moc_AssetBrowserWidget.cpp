/****************************************************************************
** Meta object code from reading C++ file 'AssetBrowserWidget.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../src/AssetBrowserWidget.h"
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'AssetBrowserWidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.4.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
namespace {
struct qt_meta_stringdata_AssetBrowserWidget_t {
    uint offsetsAndSizes[40];
    char stringdata0[19];
    char stringdata1[14];
    char stringdata2[1];
    char stringdata3[4];
    char stringdata4[8];
    char stringdata5[18];
    char stringdata6[10];
    char stringdata7[16];
    char stringdata8[16];
    char stringdata9[4];
    char stringdata10[10];
    char stringdata11[13];
    char stringdata12[15];
    char stringdata13[6];
    char stringdata14[12];
    char stringdata15[12];
    char stringdata16[13];
    char stringdata17[16];
    char stringdata18[20];
    char stringdata19[20];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_AssetBrowserWidget_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_AssetBrowserWidget_t qt_meta_stringdata_AssetBrowserWidget = {
    {
        QT_MOC_LITERAL(0, 18),  // "AssetBrowserWidget"
        QT_MOC_LITERAL(19, 13),  // "statusMessage"
        QT_MOC_LITERAL(33, 0),  // ""
        QT_MOC_LITERAL(34, 3),  // "msg"
        QT_MOC_LITERAL(38, 7),  // "isError"
        QT_MOC_LITERAL(46, 17),  // "openGimpRequested"
        QT_MOC_LITERAL(64, 9),  // "assetName"
        QT_MOC_LITERAL(74, 15),  // "onFilterChanged"
        QT_MOC_LITERAL(90, 15),  // "onAssetSelected"
        QT_MOC_LITERAL(106, 3),  // "row"
        QT_MOC_LITERAL(110, 9),  // "onBamTick"
        QT_MOC_LITERAL(120, 12),  // "onTogglePlay"
        QT_MOC_LITERAL(133, 14),  // "onCycleChanged"
        QT_MOC_LITERAL(148, 5),  // "cycle"
        QT_MOC_LITERAL(154, 11),  // "onExportPng"
        QT_MOC_LITERAL(166, 11),  // "onImportPng"
        QT_MOC_LITERAL(178, 12),  // "onNewGraphic"
        QT_MOC_LITERAL(191, 15),  // "onSourceChanged"
        QT_MOC_LITERAL(207, 19),  // "onImportEngineAsset"
        QT_MOC_LITERAL(227, 19)   // "onSeedStarterAssets"
    },
    "AssetBrowserWidget",
    "statusMessage",
    "",
    "msg",
    "isError",
    "openGimpRequested",
    "assetName",
    "onFilterChanged",
    "onAssetSelected",
    "row",
    "onBamTick",
    "onTogglePlay",
    "onCycleChanged",
    "cycle",
    "onExportPng",
    "onImportPng",
    "onNewGraphic",
    "onSourceChanged",
    "onImportEngineAsset",
    "onSeedStarterAssets"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_AssetBrowserWidget[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      14,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    2,   98,    2, 0x06,    1 /* Public */,
       1,    1,  103,    2, 0x26,    4 /* Public | MethodCloned */,
       5,    1,  106,    2, 0x06,    6 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       7,    0,  109,    2, 0x08,    8 /* Private */,
       8,    1,  110,    2, 0x08,    9 /* Private */,
      10,    0,  113,    2, 0x08,   11 /* Private */,
      11,    0,  114,    2, 0x08,   12 /* Private */,
      12,    1,  115,    2, 0x08,   13 /* Private */,
      14,    0,  118,    2, 0x08,   15 /* Private */,
      15,    0,  119,    2, 0x08,   16 /* Private */,
      16,    0,  120,    2, 0x08,   17 /* Private */,
      17,    0,  121,    2, 0x08,   18 /* Private */,
      18,    0,  122,    2, 0x08,   19 /* Private */,
      19,    0,  123,    2, 0x08,   20 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString, QMetaType::Bool,    3,    4,
    QMetaType::Void, QMetaType::QString,    3,
    QMetaType::Void, QMetaType::QString,    6,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    9,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   13,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject AssetBrowserWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_AssetBrowserWidget.offsetsAndSizes,
    qt_meta_data_AssetBrowserWidget,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_AssetBrowserWidget_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<AssetBrowserWidget, std::true_type>,
        // method 'statusMessage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'statusMessage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'openGimpRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'onFilterChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onAssetSelected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'onBamTick'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onTogglePlay'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onCycleChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'onExportPng'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onImportPng'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onNewGraphic'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onSourceChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onImportEngineAsset'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onSeedStarterAssets'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void AssetBrowserWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<AssetBrowserWidget *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->statusMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[2]))); break;
        case 1: _t->statusMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 2: _t->openGimpRequested((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 3: _t->onFilterChanged(); break;
        case 4: _t->onAssetSelected((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 5: _t->onBamTick(); break;
        case 6: _t->onTogglePlay(); break;
        case 7: _t->onCycleChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 8: _t->onExportPng(); break;
        case 9: _t->onImportPng(); break;
        case 10: _t->onNewGraphic(); break;
        case 11: _t->onSourceChanged(); break;
        case 12: _t->onImportEngineAsset(); break;
        case 13: _t->onSeedStarterAssets(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (AssetBrowserWidget::*)(const QString & , bool );
            if (_t _q_method = &AssetBrowserWidget::statusMessage; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (AssetBrowserWidget::*)(const QString & );
            if (_t _q_method = &AssetBrowserWidget::openGimpRequested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
    }
}

const QMetaObject *AssetBrowserWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AssetBrowserWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AssetBrowserWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int AssetBrowserWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 14)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 14)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 14;
    }
    return _id;
}

// SIGNAL 0
void AssetBrowserWidget::statusMessage(const QString & _t1, bool _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 2
void AssetBrowserWidget::openGimpRequested(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
