/****************************************************************************
** Meta object code from reading C++ file 'ScriptEditorWidget.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../src/ScriptEditorWidget.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'ScriptEditorWidget.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_ScriptHighlighter_t {
    uint offsetsAndSizes[2];
    char stringdata0[18];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_ScriptHighlighter_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_ScriptHighlighter_t qt_meta_stringdata_ScriptHighlighter = {
    {
        QT_MOC_LITERAL(0, 17)   // "ScriptHighlighter"
    },
    "ScriptHighlighter"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_ScriptHighlighter[] = {

 // content:
      10,       // revision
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

Q_CONSTINIT const QMetaObject ScriptHighlighter::staticMetaObject = { {
    QMetaObject::SuperData::link<QSyntaxHighlighter::staticMetaObject>(),
    qt_meta_stringdata_ScriptHighlighter.offsetsAndSizes,
    qt_meta_data_ScriptHighlighter,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_ScriptHighlighter_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<ScriptHighlighter, std::true_type>
    >,
    nullptr
} };

void ScriptHighlighter::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    (void)_o;
    (void)_id;
    (void)_c;
    (void)_a;
}

const QMetaObject *ScriptHighlighter::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ScriptHighlighter::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ScriptHighlighter.stringdata0))
        return static_cast<void*>(this);
    return QSyntaxHighlighter::qt_metacast(_clname);
}

int ScriptHighlighter::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QSyntaxHighlighter::qt_metacall(_c, _id, _a);
    return _id;
}
namespace {
struct qt_meta_stringdata_ScriptEditorWidget_t {
    uint offsetsAndSizes[40];
    char stringdata0[19];
    char stringdata1[14];
    char stringdata2[1];
    char stringdata3[4];
    char stringdata4[8];
    char stringdata5[22];
    char stringdata6[24];
    char stringdata7[9];
    char stringdata8[7];
    char stringdata9[15];
    char stringdata10[15];
    char stringdata11[17];
    char stringdata12[4];
    char stringdata13[12];
    char stringdata14[5];
    char stringdata15[16];
    char stringdata16[26];
    char stringdata17[29];
    char stringdata18[14];
    char stringdata19[21];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_ScriptEditorWidget_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_ScriptEditorWidget_t qt_meta_stringdata_ScriptEditorWidget = {
    {
        QT_MOC_LITERAL(0, 18),  // "ScriptEditorWidget"
        QT_MOC_LITERAL(19, 13),  // "statusMessage"
        QT_MOC_LITERAL(33, 0),  // ""
        QT_MOC_LITERAL(34, 3),  // "msg"
        QT_MOC_LITERAL(38, 7),  // "isError"
        QT_MOC_LITERAL(46, 21),  // "scriptWizardRequested"
        QT_MOC_LITERAL(68, 23),  // "jumpToResourceRequested"
        QT_MOC_LITERAL(92, 8),  // "category"
        QT_MOC_LITERAL(101, 6),  // "target"
        QT_MOC_LITERAL(108, 14),  // "saveAndCompile"
        QT_MOC_LITERAL(123, 14),  // "validateSyntax"
        QT_MOC_LITERAL(138, 16),  // "onScriptSelected"
        QT_MOC_LITERAL(155, 3),  // "idx"
        QT_MOC_LITERAL(159, 11),  // "onNewScript"
        QT_MOC_LITERAL(171, 4),  // "type"
        QT_MOC_LITERAL(176, 15),  // "onFilterCatalog"
        QT_MOC_LITERAL(192, 25),  // "onCatalogSelectionChanged"
        QT_MOC_LITERAL(218, 28),  // "onInsertSelectedCatalogEntry"
        QT_MOC_LITERAL(247, 13),  // "onCursorMoved"
        QT_MOC_LITERAL(261, 20)   // "onOpenSymbolAtCursor"
    },
    "ScriptEditorWidget",
    "statusMessage",
    "",
    "msg",
    "isError",
    "scriptWizardRequested",
    "jumpToResourceRequested",
    "category",
    "target",
    "saveAndCompile",
    "validateSyntax",
    "onScriptSelected",
    "idx",
    "onNewScript",
    "type",
    "onFilterCatalog",
    "onCatalogSelectionChanged",
    "onInsertSelectedCatalogEntry",
    "onCursorMoved",
    "onOpenSymbolAtCursor"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_ScriptEditorWidget[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      13,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       4,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    2,   92,    2, 0x06,    1 /* Public */,
       1,    1,   97,    2, 0x26,    4 /* Public | MethodCloned */,
       5,    0,  100,    2, 0x06,    6 /* Public */,
       6,    2,  101,    2, 0x06,    7 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       9,    0,  106,    2, 0x0a,   10 /* Public */,
      10,    0,  107,    2, 0x0a,   11 /* Public */,
      11,    1,  108,    2, 0x08,   12 /* Private */,
      13,    1,  111,    2, 0x08,   14 /* Private */,
      15,    0,  114,    2, 0x08,   16 /* Private */,
      16,    0,  115,    2, 0x08,   17 /* Private */,
      17,    0,  116,    2, 0x08,   18 /* Private */,
      18,    0,  117,    2, 0x08,   19 /* Private */,
      19,    0,  118,    2, 0x08,   20 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString, QMetaType::Bool,    3,    4,
    QMetaType::Void, QMetaType::QString,    3,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,    7,    8,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   12,
    QMetaType::Void, QMetaType::QString,   14,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject ScriptEditorWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_ScriptEditorWidget.offsetsAndSizes,
    qt_meta_data_ScriptEditorWidget,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_ScriptEditorWidget_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<ScriptEditorWidget, std::true_type>,
        // method 'statusMessage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'statusMessage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'scriptWizardRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'jumpToResourceRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'saveAndCompile'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'validateSyntax'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onScriptSelected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'onNewScript'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'onFilterCatalog'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onCatalogSelectionChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onInsertSelectedCatalogEntry'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onCursorMoved'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onOpenSymbolAtCursor'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void ScriptEditorWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ScriptEditorWidget *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->statusMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[2]))); break;
        case 1: _t->statusMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 2: _t->scriptWizardRequested(); break;
        case 3: _t->jumpToResourceRequested((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 4: _t->saveAndCompile(); break;
        case 5: _t->validateSyntax(); break;
        case 6: _t->onScriptSelected((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 7: _t->onNewScript((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 8: _t->onFilterCatalog(); break;
        case 9: _t->onCatalogSelectionChanged(); break;
        case 10: _t->onInsertSelectedCatalogEntry(); break;
        case 11: _t->onCursorMoved(); break;
        case 12: _t->onOpenSymbolAtCursor(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (ScriptEditorWidget::*)(const QString & , bool );
            if (_t _q_method = &ScriptEditorWidget::statusMessage; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (ScriptEditorWidget::*)();
            if (_t _q_method = &ScriptEditorWidget::scriptWizardRequested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (ScriptEditorWidget::*)(const QString & , const QString & );
            if (_t _q_method = &ScriptEditorWidget::jumpToResourceRequested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
    }
}

const QMetaObject *ScriptEditorWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ScriptEditorWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ScriptEditorWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int ScriptEditorWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 13)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 13)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 13;
    }
    return _id;
}

// SIGNAL 0
void ScriptEditorWidget::statusMessage(const QString & _t1, bool _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 2
void ScriptEditorWidget::scriptWizardRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void ScriptEditorWidget::jumpToResourceRequested(const QString & _t1, const QString & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
