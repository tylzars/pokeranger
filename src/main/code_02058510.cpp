#include "main/code_02058510.h"
#include "main/code_02057ffc.h"
#include "main/code_02057214.h"
#include "main/code_020585a8.h"

#pragma thumb off

s32 func_02058510(void *a, Vec3 *b, s32 c) {
    return c & func_02058524(a, b);
}

s32 func_02058524(void *a, Vec3 *b) {
    s32 r = func_02058554(a, b);
    if ((r & 0x80000000) != 0) {
        r = 0;
    }
    return r;
}

s32 func_02058540(void *a, Vec3 *b, u32 c) {
    return c & func_02058554(a, b);
}

s32 func_02058554(void *p, Vec3 *b) {
    Unk02058450E *a = (Unk02058450E *) p;
    if (a->mUnk_44 != 0) {
        Unk02058450D d;
        Unk02058450D v;
        func_02057ffc(&v, a->mUnk_44, b);
        d = v;
        return func_020585a8(a, &d);
    }
    return func_02057dcc(b);
}
