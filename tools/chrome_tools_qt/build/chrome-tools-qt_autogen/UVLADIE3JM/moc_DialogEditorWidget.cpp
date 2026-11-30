/****************************************************************************
** Meta object code from reading C++ file 'DialogEditorWidget.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../src/DialogEditorWidget.h"
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'DialogEditorWidget.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_DialogEditorWidget_t {
    uint offsetsAndSizes[36];
    char stringdata0[19];
    char stringdata1[14];
    char stringdata2[1];
    char stringdata3[4];
    char stringdata4[8];
    char stringdata5[22];
    char stringdata6[23];
    char stringdata7[18];
    char stringdata8[11];
    char stringdata9[11];
    char stringdata10[13];
    char stringdata11[9];
    char stringdata12[11];
    char stringdata13[20];
    char stringdata14[12];
    char stringdata15[24];
    char stringdata16[4];
    char stringdata17[16];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_DialogEditorWidget_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_DialogEditorWidget_t qt_meta_stringdata_DialogEditorWidget = {
    {
        QT_MOC_LITERAL(0, 18),  // "DialogEditorWidget"
        QT_MOC_LITERAL(19, 13),  // "statusMessage"
        QT_MOC_LITERAL(33, 0),  // ""
        QT_MOC_LITERAL(34, 3),  // "msg"
        QT_MOC_LITERAL(38, 7),  // "isError"
        QT_MOC_LITERAL(46, 21),  // "dialogWizardRequested"
        QT_MOC_LITERAL(68, 22),  // "onTreeSelectionChanged"
        QT_MOC_LITERAL(91, 17),  // "onApplyAndCompile"
        QT_MOC_LITERAL(109, 10),  // "onAddState"
        QT_MOC_LITERAL(120, 10),  // "onAddReply"
        QT_MOC_LITERAL(131, 12),  // "onDeleteNode"
        QT_MOC_LITERAL(144, 8),  // "onMoveUp"
        QT_MOC_LITERAL(153, 10),  // "onMoveDown"
        QT_MOC_LITERAL(164, 19),  // "onOpenDSourceDialog"
        QT_MOC_LITERAL(184, 11),  // "onNewDialog"
        QT_MOC_LITERAL(196, 23),  // "onPlaytestChoiceClicked"
        QT_MOC_LITERAL(220, 3),  // "idx"
        QT_MOC_LITERAL(224, 15)   // "onResetPlaytest"
    },
    "DialogEditorWidget",
    "statusMessage",
    "",
    "msg",
    "isError",
    "dialogWizardRequested",
    "onTreeSelectionChanged",
    "onApplyAndCompile",
    "onAddState",
    "onAddReply",
    "onDeleteNode",
    "onMoveUp",
    "onMoveDown",
    "onOpenDSourceDialog",
    "onNewDialog",
    "onPlaytestChoiceClicked",
    "idx",
    "onResetPlaytest"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_DialogEditorWidget[] = {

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
       5,    0,  106,    2, 0x06,    6 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       6,    0,  107,    2, 0x08,    7 /* Private */,
       7,    0,  108,    2, 0x08,    8 /* Private */,
       8,    0,  109,    2, 0x08,    9 /* Private */,
       9,    0,  110,    2, 0x08,   10 /* Private */,
      10,    0,  111,    2, 0x08,   11 /* Private */,
      11,    0,  112,    2, 0x08,   12 /* Private */,
      12,    0,  113,    2, 0x08,   13 /* Private */,
      13,    0,  114,    2, 0x08,   14 /* Private */,
      14,    0,  115,    2, 0x08,   15 /* Private */,
      15,    1,  116,    2, 0x08,   16 /* Private */,
      17,    0,  119,    2, 0x08,   18 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString, QMetaType::Bool,    3,    4,
    QMetaType::Void, QMetaType::QString,    3,
    QMetaType::Void,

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
    QMetaType::Void, QMetaType::Int,   16,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject DialogEditorWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_DialogEditorWidget.offsetsAndSizes,
    qt_meta_data_DialogEditorWidget,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_DialogEditorWidget_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<DialogEditorWidget, std::true_type>,
        // method 'statusMessage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'statusMessage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'dialogWizardRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onTreeSelectionChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onApplyAndCompile'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onAddState'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onAddReply'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onDeleteNode'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onMoveUp'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onMoveDown'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onOpenDSourceDialog'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onNewDialog'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onPlaytestChoiceClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'onResetPlaytest'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void DialogEditorWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<DialogEditorWidget *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->statusMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[2]))); break;
        case 1: _t->statusMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 2: _t->dialogWizardRequested(); break;
        case 3: _t->onTreeSelectionChanged(); break;
        case 4: _t->onApplyAndCompile(); break;
        case 5: _t->onAddState(); break;
        case 6: _t->onAddReply(); break;
        case 7: _t->onDeleteNode(); break;
        case 8: _t->onMoveUp(); break;
        case 9: _t->onMoveDown(); break;
        case 10: _t->onOpenDSourceDialog(); break;
        case 11: _t->onNewDialog(); break;
        case 12: _t->onPlaytestChoiceClicked((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 13: _t->onResetPlaytest(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (DialogEditorWidget::*)(const QString & , bool );
            if (_t _q_method = &DialogEditorWidget::statusMessage; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (DialogEditorWidget::*)();
            if (_t _q_method = &DialogEditorWidget::dialogWizardRequested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
    }
}

const QMetaObject *DialogEditorWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *DialogEditorWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_DialogEditorWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int DialogEditorWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
void DialogEditorWidget::statusMessage(const QString & _t1, bool _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 2
void DialogEditorWidget::dialogWizardRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
