//
// Generated file, do not edit! Created by opp_msgtool 6.0 from apps/wtow/FollowPacket.msg.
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
#include "FollowPacket_m.h"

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

Register_Class(FollowPacket)

FollowPacket::FollowPacket() : ::inet::FieldsChunk()
{
}

FollowPacket::FollowPacket(const FollowPacket& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

FollowPacket::~FollowPacket()
{
}

FollowPacket& FollowPacket::operator=(const FollowPacket& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void FollowPacket::copy(const FollowPacket& other)
{
    this->pktTimestamp = other.pktTimestamp;
    this->timeStarted = other.timeStarted;
    this->spacing = other.spacing;
    this->followSpeed = other.followSpeed;
    this->end = other.end;
}

void FollowPacket::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->pktTimestamp);
    doParsimPacking(b,this->timeStarted);
    doParsimPacking(b,this->spacing);
    doParsimPacking(b,this->followSpeed);
    doParsimPacking(b,this->end);
}

void FollowPacket::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->pktTimestamp);
    doParsimUnpacking(b,this->timeStarted);
    doParsimUnpacking(b,this->spacing);
    doParsimUnpacking(b,this->followSpeed);
    doParsimUnpacking(b,this->end);
}

::omnetpp::simtime_t FollowPacket::getPktTimestamp() const
{
    return this->pktTimestamp;
}

void FollowPacket::setPktTimestamp(::omnetpp::simtime_t pktTimestamp)
{
    handleChange();
    this->pktTimestamp = pktTimestamp;
}

::omnetpp::simtime_t FollowPacket::getTimeStarted() const
{
    return this->timeStarted;
}

void FollowPacket::setTimeStarted(::omnetpp::simtime_t timeStarted)
{
    handleChange();
    this->timeStarted = timeStarted;
}

double FollowPacket::getSpacing() const
{
    return this->spacing;
}

void FollowPacket::setSpacing(double spacing)
{
    handleChange();
    this->spacing = spacing;
}

double FollowPacket::getFollowSpeed() const
{
    return this->followSpeed;
}

void FollowPacket::setFollowSpeed(double followSpeed)
{
    handleChange();
    this->followSpeed = followSpeed;
}

unsigned int FollowPacket::getEnd() const
{
    return this->end;
}

void FollowPacket::setEnd(unsigned int end)
{
    handleChange();
    this->end = end;
}

class FollowPacketDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_pktTimestamp,
        FIELD_timeStarted,
        FIELD_spacing,
        FIELD_followSpeed,
        FIELD_end,
    };
  public:
    FollowPacketDescriptor();
    virtual ~FollowPacketDescriptor();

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

Register_ClassDescriptor(FollowPacketDescriptor)

FollowPacketDescriptor::FollowPacketDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(inet::FollowPacket)), "inet::FieldsChunk")
{
    propertyNames = nullptr;
}

FollowPacketDescriptor::~FollowPacketDescriptor()
{
    delete[] propertyNames;
}

bool FollowPacketDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<FollowPacket *>(obj)!=nullptr;
}

const char **FollowPacketDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *FollowPacketDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int FollowPacketDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 5+base->getFieldCount() : 5;
}

unsigned int FollowPacketDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_pktTimestamp
        FD_ISEDITABLE,    // FIELD_timeStarted
        FD_ISEDITABLE,    // FIELD_spacing
        FD_ISEDITABLE,    // FIELD_followSpeed
        FD_ISEDITABLE,    // FIELD_end
    };
    return (field >= 0 && field < 5) ? fieldTypeFlags[field] : 0;
}

const char *FollowPacketDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "pktTimestamp",
        "timeStarted",
        "spacing",
        "followSpeed",
        "end",
    };
    return (field >= 0 && field < 5) ? fieldNames[field] : nullptr;
}

int FollowPacketDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "pktTimestamp") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "timeStarted") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "spacing") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "followSpeed") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "end") == 0) return baseIndex + 4;
    return base ? base->findField(fieldName) : -1;
}

