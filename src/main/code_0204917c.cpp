#include "main/code_0204917c.h"
#include "main/code_0204a378.h"
#include "main/code_02007818.h"
#include "main/code_02002e00.h"
#include "main/code_02002e6c.h"
#include "main/code_02003260.h"
#include "main/code_0201a3d8.h"
#include "main/code_02019218.h"
#include "main/code_0202d20c.h"
#include "main/code_0204307c.h"
#include "main/code_020b132c.h"
#include "main/code_0204e000.h"
#include "main/code_0204e0a4.h"
#include "main/code_0204f000.h"
#include "main/code_02070000.h"
#include "main/code_0201950c.h"
#include "main/code_0204e954.h"
#include "main/code_02074ad4.h"
#include "main/code_02022808.h"
#include "main/code_02040018.h"
#include "main/code_0204efa8.h"
#include "main/code_0206facc.h"
#include "main/code_020147d4.h"
#include "main/code_0207018c.h"
#include "main/code_02047c6c.h"
#include "main/code_02001afc.h"

#pragma thumb off

void Unk020f4724B::vfunc_17(s32 a, s32 b) {}

void UnkStruct_02049e1c::vfunc_33() {
    mUnk_1a31 = 0;
    vfunc_34(1);
    if (mUnk_1aec != 0) {
        return;
    }
    mUnk_1b11 = 0;
    mUnk_1b12 = 0;
    mUnk_1b13 = 1;
    if (vfunc_39() > 0 && mUnk_1b08 == 0) {
        vfunc_52(0);
    }
    if (mUnk_1b08 != 0 && data_020f4724->mUnk_09c != 0) {
        data_020f4724->mUnk_09c->vfunc_17(19, 1);
    }
    if (mUnk_1b07 == 0) {
        vfunc_54(0);
    }
    vfunc_38();
    mUnk_1aec = 2;
}

void UnkStruct_02049e1c::vfunc_35() {
    mUnk_1afe = 1;
    vfunc_79();
    data_020f1878->mUnk_54.mUnk_01 = 1;
    if (data_020f18c8->vfunc_65(mUnk_1af0) == 0) {
        func_0204a894(this, 1);
    }
}

s32 UnkStruct_02049e1c::vfunc_36() {
    return mUnk_1aec == 29;
}

void UnkStruct_02049e1c::vfunc_52(s32 a) {
    mUnk_1b0d = a == 0;
}

void UnkStruct_02049e1c::vfunc_54(s32 a) {
    if (a == 0 && mUnk_1b07 != 0) {
        return;
    }
    mUnk_1b0e = a == 0;
}

void UnkStruct_02049e1c::vfunc_56(s32 a) {
    mUnk_1b0f = a == 0;
}

void func_02049bf4(UnkStruct_02049e1c *a) {
    data_020f18c8->vfunc_45(a->mUnk_1af0, 1);
    a->mUnk_1b13 = 0;
}

void func_02049ba0(UnkStruct_02049e1c *a) {
    data_020f18c8->vfunc_45(a->mUnk_1af0, 0);
    a->mUnk_1b12 = 0;
    a->mUnk_1b13 = 1;
    a->vfunc_56(1);
}

void UnkStruct_02049e1c::vfunc_43(Unk0204efa8A *a) {
    s32 e;
    s32 j;
    s32 n;
    s32 k;
    if (a->mUnk_2e != 0) {
        Vec3 v = *(Vec3 *) &mUnk_1b88;
        for (e = 0; e < a->mUnk_2e; e++) {
            Unk02040018S s;
            Unk02003260A *p;
            s.mUnk_00 = a->mUnk_34[e].mUnk_00;
            s.mUnk_04 = 2;
            s.mUnk_08 = a->mUnk_34[e].mUnk_04;
            s.mUnk_0c.x = v.x + a->mUnk_34[e].mUnk_08;
            s.mUnk_0c.y = 0x19000;
            s.mUnk_0c.z = v.z + a->mUnk_34[e].mUnk_10;
            s.mUnk_18 = 0x3244;
            s.mUnk_24 = 0;
            s.mUnk_26 = -1;
            s.mUnk_28 = mUnk_1af0;
            s.mUnk_2c = 0;
            s.mUnk_2a = 0;
            p = func_020038b0(data_020f1884);
            if (p != 0) {
                p = func_0202d20c(p, &s, (Unk02040018E *) this);
            }
            func_02043708((UnkStruct_020346f0 *) p);
            for (j = 0; j < 8; j++) {
                if (func_02007818(&mUnk_1bc8[j]) == 0) {
                    func_02007830(&mUnk_1bc8[j].mUnk_00, p);
                    mUnk_1bc8[j].mUnk_08 = a->mUnk_34[e].mUnk_18;
                    mUnk_1bc8[j].mUnk_0a = a->mUnk_34[e].mUnk_1a;
                    mUnk_1bc8[j].mUnk_0c = a->mUnk_34[e].mUnk_1c;
                    mUnk_1bc8[j].mUnk_0d = 0;
                    break;
                }
            }
        }
    }
    if (a->mUnk_30 != 0) {
        n = mUnk_1cb8;
        for (k = 0; k < a->mUnk_30; k++) {
            if (n < 32) {
                Vec3 w;
                func_020b1468(&w, 0, 0, 0);
                mUnk_1cbc[n].mUnk_00 =
                    (UnkStruct_020346f0 *) func_0204e954(this, a->mUnk_134[k].mUnk_00, &w, (Unk02003260A *) 0);
                mUnk_1cbc[n].mUnk_14 = a->mUnk_134[k].mUnk_00;
                mUnk_1cbc[n].mUnk_10 = -1;
                mUnk_1cbc[n].mUnk_12 = 0;
                n++;
            }
        }
        mUnk_1cb8 = n;
        func_0204e0a4(this);
    }
}

