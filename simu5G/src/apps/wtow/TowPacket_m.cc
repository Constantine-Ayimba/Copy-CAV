//
// Generated file, do not edit! Created by opp_msgtool 6.0 from apps/wtow/TowPacket.msg.
//

// Disable warnings about unused variables, empty switch stmts, etc:
#ifdef _MSC_VER
#  pragma warning(disable:4101)
#  pragma warning(disable:4065)
#endif

#if defined(__clang__)
#  pragma clang diagnostic ignored "-Wshadow"
#  pragma clang diagnostic ignored "-Wconversion"
#  pragma clang diagnostic ignored "-Wunused-parameter"
#  pragma clang diagnostic ignored "-Wc++98-compat"
#  pragma clang diagnostic ignored "-Wunreachable-code-break"
#  pragma clang diagnostic ignored "-Wold-style-cast"
#elif defined(__GNUC__)
#  pragma GCC diagnostic ignored "-Wshadow"
#  pragma GCC diagnostic ignored "-Wconversion"
#  pragma GCC diagnostic ignored "-Wunused-parameter"
#  pragma GCC diagnostic ignored "-Wold-style-cast"
#  pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
#  pragma GCC diagnostic ignored "-Wfloat-conversion"
#endif

#include <iostream>
#include <sstream>
#include <memory>
#include <type_traits>
#include "TowPacket_m.h"

namespace omnetpp {

// Template pack/unpack rules. They are declared *after* a1l type-specific pack functions for multiple reasons.
// They are in the omnetpp namespace, to allow them to be found by argument-dependent lookup via the cCommBuffer argument

// Packing/unpacking an std::vector
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::vector<T,A>& v)
{
    int n = v.size();
    doParsimPacking(buffer, n);
    for (int i = 0; i < n; i++)
        doParsimPacking(buffer, v[i]);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::vector<T,A>& v)
{
    int n;
    doParsimUnpacking(buffer, n);
    v.resize(n);
    for (int i = 0; i < n; i++)
        doParsimUnpacking(buffer, v[i]);
}

// Packing/unpacking an std::list
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::list<T,A>& l)
{
    doParsimPacking(buffer, (int)l.size());
    for (typename std::list<T,A>::const_iterator it = l.begin(); it != l.end(); ++it)
        doParsimPacking(buffer, (T&)*it);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::list<T,A>& l)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        l.push_back(T());
        doParsimUnpacking(buffer, l.back());
    }
}

// Packing/unpacking an std::set
template<typename T, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::set<T,Tr,A>& s)
{
    doParsimPacking(buffer, (int)s.size());
    for (typename std::set<T,Tr,A>::const_iterator it = s.begin(); it != s.end(); ++it)
        doParsimPacking(buffer, *it);
}

template<typename T, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::set<T,Tr,A>& s)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        T x;
        doParsimUnpacking(buffer, x);
        s.insert(x);
    }
}

// Packing/unpacking an std::map
template<typename K, typename V, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::map<K,V,Tr,A>& m)
{
    doParsimPacking(buffer, (int)m.size());
    for (typename std::map<K,V,Tr,A>::const_iterator it = m.begin(); it != m.end(); ++it) {
        doParsimPacking(buffer, it->first);
        doParsimPacking(buffer, it->second);
    }
}

template<typename K, typename V, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::map<K,V,Tr,A>& m)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        K k; V v;
        doParsimUnpacking(buffer, k);
        doParsimUnpacking(buffer, v);
        m[k] = v;
    }
}

// Default pack/unpack function for arrays
template<typename T>
void doParsimArrayPacking(omnetpp::cCommBuffer *b, const T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimPacking(b, t[i]);
}

template<typename T>
void doParsimArrayUnpacking(omnetpp::cCommBuffer *b, T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimUnpacking(b, t[i]);
}

