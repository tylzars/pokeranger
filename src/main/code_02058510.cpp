#include "main/code_02058510.h"
#include "main/code_02057ffc.h"
#include "main/code_02057214.h"
#include "main/code_020585a8.h"

#pragma thumb off

s32 GetProbeCollisionAt(void *probeArg, Vec3 *pos) {
    Unk02058450E *probe = (Unk02058450E *) probeArg;
    if (probe->mUnk_44 != NULL) {
        Unk02058450D cell;
        Unk02058450D result;
        func_02057ffc(&result, probe->mUnk_44, pos);
        cell = result;
        return GetCellCollision(probe, &cell);
    }
    return GetMapCollisionAt(pos);
}

s32 func_02058540(void *a, Vec3 *b, u32 c) {
    return c & GetProbeCollisionAt(a, b);
}

s32 func_02058524(void *a, Vec3 *b) {
    s32 r = GetProbeCollisionAt(a, b);
    if ((r & 0x80000000) != 0) {
        r = 0;
    }
    return r;
}

s32 func_02058510(void *a, Vec3 *b, s32 c) {
    return c & func_02058524(a, b);
}
