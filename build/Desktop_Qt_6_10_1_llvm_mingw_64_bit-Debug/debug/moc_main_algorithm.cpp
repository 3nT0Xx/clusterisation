/****************************************************************************
** Meta object code from reading C++ file 'main_algorithm.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.10.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../main_algorithm.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'main_algorithm.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.10.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN5m_algE_t {};
} // unnamed namespace

template <> constexpr inline auto m_alg::qt_create_metaobjectdata<qt_meta_tag_ZN5m_algE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "m_alg",
        "main_alg",
        "std::pair<std::vector<std::pair<double,std::pair<std::vector<std::"
        "vector<Experiment>>,std::vector<Centroid>>>>,std::vector<std::vect"
        "or<std::vector<Centroid>>>>",
        "",
        "iter_amt"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'main_alg'
        QtMocHelpers::SlotData<std::pair<std::vector<std::pair<double,std::pair<std::vector<std::vector<Experiment>>,std::vector<Centroid>> >>,std::vector<std::vector<std::vector<Centroid>> >>(int)>(1, 3, QMC::AccessPublic, 0x80000000 | 2, {{
            { QMetaType::Int, 4 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<m_alg, qt_meta_tag_ZN5m_algE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject m_alg::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN5m_algE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN5m_algE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN5m_algE_t>.metaTypes,
    nullptr
} };

void m_alg::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<m_alg *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: { std::pair<std::vector<std::pair<double,std::pair<std::vector<std::vector<Experiment>>,std::vector<Centroid>>>>,std::vector<std::vector<std::vector<Centroid>>>> _r = _t->main_alg((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<std::pair<std::vector<std::pair<double,std::pair<std::vector<std::vector<Experiment>>,std::vector<Centroid>>>>,std::vector<std::vector<std::vector<Centroid>>>>*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    }
}

const QMetaObject *m_alg::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *m_alg::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN5m_algE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int m_alg::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 1)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 1;
    }
    return _id;
}
QT_WARNING_POP
