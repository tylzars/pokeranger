#include "main/code_020db178.h"
#include "main/code_020d580c.h"

#pragma thumb off
#pragma optimize_for_size off

std::type_info::~type_info() {}

BOOL func_020db270(std::type_info *type, std::type_info *other) {
    if (type == other || func_020d580c(type->mUnk_04, other->mUnk_04) == 0) {
        return TRUE;
    }
    return FALSE;
}

abi::__class_type_info::~__class_type_info() {}

abi::__si_class_type_info::~__si_class_type_info() {}

abi::__vmi_class_type_info::~__vmi_class_type_info() {}
