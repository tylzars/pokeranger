#include "main/code_020b799c.h"
#include "code_020bc990.h"
#include "main/code_02001184.h"
#include "main/code_020b7ac8.h"
#include "main/code_020b7b9c.h"

#pragma thumb on
#pragma optimization_level 0

s32 UnkStruct_020b7ac8::func_v2(s32 a, ...) {
    s32 r = func_020b7c44(data_020f500c, &mUnk_0c, mUnk_04, a);
    if (r != 0) {
        mUnk_08 = a;
    }
    return r;
}

s32 UnkStruct_020b7ac8::func_v3(s32 a, ...) {
    func_v4(0);
    return func_v2(a);
}

void UnkStruct_020b7ac8::func_v4(s32 a, ...) {
    func_020b7c28(data_020f500c, &mUnk_0c, a);
    mUnk_08 = -1;
}

s32 UnkStruct_020b7ac8::func_v5(s32 a, ...) {
    if (a != mUnk_08) {
        return 0;
    }
    return func_020b7c0c(data_020f500c, &mUnk_0c);
}

s32 UnkStruct_020b7ac8::func_v6(...) {
    return func_020b7c0c(data_020f500c, &mUnk_0c);
}

void UnkStruct_020b7ac8::func_v8(s32 a, ...) {
    func_020b7bf0(data_020f500c, &mUnk_0c, a);
}

void UnkStruct_020b7ac8::func_v9(s32 a, ...) {
    func_020b7bcc(data_020f500c, &mUnk_0c, a);
}

void UnkStruct_020b7ac8::func_v10(s32 a, ...) {
    func_020b7b9c(data_020f500c, &mUnk_0c, a);
}
