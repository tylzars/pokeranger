#pragma once

#include "types.h"
#include "main/code_0208e818.h"
#include "main/code_020878ac.h"

class UnkStruct_0201e8d0B;
class UnkStruct_021033d4;

UnkStruct_0201e8d0B *func_ov013_020feab8(UnkStruct_021033d4 *a, s32 b, s32 c);

class UnkStruct_0208e818B : public UnkStruct_0208e818 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
};
