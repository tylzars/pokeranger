#include "main/code_0206e888.h"
#include "main/code_0206b158.h"
#include "main/code_0206b530.h"
#include "main/code_0206b59c.h"
#include "main/code_0206ed30.h"

#pragma thumb off

void func_0206ead0(Unk0206a318C *a, Vec3 *b) {
    func_0206eda0(a, b);
    if (a->mUnk_00 != 0) {
        SetEffectScaleBySerial(a->mUnk_00->mUnk_58_p, a, b);
    }
}

s32 func_0206ea58(Unk0206a318C *a) {
    int c;
    int d;
    Unk0206a318B *p;
    Unk0206a318B *q;
    c = 0;
    d = 0;
    p = a->mUnk_00;
    if (p && p->mUnk_00 != 0) {
        d = 1;
    }
    if (d) {
        if (p->mUnk_4c == a->mUnk_04) {
            c = 1;
        }
    }
    if (c) {
        q = p;
    } else {
        q = 0;
    }
    if (q) {
        return q->mUnk_34;
    }
    if (p == 0) {
        return 0x1000;
    }
    return GetEffectScaleXBySerial(p->mUnk_58_p, a);
}

s32 func_0206e9e0(Unk0206a318C *a) {
    int c;
    int d;
    Unk0206a318B *p;
    Unk0206a318B *q;
    c = 0;
    d = 0;
    p = a->mUnk_00;
    if (p && p->mUnk_00 != 0) {
        d = 1;
    }
    if (d) {
        if (p->mUnk_4c == a->mUnk_04) {
            c = 1;
        }
    }
    if (c) {
        q = p;
    } else {
        q = 0;
    }
    if (q) {
        return q->mUnk_36;
    }
    if (p == 0) {
        return 0x1000;
    }
    return GetEffectScaleYBySerial(p->mUnk_58_p, a);
}

s32 func_0206e968(Unk0206a318C *a) {
    int c;
    int d;
    Unk0206a318B *p;
    Unk0206a318B *q;
    c = 0;
    d = 0;
    p = a->mUnk_00;
    if (p && p->mUnk_00 != 0) {
        d = 1;
    }
    if (d) {
        if (p->mUnk_4c == a->mUnk_04) {
            c = 1;
        }
    }
    if (c) {
        q = p;
    } else {
        q = 0;
    }
    if (q) {
        return q->mUnk_38;
    }
    if (p == 0) {
        return 0x1000;
    }
    return GetEffectScaleZBySerial(p->mUnk_58_p, a);
}

void func_0206e928(Unk0206a318C *a, s32 b) {
    func_0206ed30(a, b);
    if (a->mUnk_00 != 0 && a->mUnk_00->mUnk_58_p != 0) {
        SetEffectAlphaMaxBySerial(a->mUnk_00->mUnk_58_p, a, b);
    }
}

void func_0206e8f0(void *a, s32 b) {
    Unk0206a318C *c = (Unk0206a318C *) a;
    if (c->mUnk_00 != 0 && c->mUnk_00->mUnk_58_p != 0) {
        SetEffectHiddenBySerial(c->mUnk_00->mUnk_58_p, c, b);
    }
}

void func_0206e8b8(void *a, s32 b) {
    Unk0206a318C *c = (Unk0206a318C *) a;
    if (c->mUnk_00 != 0 && c->mUnk_00->mUnk_58_p != 0) {
        SetEffectViewCullBySerial(c->mUnk_00->mUnk_58_p, c, b);
    }
}

void func_0206e888(Unk0206a318C *a) {
    if (a->mUnk_00 != 0 && a->mUnk_00->mUnk_58_p != 0) {
        RequestEffectFinishBySerial(a->mUnk_00->mUnk_58_p, a);
    }
}
