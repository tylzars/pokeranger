#include "main/code_0200cc8c.h"
#include "main/code_0201dba4.h"
#include "fixed_vector_math_4.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02047210.h"

#pragma thumb off

void ModeBase::func_v104(u8 a) {}

void ModeMgr::func_v104(u8 a) {
    if (mUnk_00064 != 0) {
        mUnk_00064->func_v104(a);
    }
}

void func_0200cd34(Vec3 *a, Vec3 *b) {
    *a = *b;
}

s32 func_0200cd28(Vec3 *a, Vec3 *b) {
    return VEC_DotProduct(a, b);
}

void func_0200cd0c(Vec3 *a, Vec3 *b) {
    *a = *b;
}

void func_0200ccdc(Vec3 *a, Vec3 *b, s32 c) {
    *a = *func_020b13b4(b, c);
}

void func_0200ccac(Vec3 *a, Vec3 *b, Vec3 *c) {
    *a = *func_020b141c(b, c);
}

s32 func_0200cca0(Vec3 *a) {
    return VEC_Mag(a);
}

void func_0200cc9c() {}

Vec3 func_0200cc8c(void *a, Vec3 *b) {
    return *b;
}