void UnkStruct_02049e1c::vfunc_44() {
    data_020f18c8->vfunc_85(0);
    mUnk_1a1c = 2;
    mUnk_1a20 = 0;
    mUnk_1afc = 1;
    mUnk_1ba0 = 0;
}

void UnkStruct_02049e1c::vfunc_18(u8 a) {
    func_0204fef8(this, a);
}

void UnkStruct_02049e1c::vfunc_19(s32 a) {
    s32 i;
    UnkStruct_020346f0 *p;
    for (i = 0; i < 8; i++) {
        if (func_02007818(&mUnk_1bc8[i])) {
            p = func_02007818(&mUnk_1bc8[i]) ? (UnkStruct_020346f0 *) mUnk_1bc8[i].mUnk_00.mUnk_00 : 0;
            if (a == p->vfunc_5()) {
                if ((p->mUnk_418 & 0x10) != 0) {
                    if (p->vfunc_36() == 0) {
                        if (p != 0) {
                            p->vfunc_1();
                        }
                        func_02007830(&mUnk_1bc8[i].mUnk_00, 0);
                    }
                }
            }
        }
    }
}

void UnkStruct_02049e1c::vfunc_20() {
    s32 i;
    UnkStruct_020346f0 *p;
    for (i = 0; i < 8; i++) {
        if (func_02007818(&mUnk_1bc8[i])) {
            p = func_02007818(&mUnk_1bc8[i]) ? (UnkStruct_020346f0 *) mUnk_1bc8[i].mUnk_00.mUnk_00 : 0;
            if (p != 0) {
                p->vfunc_1();
            }
            func_02007830(&mUnk_1bc8[i].mUnk_00, 0);
        }
    }
}

void UnkStruct_02049e1c::vfunc_46(s32 a) {
    mUnk_19e8->mUnk_1010 = a;
}

void UnkStruct_02049e1c::vfunc_60() {
    if (mUnk_1b02 != 0) {
        if (mUnk_1b18 > 600) {
            mUnk_1b18 -= 600;
        } else {
            mUnk_1b18 = 0;
        }
    }
}

void UnkStruct_02049e1c::vfunc_61() {
    if (mUnk_1b02 != 0) {
        if (mUnk_1b18 > 600) {
            mUnk_1b18 -= 600;
        } else {
            mUnk_1b18 = 0;
        }
    } else if (data_020f4724->mUnk_204 > 0) {
        func_0207085c(data_020f4724);
        func_0201a3d8(data_020f18b0, 0x11000009, 1);
    }
}

s32 UnkStruct_02049e1c::vfunc_58() {
    return mUnk_19e8->mUnk_4dac;
}

void UnkStruct_02049e1c::vfunc_49(u8 a) {
    mUnk_19e8->mUnk_4da8 = a;
}

void UnkStruct_02049e1c::vfunc_50(Unk02003260A *a) {
    s16 x;
    s16 y;
    s32 k;
    s32 i;
    s32 j;
    k = -1;
    for (i = 0; i < 8; i++) {
        if ((func_02007818(&mUnk_1bc8[i]) ? mUnk_1bc8[i].mUnk_00.mUnk_00 : 0) == a) {
            k = i;
            break;
        }
    }
    mUnk_1b34++;
    if (mUnk_1b03 != 0 && mUnk_1afe == 0) {
        if (k != -1) {
            x = mUnk_1bc8[k].mUnk_08;
            y = mUnk_1bc8[k].mUnk_0a;
        } else {
            x = 0;
            y = 0;
        }
        for (j = 0; j < 8; j++) {
            if (func_02007818(&mUnk_1c48[j]) == 0) {
                func_02007830(&mUnk_1c48[j].mUnk_00, a);
                mUnk_1c48[j].mUnk_08 = x;
                mUnk_1c48[j].mUnk_0a = y;
                break;
            }
        }
    }
}

