#include "main/code_02057ffc.h"
#include "main/code_02047210.h"
#include "main/code_020b132c.h"

#pragma thumb off

void func_02057ffc(MapCellAttr *a, Map *b, Vec3 *c) {
    struct W {
        s32 g;
        s32 h;
        W() {}
        ~W() {}
    } w;
    Vec3 d;
    Vec3 f;

    d = *c;
    Vec3 e = b->mUnk_19ec;
    f = e;

    SubtractFromVec(&d, &f);
    s32 g = d.x >> 12;
    s32 h = d.z >> 12;
    w.g = g;
    w.h = h;
    a->mCollision = g;
    a->mTerrain = h;
}
