/****************************************************************************
** Meta object code from reading C++ file 'ViewModeEditorWidget.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../src/ViewModeEditorWidget.h"
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'ViewModeEditorWidget.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_ViewModeEditorWidget_t {
    uint offsetsAndSizes[32];
    char stringdata0[21];
    char stringdata1[14];
    char stringdata2[1];
    char stringdata3[4];
    char stringdata4[8];
    char stringdata5[18];
    char stringdata6[10];
    char stringdata7[7];
    char stringdata8[10];
    char stringdata9[13];
    char stringdata10[16];
    char stringdata11[21];
    char stringdata12[18];
    char stringdata13[14];
    char stringdata14[16];
    char stringdata15[22];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_ViewModeEditorWidget_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_ViewModeEditorWidget_t qt_meta_stringdata_ViewModeEditorWidget = {
    {
        QT_MOC_LITERAL(0, 20),  // "ViewModeEditorWidget"
        QT_MOC_LITERAL(21, 13),  // "statusMessage"
        QT_MOC_LITERAL(35, 0),  // ""
        QT_MOC_LITERAL(36, 3),  // "msg"
        QT_MOC_LITERAL(40, 7),  // "isError"
        QT_MOC_LITERAL(48, 17),  // "openGimpRequested"
        QT_MOC_LITERAL(66, 9),  // "assetName"
        QT_MOC_LITERAL(76, 6),  // "onSave"
        QT_MOC_LITERAL(83, 9),  // "onAddRule"
        QT_MOC_LITERAL(93, 12),  // "onRemoveRule"
        QT_MOC_LITERAL(106, 15),  // "onScreenChanged"
        QT_MOC_LITERAL(122, 20),  // "onWidgetComboChanged"
        QT_MOC_LITERAL(143, 17),  // "onInspectorEdited"
        QT_MOC_LITERAL(161, 13),  // "onPickBgColor"
        QT_MOC_LITERAL(175, 15),  // "onPickTextColor"
        QT_MOC_LITERAL(191, 21)   // "onResetScreenDefaults"
    },
    "ViewModeEditorWidget",
    "statusMessage",
    "",
    "msg",
    "isError",
    "openGimpRequested",
    "assetName",
    "onSave",
    "onAddRule",
    "onRemoveRule",
    "onScreenChanged",
    "onWidgetComboChanged",
    "onInspectorEdited",
    "onPickBgColor",
    "onPickTextColor",
    "onResetScreenDefaults"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_ViewModeEditorWidget[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      12,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    2,   86,    2, 0x06,    1 /* Public */,
       1,    1,   91,    2, 0x26,    4 /* Public | MethodCloned */,
       5,    1,   94,    2, 0x06,    6 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       7,    0,   97,    2, 0x08,    8 /* Private */,
       8,    0,   98,    2, 0x08,    9 /* Private */,
       9,    0,   99,    2, 0x08,   10 /* Private */,
      10,    0,  100,    2, 0x08,   11 /* Private */,
      11,    0,  101,    2, 0x08,   12 /* Private */,
      12,    0,  102,    2, 0x08,   13 /* Private */,
      13,    0,  103,    2, 0x08,   14 /* Private */,
      14,    0,  104,    2, 0x08,   15 /* Private */,
      15,    0,  105,    2, 0x08,   16 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString, QMetaType::Bool,    3,    4,
    QMetaType::Void, QMetaType::QString,    3,
    QMetaType::Void, QMetaType::QString,    6,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject ViewModeEditorWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_ViewModeEditorWidget.offsetsAndSizes,
    qt_meta_data_ViewModeEditorWidget,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_ViewModeEditorWidget_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<ViewModeEditorWidget, std::true_type>,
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
        // method 'onSave'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onAddRule'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onRemoveRule'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onScreenChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onWidgetComboChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onInspectorEdited'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onPickBgColor'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onPickTextColor'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onResetScreenDefaults'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void ViewModeEditorWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ViewModeEditorWidget *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->statusMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[2]))); break;
        case 1: _t->statusMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 2: _t->openGimpRequested((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 3: _t->onSave(); break;
        case 4: _t->onAddRule(); break;
        case 5: _t->onRemoveRule(); break;
        case 6: _t->onScreenChanged(); break;
        case 7: _t->onWidgetComboChanged(); break;
        case 8: _t->onInspectorEdited(); break;
        case 9: _t->onPickBgColor(); break;
        case 10: _t->onPickTextColor(); break;
        case 11: _t->onResetScreenDefaults(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (ViewModeEditorWidget::*)(const QString & , bool );
            if (_t _q_method = &ViewModeEditorWidget::statusMessage; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (ViewModeEditorWidget::*)(const QString & );
            if (_t _q_method = &ViewModeEditorWidget::openGimpRequested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
    }
}

const QMetaObject *ViewModeEditorWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ViewModeEditorWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ViewModeEditorWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int ViewModeEditorWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 12)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 12;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 12)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 12;
    }
    return _id;
}

// SIGNAL 0
void ViewModeEditorWidget::statusMessage(const QString & _t1, bool _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 2
void ViewModeEditorWidget::openGimpRequested(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
