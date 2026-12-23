#pragma once

#include "types.h"
#include "Character/character_mgr.h"

namespace std {

class type_info {
public:
    static void operator delete(void *block) {
        ::operator delete(block);
    }
    type_info();
    virtual ~type_info();
    /* 04 */ const char *mUnk_04;
};

} // namespace std

BOOL IsSameType(std::type_info *type, std::type_info *other);

namespace abi {

class __function_type_info : public std::type_info {
public:
    virtual ~__function_type_info();
};

class __array_type_info : public std::type_info {
public:
    virtual ~__array_type_info();
};

class __enum_type_info : public std::type_info {
public:
    virtual ~__enum_type_info();
};

class __fundamental_type_info : public std::type_info {
public:
    virtual ~__fundamental_type_info();
};

class __class_type_info : public std::type_info {
public:
    __class_type_info();
    virtual ~__class_type_info();
};

class __si_class_type_info : public __class_type_info {
public:
    virtual ~__si_class_type_info();
};

class __vmi_class_type_info : public __class_type_info {
public:
    virtual ~__vmi_class_type_info();
};

class __pbase_type_info : public std::type_info {
public:
    virtual ~__pbase_type_info();
};

class __pointer_type_info : public __pbase_type_info {
public:
    virtual ~__pointer_type_info();
};

class __pointer_to_member_type_info : public __pbase_type_info {
public:
    virtual ~__pointer_to_member_type_info();
};

} // namespace abi
