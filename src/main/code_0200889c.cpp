#include "main/code_02058918.h"
#include "main/code_0200889c.h"
#include "main/code_0200f410.h"
#include "main/code_020201f0.h"
#include "main/code_0200db4c.h"
#include "main/code_0204efa8.h"
#include "main/code_02059db8.h"
#include "main/code_020651f8.h"
#include "main/code_0200568c.h"
#include "itcm/code_01ffe930.h"

#pragma thumb off

s32 UnkStruct_02007bc4::func_0200889c() {
    return mUnk_703 == 0 ? 1 : 0;
}

s32 UnkStruct_02007bc4::func_020088b0() {
    mUnk_703 = 0;
    return 1;
}

s32 UnkStruct_02007bc4::func_020088c0(Unk02003260A *a) {
    func_02010114(this);
    a->mUnk_418 |= 4;
    mUnk_703 = 0;
    return 1;
}

s32 UnkStruct_02007bc4::func_020088f4() {
    mUnk_65c = 0;
    func_0200dc84(this);
    func_0200ecf4(this);
    return 1;
}

s32 UnkStruct_02007bc4::func_02008918() {
    mUnk_65c = 0;
    func_0200dc84(this);
    func_0200ed4c(this);
    mUnk_703 = 1;
    return 1;
}

s32 UnkStruct_02007bc4::func_02008940() {
    mUnk_65c = 0;
    func_0200dc84(this);
    func_0200eda4(this);
    mUnk_703 = 1;
    return 1;
}

s32 UnkStruct_02007bc4::func_02008968(s32 a) {
    Unk02040018E *q = mUnk_2f8;
    s32 r = 0;
    if (a != -1) {
        Unk0200889cA *x = (Unk0200889cA *) func_02058e9c(q->mUnk_19e4, a);
        if (x != 0) {
            Unk0200889cB *y = x->mUnk_10;
            if (y != 0 && y->mUnk_0a != 0 && y->mUnk_0c != 0) {
                r = data_020f18c8->vfunc_17(mUnk_558, y->mUnk_0a, y->mUnk_0c, 1);
            }
        }
    }
    if (r == 0) {
        r = data_020f18c8->vfunc_16(mUnk_558, q->mUnk_08, 1, 0);
    }
    if (r != 0) {
        func_02020214(data_020f18c8, 10);
    }
    return r;
}

s32 UnkStruct_02007bc4::func_02008a48(s32 a, s32 b, s32 c, u8 d) {
    if (mUnk_64 == 0) {
        return 0;
    }
    return mUnk_64->vfunc_16(a, b, c, d);
}

s32 UnkStruct_02007bc4::func_02008a7c() {
    return 0;
}

s32 UnkStruct_02007bc4::func_02008a84(s32 a, s32 b, s32 c, s32 d) {
    if (mUnk_64 == 0) {
        return 0;
    }
    return mUnk_64->vfunc_17(a, b, c, d);
}

s32 UnkStruct_02007bc4::func_02008ab8() {
    return 0;
}

s32 UnkStruct_02007bc4::func_02008ac0() {
    mUnk_65c = 0;
    func_0200dc84(this);
    func_0200edec(this);
    return 1;
}

void UnkStruct_02007bc4::func_02008ae4() {
    if (mUnk_601 == 0) {
        return;
    }
    if (mUnk_615 != 0) {
        return;
    }
    if (mUnk_617 != 0) {
        return;
    }
    if (mUnk_61a != 0) {
        return;
    }
    Unk0206549cB *l = &data_020f44bc->mUnk_6f2c->mUnk_798;
    if (l == 0) {
        return;
    }
    if (mUnk_48c == 1) {
        Unk0206549c *e;
        for (e = l->mUnk_00; e != 0; e = func_020655d8(e)) {
            if ((e->mUnk_44 & 1) != 0) {
                Unk02003260A *o = func_02007818(&e->mUnk_2c) ? e->mUnk_2c.mUnk_00 : 0;
                if (o != this) {
                    if ((e->mUnk_45 & 0x10) != 0) {
                        func_02064e58((UnkStruct_02064f60 *) &mUnk_2b8);
                        if (func_01ffea60(e, mUnk_2c0) != 0) {
                            func_02065610(e, this);
                            vfunc_14c(e);
                        }
                    }
                }
            }
        }
    } else if (mUnk_48c == 2) {
        Unk0206549c *e;
        for (e = l->mUnk_00; e != 0; e = func_020655d8(e)) {
            if ((e->mUnk_44 & 1) != 0) {
                Unk02003260A *o = func_02007818(&e->mUnk_2c) ? e->mUnk_2c.mUnk_00 : 0;
                if (o != this) {
                    if ((e->mUnk_45 & 0x20) != 0) {
                        func_02064e58((UnkStruct_02064f60 *) &mUnk_2b8);
                        if (func_01ffea60(e, mUnk_2c0) != 0) {
                            func_02065610(e, this);
                            vfunc_14c(e);
                        }
                    }
                }
            }
        }
    }
}
