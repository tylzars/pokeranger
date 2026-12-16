#include "main/code_020413f0.h"
#include "main/unk_types.h"
#include "main/code_020446f0.h"
#include "main/code_02043d10.h"
#include "main/code_02042b68.h"
#include "main/code_0204487c.h"
#include "main/code_02041584.h"
#include "main/code_020414fc.h"
#include "code_020c1b28.h"

#pragma thumb on

int func_020413f0(UnkStruct_020346f0 *a, int b) {
    int r = func_02044728(a->mUnk_6bc, b, 0x3243);
    int l = func_02043d10(a);
    if (r < 0) {
        r = -r;
    }
    if (r < l) {
        return 1;
    }
    return 0;
}

void func_02041424(UnkStruct_020346f0 *a, int b) {
    int c = a->mUnk_6bc;
    if (b != c) {
        a->mUnk_6bc = func_0204487c(c + func_02044728(c, b, func_02042b68(a)));
        func_020415bc(a);
    }
}

void func_02041458(UnkStruct_020346f0 *a) {
    int b = func_020414fc(a);
    int c = a->mUnk_6bc;
    if (b != c) {
        a->mUnk_6bc = func_0204487c(c + func_02044728(c, b, func_02042b68(a)));
        func_020415bc(a);
    }
}

void func_02041490(UnkStruct_020346f0 *a) {
    int b = func_02041540(a);
    int c = a->mUnk_6bc;
    if (b != c) {
        a->mUnk_6bc = func_0204487c(c + func_02044728(c, b, func_02042b68(a)));
        func_020415bc(a);
    }
}

int func_020414c8(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 d = a->vfunc_76()->z - b->z;
    return func_0204487c(func_020c1b28(a->vfunc_76()->x - b->x, d));
}
