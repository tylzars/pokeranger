#include "Runtime/type_info_classes.h"
#include "Runtime/string_append_and_compare.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

std::type_info::~type_info() {}

BOOL IsSameType(std::type_info *type, std::type_info *other) {
    if (type == other || strcmp(type->mUnk_04, other->mUnk_04) == 0) {
        return TRUE;
    }
    return FALSE;
}

abi::__function_type_info::~__function_type_info() {}

abi::__array_type_info::~__array_type_info() {}

abi::__enum_type_info::~__enum_type_info() {}

abi::__fundamental_type_info::~__fundamental_type_info() {}

abi::__class_type_info::~__class_type_info() {}

abi::__si_class_type_info::~__si_class_type_info() {}

abi::__vmi_class_type_info::~__vmi_class_type_info() {}

abi::__pbase_type_info::~__pbase_type_info() {}

abi::__pointer_type_info::~__pointer_type_info() {}

abi::__pointer_to_member_type_info::~__pointer_to_member_type_info() {}
