#include "main/code_020db178.h"
#include "main/code_020d580c.h"

#pragma thumb off
#pragma optimize_for_size off

std::type_info::~type_info() {}

s32 func_020db270(std::type_info *a, std::type_info *b) {
    if (a == b || func_020d580c(a->mUnk_04, b->mUnk_04) == 0) {
        return 1;
    }
    return 0;
}

abi::__class_type_info::~__class_type_info() {}

abi::__si_class_type_info::~__si_class_type_info() {}

abi::__vmi_class_type_info::~__vmi_class_type_info() {}