void UnkStruct_02049e1c::vfunc_62(UnkStruct_020346f0 *a) {
    UnkStruct_020346f0 *p;
    func_0204ff28(this, 0x294a, 40);
    for (p = (UnkStruct_020346f0 *) mUnk_1924.mUnk_00; p != 0; p = p->mUnk_490) {
        if (p != a) {
            func_02002e00(data_020f1884, (Unk02003260A *) p);
        }
    }
}

void UnkStruct_02049e1c::vfunc_63() {
    UnkStruct_020346f0 *p;
    func_0204ff28(this, 0x5294, 40);
    for (p = (UnkStruct_020346f0 *) mUnk_1924.mUnk_00; p != 0; p = p->mUnk_490) {
        func_02002e6c(data_020f1884, (Unk02003260A *) p);
    }
}

void func_020494e8(UnkStruct_02049e1c *a, s32 b) {
    UnkStruct_020346f0 *p;
    func_0204ff28(a, 0x5294, 20);
    for (p = (UnkStruct_020346f0 *) a->mUnk_1924.mUnk_00; p != 0; p = p->mUnk_490) {
        if (b == 0 || p == (UnkStruct_020346f0 *) a->mUnk_1b70) {
            p->mUnk_418 |= 0x20000;
        } else {
            p->mUnk_418 &= ~0x20000;
        }
    }
}

void func_020494d0(UnkStruct_02049e1c *a) {
    func_0204ff28(a, 0x7fff, 20);
}

void UnkStruct_02049e1c::vfunc_64() {
    mUnk_1b30 = 1;
}

void UnkStruct_02049e1c::vfunc_65() {
    mUnk_1b78 = 1;
}

s32 UnkStruct_02049e1c::vfunc_66() {
    if (mUnk_1b78 != 0) {
        return 1;
    }
    return mUnk_1aec == 21;
}

void UnkStruct_02049e1c::vfunc_67(s16 a) {
    mUnk_1b79 = 1;
    mUnk_1b80 = a;
}

s32 UnkStruct_02049e1c::vfunc_68() {
    if (mUnk_1b79 != 0) {
        return 1;
    }
    return mUnk_1aec == 22;
}

void UnkStruct_02049e1c::vfunc_51() {
    mUnk_1b06 = 1;
}

s32 UnkStruct_02049e1c::vfunc_80(void **a) {
    *a = mUnk_1fc0;
    return mUnk_1fbc;
}

s32 UnkStruct_02049e1c::vfunc_81(UnkStruct_020346f0 *a) {
    s32 r;
    s32 j;
    s32 i;
    r = 0;
    j = -1;
    for (i = 0; i < 8; i++) {
        if (func_02007818(&mUnk_1bc8[i])) {
            if ((func_02007818(&mUnk_1bc8[i]) ? (UnkStruct_020346f0 *) mUnk_1bc8[i].mUnk_00.mUnk_00 : 0) == a) {
                j = i;
                break;
            }
        }
    }
    if (j != -1) {
        if (mUnk_1bc8[j].mUnk_0d != 0) {
            return 0;
        }
    }
    if (j != -1) {
        mUnk_1bc8[j].mUnk_0d = 1;
        if (mUnk_1fbc < 8) {
            mUnk_1fc0[mUnk_1fbc].mUnk_00 = a;
            mUnk_1fc0[mUnk_1fbc].mUnk_04 = j;
            mUnk_1fc0[mUnk_1fbc].mUnk_08 = a->vfunc_4();
            mUnk_1fbc++;
        }
    } else {
        a->mUnk_418 |= 4;
        if (mUnk_1fbc < 8) {
            mUnk_1fc0[mUnk_1fbc].mUnk_00 = 0;
            mUnk_1fc0[mUnk_1fbc].mUnk_04 = -1;
            mUnk_1fc0[mUnk_1fbc].mUnk_08 = a->vfunc_4();
            mUnk_1fbc++;
        }
    }
    if (mUnk_1b09 == 0) {
        s32 t = func_02043c60(a);
        Unk020194b0 *q;
        u32 c;
        func_020196dc(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mUnk_1af0]], t);
        mUnk_1b98 += t;
        q = &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mUnk_1af0]];
        {
            u16 h = q->mUnk_9da;
            if (h == func_020197e8(q)) {
                return 0;
            }
        }
        c = func_0201979c(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mUnk_1af0]]);
        if (c == 0) {
            return 0;
        }
        if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mUnk_1af0]].mUnk_9d4 >= c) {
            r = 1;
        }
    }
    return r;
}
