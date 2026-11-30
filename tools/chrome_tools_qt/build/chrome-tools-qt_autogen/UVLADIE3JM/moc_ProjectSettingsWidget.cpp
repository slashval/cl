/****************************************************************************
** Meta object code from reading C++ file 'ProjectSettingsWidget.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../src/ProjectSettingsWidget.h"
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'ProjectSettingsWidget.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_ProjectSettingsWidget_t {
    uint offsetsAndSizes[28];
    char stringdata0[22];
    char stringdata1[14];
    char stringdata2[1];
    char stringdata3[4];
    char stringdata4[8];
    char stringdata5[15];
    char stringdata6[6];
    char stringdata7[5];
    char stringdata8[30];
    char stringdata9[14];
    char stringdata10[14];
    char stringdata11[17];
    char stringdata12[12];
    char stringdata13[15];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_ProjectSettingsWidget_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_ProjectSettingsWidget_t qt_meta_stringdata_ProjectSettingsWidget = {
    {
        QT_MOC_LITERAL(0, 21),  // "ProjectSettingsWidget"
        QT_MOC_LITERAL(22, 13),  // "statusMessage"
        QT_MOC_LITERAL(36, 0),  // ""
        QT_MOC_LITERAL(37, 3),  // "msg"
        QT_MOC_LITERAL(41, 7),  // "isError"
        QT_MOC_LITERAL(49, 14),  // "projectChanged"
        QT_MOC_LITERAL(64, 5),  // "title"
        QT_MOC_LITERAL(70, 4),  // "path"
        QT_MOC_LITERAL(75, 29),  // "openNewProjectWizardRequested"
        QT_MOC_LITERAL(105, 13),  // "onSaveClicked"
        QT_MOC_LITERAL(119, 13),  // "onAddPartyRow"
        QT_MOC_LITERAL(133, 16),  // "onRemovePartyRow"
        QT_MOC_LITERAL(150, 11),  // "onAddVarRow"
        QT_MOC_LITERAL(162, 14)   // "onRemoveVarRow"
    },
    "ProjectSettingsWidget",
    "statusMessage",
    "",
    "msg",
    "isError",
    "projectChanged",
    "title",
    "path",
    "openNewProjectWizardRequested",
    "onSaveClicked",
    "onAddPartyRow",
    "onRemovePartyRow",
    "onAddVarRow",
    "onRemoveVarRow"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_ProjectSettingsWidget[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       4,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    2,   68,    2, 0x06,    1 /* Public */,
       1,    1,   73,    2, 0x26,    4 /* Public | MethodCloned */,
       5,    2,   76,    2, 0x06,    6 /* Public */,
       8,    0,   81,    2, 0x06,    9 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       9,    0,   82,    2, 0x08,   10 /* Private */,
      10,    0,   83,    2, 0x08,   11 /* Private */,
      11,    0,   84,    2, 0x08,   12 /* Private */,
      12,    0,   85,    2, 0x08,   13 /* Private */,
      13,    0,   86,    2, 0x08,   14 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString, QMetaType::Bool,    3,    4,
    QMetaType::Void, QMetaType::QString,    3,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,    6,    7,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject ProjectSettingsWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_ProjectSettingsWidget.offsetsAndSizes,
    qt_meta_data_ProjectSettingsWidget,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_ProjectSettingsWidget_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<ProjectSettingsWidget, std::true_type>,
        // method 'statusMessage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'statusMessage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'projectChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'openNewProjectWizardRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onSaveClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onAddPartyRow'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onRemovePartyRow'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onAddVarRow'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onRemoveVarRow'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void ProjectSettingsWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ProjectSettingsWidget *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->statusMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[2]))); break;
        case 1: _t->statusMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 2: _t->projectChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 3: _t->openNewProjectWizardRequested(); break;
        case 4: _t->onSaveClicked(); break;
        case 5: _t->onAddPartyRow(); break;
        case 6: _t->onRemovePartyRow(); break;
        case 7: _t->onAddVarRow(); break;
        case 8: _t->onRemoveVarRow(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (ProjectSettingsWidget::*)(const QString & , bool );
            if (_t _q_method = &ProjectSettingsWidget::statusMessage; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (ProjectSettingsWidget::*)(const QString & , const QString & );
            if (_t _q_method = &ProjectSettingsWidget::projectChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (ProjectSettingsWidget::*)();
            if (_t _q_method = &ProjectSettingsWidget::openNewProjectWizardRequested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
    }
}

const QMetaObject *ProjectSettingsWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ProjectSettingsWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ProjectSettingsWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int ProjectSettingsWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 9;
    }
    return _id;
}

// SIGNAL 0
void ProjectSettingsWidget::statusMessage(const QString & _t1, bool _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 2
void ProjectSettingsWidget::projectChanged(const QString & _t1, const QString & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void ProjectSettingsWidget::openNewProjectWizardRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
