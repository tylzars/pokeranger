#include "main/code_0200cc8c.h"
#include "fixed_vector_math_4.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02047210.h"
#include "main/code_020519cc.h"

#pragma thumb off

Vec3 func_0200cc8c(void *a, Vec3 *b) {
    return *b;
}

void func_0200cc9c() {}

s32 func_0200cca0(Vec3 *a) {
    return VEC_Mag(a);
}

void func_0200ccac(Vec3 *a, Vec3 *b, Vec3 *c) {
    *a = *func_020b141c(b, c);
}

void func_0200ccdc(Vec3 *a, Vec3 *b, s32 c) {
    *a = *func_020b13b4(b, c);
}

void func_0200cd0c(Vec3 *a, Vec3 *b) {
    *a = *b;
}

s32 func_0200cd28(Vec3 *a, Vec3 *b) {
    return VEC_DotProduct(a, b);
}

void func_0200cd34(Vec3 *a, Vec3 *b) {
    *a = *b;
}

void func_0200cd50(Unk02004000 *a, s32 b) {
    if (a->mUnk_64 != 0) {
        a->mUnk_64->vfunc_104(b);
    }
}

void func_0200cd78() {}
