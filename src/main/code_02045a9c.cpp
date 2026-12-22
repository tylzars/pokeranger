#include "main/code_02045a9c.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02046e3c.h"

#pragma thumb off

void func_02045b7c(TPTargetMgr *a) {
    TPTarget *p;
    for (p = a->mUnk_04; p != 0; p = p->mUnk_04) {
        p->vfunc_14();
    }
    a->func_02045bc0(0);
}

void func_02045b4c(TPTargetMgr *a) {
    if (func_02045ac8(a, 0) != 0) {
        a->vfunc_9(0);
    }
}

void func_02045b18(TPTargetMgr *a, s32 b, u8 c) {
    a->mUnk_08[b].mUnk_04 = c;
    a->vfunc_11(b, c == 0);
}

u8 func_02045b08(TPTargetMgr *a, s32 b) {
    return a->mUnk_08[b].mUnk_04;
}

void func_02045af8(TPTargetMgr *a, s32 b, u8 c) {
    a->mUnk_08[b].mUnk_05 = c;
}

void func_02045ae8(TPTargetMgr *a, s32 b, s32 c) {
    a->mUnk_08[b].mUnk_10 = c;
}

s32 func_02045ad8(TPTargetMgr *a, s32 b) {
    return a->mUnk_08[b].mUnk_10;
}

u8 func_02045ac8(TPTargetMgr *a, s32 b) {
    return a->mUnk_08[b].mUnk_05;
}

int func_02045a9c(TPTargetMgr *a, s32 b, s32 c) {
    u8 t = a->mUnk_08[b].mUnk_06[c];
    s32 r = 0;
    if (t == 0) {
    } else {
        if (c <= a->mUnk_08[b].mUnk_10) {
            r = 1;
        }
    }
    return r;
}
