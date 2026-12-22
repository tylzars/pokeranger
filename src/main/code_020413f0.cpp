#include "main/code_020413f0.h"
#include "main/code_020446f0.h"
#include "main/code_02043d10.h"
#include "main/code_02042b68.h"
#include "main/code_0204487c.h"
#include "main/code_02041584.h"
#include "main/code_020414fc.h"
#include "code_020c1b28.h"

#pragma thumb on

int UnkStruct_020346f0::func_020413f0(int b) {
    int r = func_02044728(mUnk_6bc, b, 0x3243);
    int l = func_02043d10();
    if (r < 0) {
        r = -r;
    }
    if (r < l) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_02041424(int b) {
    int c = mUnk_6bc;
    if (b != c) {
        mUnk_6bc = func_0204487c(c + func_02044728(c, b, func_02042b68()));
        func_020415bc();
    }
}

void UnkStruct_020346f0::func_02041458() {
    int b = func_020414fc();
    int c = mUnk_6bc;
    if (b != c) {
        mUnk_6bc = func_0204487c(c + func_02044728(c, b, func_02042b68()));
        func_020415bc();
    }
}

void UnkStruct_020346f0::func_02041490() {
    int b = func_02041540();
    int c = mUnk_6bc;
    if (b != c) {
        mUnk_6bc = func_0204487c(c + func_02044728(c, b, func_02042b68()));
        func_020415bc();
    }
}

int UnkStruct_020346f0::func_020414c8(Vec3 *b) {
    s32 d = vfunc_76()->z - b->z;
    return func_0204487c(func_020c1b28(vfunc_76()->x - b->x, d));
}