// Default rule to prevent compiler from choosing base class' doParsimPacking() function
template<typename T>
void doParsimPacking(omnetpp::cCommBuffer *, const T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimPacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

template<typename T>
void doParsimUnpacking(omnetpp::cCommBuffer *, T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimUnpacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

}  // namespace omnetpp

namespace inet {

Register_Class(TowPacket)

TowPacket::TowPacket() : ::inet::FieldsChunk()
{
}

TowPacket::TowPacket(const TowPacket& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

TowPacket::~TowPacket()
{
}

TowPacket& TowPacket::operator=(const TowPacket& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void TowPacket::copy(const TowPacket& other)
{
    this->CarlaID = other.CarlaID;
    this->pktTimestamp = other.pktTimestamp;
    this->X_ord = other.X_ord;
    this->Y_ord = other.Y_ord;
    this->Z_ord = other.Z_ord;
    this->velocity = other.velocity;
}

void TowPacket::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->CarlaID);
    doParsimPacking(b,this->pktTimestamp);
    doParsimPacking(b,this->X_ord);
    doParsimPacking(b,this->Y_ord);
    doParsimPacking(b,this->Z_ord);
    doParsimPacking(b,this->velocity);
}

void TowPacket::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->CarlaID);
    doParsimUnpacking(b,this->pktTimestamp);
    doParsimUnpacking(b,this->X_ord);
    doParsimUnpacking(b,this->Y_ord);
    doParsimUnpacking(b,this->Z_ord);
    doParsimUnpacking(b,this->velocity);
}

unsigned int TowPacket::getCarlaID() const
{
    return this->CarlaID;
}

void TowPacket::setCarlaID(unsigned int CarlaID)
{
    handleChange();
    this->CarlaID = CarlaID;
}

::omnetpp::simtime_t TowPacket::getPktTimestamp() const
{
    return this->pktTimestamp;
}

void TowPacket::setPktTimestamp(::omnetpp::simtime_t pktTimestamp)
{
    handleChange();
    this->pktTimestamp = pktTimestamp;
}

double TowPacket::getX_ord() const
{
    return this->X_ord;
}

void TowPacket::setX_ord(double X_ord)
{
    handleChange();
    this->X_ord = X_ord;
}

double TowPacket::getY_ord() const
{
    return this->Y_ord;
}

void TowPacket::setY_ord(double Y_ord)
{
    handleChange();
    this->Y_ord = Y_ord;
}

double TowPacket::getZ_ord() const
{
    return this->Z_ord;
}

void TowPacket::setZ_ord(double Z_ord)
{
    handleChange();
    this->Z_ord = Z_ord;
}

double TowPacket::getVelocity() const
{
    return this->velocity;
}

void TowPacket::setVelocity(double velocity)
{
    handleChange();
    this->velocity = velocity;
}

class TowPacketDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_CarlaID,
        FIELD_pktTimestamp,
        FIELD_X_ord,
        FIELD_Y_ord,
        FIELD_Z_ord,
        FIELD_velocity,
    };
  public:
    TowPacketDescriptor();
    virtual ~TowPacketDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(TowPacketDescriptor)

TowPacketDescriptor::TowPacketDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(inet::TowPacket)), "inet::FieldsChunk")
{
    propertyNames = nullptr;
}

TowPacketDescriptor::~TowPacketDescriptor()
{
    delete[] propertyNames;
}

bool TowPacketDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<TowPacket *>(obj)!=nullptr;
}

const char **TowPacketDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *TowPacketDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int TowPacketDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 6+base->getFieldCount() : 6;
}

unsigned int TowPacketDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_CarlaID
        FD_ISEDITABLE,    // FIELD_pktTimestamp
        FD_ISEDITABLE,    // FIELD_X_ord
        FD_ISEDITABLE,    // FIELD_Y_ord
        FD_ISEDITABLE,    // FIELD_Z_ord
        FD_ISEDITABLE,    // FIELD_velocity
    };
    return (field >= 0 && field < 6) ? fieldTypeFlags[field] : 0;
}

const char *TowPacketDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "CarlaID",
        "pktTimestamp",
        "X_ord",
        "Y_ord",
        "Z_ord",
        "velocity",
    };
    return (field >= 0 && field < 6) ? fieldNames[field] : nullptr;
}

int TowPacketDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "CarlaID") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "pktTimestamp") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "X_ord") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "Y_ord") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "Z_ord") == 0) return baseIndex + 4;
    if (strcmp(fieldName, "velocity") == 0) return baseIndex + 5;
    return base ? base->findField(fieldName) : -1;
}

const char *TowPacketDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "unsigned int",    // FIELD_CarlaID
        "omnetpp::simtime_t",    // FIELD_pktTimestamp
        "double",    // FIELD_X_ord
        "double",    // FIELD_Y_ord
        "double",    // FIELD_Z_ord
        "double",    // FIELD_velocity
    };
    return (field >= 0 && field < 6) ? fieldTypeStrings[field] : nullptr;
}

const char **TowPacketDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *TowPacketDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int TowPacketDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    TowPacket *pp = omnetpp::fromAnyPtr<TowPacket>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void TowPacketDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    TowPacket *pp = omnetpp::fromAnyPtr<TowPacket>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'TowPacket'", field);
    }
}

const char *TowPacketDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    TowPacket *pp = omnetpp::fromAnyPtr<TowPacket>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string TowPacketDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    TowPacket *pp = omnetpp::fromAnyPtr<TowPacket>(object); (void)pp;
    switch (field) {
        case FIELD_CarlaID: return ulong2string(pp->getCarlaID());
        case FIELD_pktTimestamp: return simtime2string(pp->getPktTimestamp());
        case FIELD_X_ord: return double2string(pp->getX_ord());
        case FIELD_Y_ord: return double2string(pp->getY_ord());
        case FIELD_Z_ord: return double2string(pp->getZ_ord());
        case FIELD_velocity: return double2string(pp->getVelocity());
        default: return "";
    }
}

void TowPacketDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    TowPacket *pp = omnetpp::fromAnyPtr<TowPacket>(object); (void)pp;
    switch (field) {
        case FIELD_CarlaID: pp->setCarlaID(string2ulong(value)); break;
        case FIELD_pktTimestamp: pp->setPktTimestamp(string2simtime(value)); break;
        case FIELD_X_ord: pp->setX_ord(string2double(value)); break;
        case FIELD_Y_ord: pp->setY_ord(string2double(value)); break;
        case FIELD_Z_ord: pp->setZ_ord(string2double(value)); break;
        case FIELD_velocity: pp->setVelocity(string2double(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'TowPacket'", field);
    }
}

omnetpp::cValue TowPacketDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    TowPacket *pp = omnetpp::fromAnyPtr<TowPacket>(object); (void)pp;
    switch (field) {
        case FIELD_CarlaID: return (omnetpp::intval_t)(pp->getCarlaID());
        case FIELD_pktTimestamp: return pp->getPktTimestamp().dbl();
        case FIELD_X_ord: return pp->getX_ord();
        case FIELD_Y_ord: return pp->getY_ord();
        case FIELD_Z_ord: return pp->getZ_ord();
        case FIELD_velocity: return pp->getVelocity();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'TowPacket' as cValue -- field index out of range?", field);
    }
}

void TowPacketDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    TowPacket *pp = omnetpp::fromAnyPtr<TowPacket>(object); (void)pp;
    switch (field) {
        case FIELD_CarlaID: pp->setCarlaID(omnetpp::checked_int_cast<unsigned int>(value.intValue())); break;
        case FIELD_pktTimestamp: pp->setPktTimestamp(value.doubleValue()); break;
        case FIELD_X_ord: pp->setX_ord(value.doubleValue()); break;
        case FIELD_Y_ord: pp->setY_ord(value.doubleValue()); break;
        case FIELD_Z_ord: pp->setZ_ord(value.doubleValue()); break;
        case FIELD_velocity: pp->setVelocity(value.doubleValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'TowPacket'", field);
    }
}

const char *TowPacketDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr TowPacketDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    TowPacket *pp = omnetpp::fromAnyPtr<TowPacket>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void TowPacketDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    TowPacket *pp = omnetpp::fromAnyPtr<TowPacket>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'TowPacket'", field);
    }
}

}  // namespace inet

namespace omnetpp {

}  // namespace omnetpp