const char *FollowPacketDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "omnetpp::simtime_t",    // FIELD_pktTimestamp
        "omnetpp::simtime_t",    // FIELD_timeStarted
        "double",    // FIELD_spacing
        "double",    // FIELD_followSpeed
        "unsigned int",    // FIELD_end
    };
    return (field >= 0 && field < 5) ? fieldTypeStrings[field] : nullptr;
}

const char **FollowPacketDescriptor::getFieldPropertyNames(int field) const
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

const char *FollowPacketDescriptor::getFieldProperty(int field, const char *propertyName) const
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

int FollowPacketDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    FollowPacket *pp = omnetpp::fromAnyPtr<FollowPacket>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void FollowPacketDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    FollowPacket *pp = omnetpp::fromAnyPtr<FollowPacket>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'FollowPacket'", field);
    }
}

const char *FollowPacketDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    FollowPacket *pp = omnetpp::fromAnyPtr<FollowPacket>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string FollowPacketDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    FollowPacket *pp = omnetpp::fromAnyPtr<FollowPacket>(object); (void)pp;
    switch (field) {
        case FIELD_pktTimestamp: return simtime2string(pp->getPktTimestamp());
        case FIELD_timeStarted: return simtime2string(pp->getTimeStarted());
        case FIELD_spacing: return double2string(pp->getSpacing());
        case FIELD_followSpeed: return double2string(pp->getFollowSpeed());
        case FIELD_end: return ulong2string(pp->getEnd());
        default: return "";
    }
}

void FollowPacketDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    FollowPacket *pp = omnetpp::fromAnyPtr<FollowPacket>(object); (void)pp;
    switch (field) {
        case FIELD_pktTimestamp: pp->setPktTimestamp(string2simtime(value)); break;
        case FIELD_timeStarted: pp->setTimeStarted(string2simtime(value)); break;
        case FIELD_spacing: pp->setSpacing(string2double(value)); break;
        case FIELD_followSpeed: pp->setFollowSpeed(string2double(value)); break;
        case FIELD_end: pp->setEnd(string2ulong(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'FollowPacket'", field);
    }
}

omnetpp::cValue FollowPacketDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    FollowPacket *pp = omnetpp::fromAnyPtr<FollowPacket>(object); (void)pp;
    switch (field) {
        case FIELD_pktTimestamp: return pp->getPktTimestamp().dbl();
        case FIELD_timeStarted: return pp->getTimeStarted().dbl();
        case FIELD_spacing: return pp->getSpacing();
        case FIELD_followSpeed: return pp->getFollowSpeed();
        case FIELD_end: return (omnetpp::intval_t)(pp->getEnd());
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'FollowPacket' as cValue -- field index out of range?", field);
    }
}

void FollowPacketDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    FollowPacket *pp = omnetpp::fromAnyPtr<FollowPacket>(object); (void)pp;
    switch (field) {
        case FIELD_pktTimestamp: pp->setPktTimestamp(value.doubleValue()); break;
        case FIELD_timeStarted: pp->setTimeStarted(value.doubleValue()); break;
        case FIELD_spacing: pp->setSpacing(value.doubleValue()); break;
        case FIELD_followSpeed: pp->setFollowSpeed(value.doubleValue()); break;
        case FIELD_end: pp->setEnd(omnetpp::checked_int_cast<unsigned int>(value.intValue())); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'FollowPacket'", field);
    }
}

const char *FollowPacketDescriptor::getFieldStructName(int field) const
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

omnetpp::any_ptr FollowPacketDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    FollowPacket *pp = omnetpp::fromAnyPtr<FollowPacket>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void FollowPacketDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    FollowPacket *pp = omnetpp::fromAnyPtr<FollowPacket>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'FollowPacket'", field);
    }
}

}  // namespace inet

namespace omnetpp {

}  // namespace omnetpp

