#pragma once

#include "types.h"
#include "main/code_02003260.h"

namespace std {

class type_info {
public:
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    type_info();
    virtual ~type_info();
    /* 04 */ const char *mUnk_04;
};

} // namespace std

BOOL func_020db270(std::type_info *type, std::type_info *other);

namespace abi {

class __class_type_info : public std::type_info {
public:
    __class_type_info();
    virtual ~__class_type_info();
};

class __vmi_class_type_info : public __class_type_info {
public:
    virtual ~__vmi_class_type_info();
};

class __si_class_type_info : public __class_type_info {
public:
    virtual ~__si_class_type_info();
};

} // namespace abi
