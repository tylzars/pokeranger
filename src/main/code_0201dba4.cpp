#include "main/code_0201dba4.h"
#include "main/code_020af688.h"
#include "main/code_020a8bb4.h"
#include "main/code_0202aab8.h"
#include "main/code_0201efe8.h"
#include "code_020cc1b8.h"
#include "code_020c1f28.h"
#include "code_020bc990.h"
#include "main/code_02003260.h"
#include "main/code_020147d4.h"
#include "main/code_0201a5c8.h"
#include "main/code_0201b174.h"
#include "main/code_0201b854.h"
#include "main/code_0201c9c4.h"
#include "main/code_0201cf54.h"
#include "main/code_0201d38c.h"
#include "main/code_0201f034.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02092d04.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_020a7828.h"
#include "main/code_0201a654.h"
#include "main/code_02016f20.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_020701e4.h"
#include "main/code_020a6d18.h"
#include "main/code_02019288.h"
#include "main/code_020b0820.h"
#include "main/code_02001184.h"
#include "main/code_02007bc4.h"
#include "main/code_0201f150.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001afc.h"
#include "main/code_02019218.h"
#include "main/code_02003e88.h"
#include "main/code_020184c8.h"
#include "main/code_02018864.h"
#include "main/code_0201950c.h"
#include "main/code_0201ce4c.h"
#include "main/code_0201cff4.h"
#include "main/code_0201d4e4.h"
#include "main/code_0201f8d4.h"
#include "main/code_020201a8.h"
#include "main/code_020201cc.h"
#include "main/code_02020470.h"
#include "main/code_02065d68.h"
#include "main/code_020a56a0.h"
#include "main/code_020a5df4.h"
#include "main/code_020b7ce0.h"

extern "C" void DC_FlushAll(void);
extern "C" void IC_InvalidateAll(void);

#pragma thumb on

inline UnkStruct_0201f518::~UnkStruct_0201f518() {}

// non-matching: size, frame: 0x400, 0xc0 and the pointers to func_0201f008 and func_0201efe8 are loaded again at each
// call instead of held in r5, r4, r6, r7; push {r4, r5, lr} where the push is {r4, r5, r6, r7, lr}; 8 bytes larger
void func_0201ef40(Unk0201f034 *a) {
    func_020b6714(data_020f5008, 13, 0x1ff);
    func_020b6674(data_020f5008, 149, (s32) func_0201f008, 0x6800000, 0xa4000);
    func_020b6750(data_020f5008, 38);
    func_020b6618(data_020f5008, 150, (s32) func_0201efe8, 0x7000000, 0xc0, 0x400);
    func_020b6674(data_020f5008, 149, (s32) func_0201f008, 0x5000000, 0x400);
    func_020b6618(data_020f5008, 150, (s32) func_0201efe8, 0x7000400, 0xc0, 0x400);
    func_020b6674(data_020f5008, 149, (s32) func_0201f008, 0x5000400, 0x400);
}

void func_0201eec4(Unk0201e8d0C *a) {
    func_020b6750(data_020f5008, 26);
    func_020b6750(data_020f5008, 27);
    func_020b6750(data_020f5008, 28);
    func_020b6750(data_020f5008, 29);
    func_020b6750(data_020f5008, 30);
    func_020b6750(data_020f5008, 31);
    func_020b6750(data_020f5008, 32);
    func_020b6750(data_020f5008, 33);
    func_020b6750(data_020f5008, 34);
    func_020b6750(data_020f5008, 35);
    func_020b6750(data_020f5008, 36);
}

UnkStruct_0201ee88::~UnkStruct_0201ee88() {
    data_020f197c = NULL;
    mUnk_3c3c = (s32) data_020e6164;
    data_020f473c = 0;
    mUnk_3c3c = (s32) data_020e6194;
}

UnkStruct_0201ee4c::~UnkStruct_0201ee4c() {
    data_020f1984 = NULL;
    mUnk_3c3c = (s32) data_020e6138;
    data_020f4740 = 0;
    mUnk_3c3c = (s32) data_020e6194;
}

inline UnkStruct_020e5454::UnkStruct_020e5454() {
    mUnk_04 = -0x10000;
    func_02020474(this);
    *(void **) ((u8 *) this + 8) = data_020e6094;
}

UnkStruct_0201ea2c::UnkStruct_0201ea2c() {
    u8 *q;
    *(void **) ((u8 *) this + 8) = data_020e59f4;
    mUnk_00064 = NULL;
    mUnk_00068 = 0;
    mUnk_0006c = 0;
    func_0201d4f8((Unk0201d38c *) ((u8 *) this + 0x70));
    func_0201ce8c((Unk0201c9c4 *) ((u8 *) this + 0x170));
    func_0201d054((Unk0201cf54 *) ((u8 *) this + 0x1030));
    q = (u8 *) this + 0x1360;
    func_0202ab60(q, 0x10000);
    func_0202aab8(q + 0x5a78, 0x4000);
    func_020a5ec8((Unk020a5c54 *) ((u8 *) this + 0xc850));
    data_020f18b0 = (Unk0201a5c8 *) ((u8 *) this + 0xc9a4);
    func_0202c47c((Unk020f398c *) ((u8 *) this + 0xce9c));
    func_02090c44(&mUnk_0ceac);
    func_020b0838((Unk020f4fc8 *) ((u8 *) this + 0xcec0));
    func_020a92d8((Unk020f4fbc *) ((u8 *) this + 0xced4));
    func_020662ec((Unk020f458c *) ((u8 *) this + 0xceec));
    func_020a5b44((Unk020f4fb0 *) ((u8 *) this + 0xcf14));
    func_02014974((Unk020f18ac *) ((u8 *) this + 0xcf64));
    func_0201b944((Unk0201b174 *) ((u8 *) this + 0x143e0));
    mUnk_14604 = 1;
    mUnk_14605 = 1;
    mUnk_14606 = 0;
    mUnk_14607 = 0;
    mUnk_14608 = 0;
    data_020f18c8 = (UnkStruct_020f18c8 *) this;
    func_020b6750(data_020f5008, 42);
    func_020b6750(data_020f5008, 46);
    GXx_SetMasterBrightness_(&reg_GX_MASTER_BRIGHT, 16);
    GXx_SetMasterBrightness_(&reg_GXS_DB_MASTER_BRIGHT, 16);
    func_020201cc(this, 0);
    func_020201a8(this, 0);
}

UnkStruct_0201ea2c::~UnkStruct_0201ea2c() {
    *(void **) ((u8 *) this + 8) = data_020e59f4;
    if (mUnk_00064 != NULL) {
        delete mUnk_00064;
    }
    data_020f18c8 = NULL;
    func_0201b900((Unk0201b174 *) ((u8 *) this + 0x143e0));
    func_0201493c((Unk020f18ac *) ((u8 *) this + 0xcf64));
    func_020a5b24((Unk020f4fb0 *) ((u8 *) this + 0xcf14));
    data_020f458c = NULL;
    func_020a92b4((Unk020f4fbc *) ((u8 *) this + 0xced4));
    func_020b0820((Unk020f4fc8 *) ((u8 *) this + 0xcec0));
    func_02090c28(&mUnk_0ceac);
    func_0202c454((Unk020f398c *) ((u8 *) this + 0xce9c));
    data_020f18b0 = NULL;
    func_020a5e8c((Unk020a5c54 *) ((u8 *) this + 0xc850));
    *(void **) ((u8 *) this + 0x6dd8) = data_020e60a4;
    data_020f1984 = NULL;
    *(s32 *) ((u8 *) this + 0xaa14) = (s32) data_020e6138;
    data_020f4740 = 0;
    *(s32 *) ((u8 *) this + 0xaa14) = (s32) data_020e6194;
    *(void **) ((u8 *) this + 0x6dd8) = data_020e6108;
    *(void **) ((u8 *) this + 0x1360) = data_020e60d4;
    data_020f197c = NULL;
    *(s32 *) ((u8 *) this + 0x4f9c) = (s32) data_020e6164;
    data_020f473c = 0;
    *(s32 *) ((u8 *) this + 0x4f9c) = (s32) data_020e6194;
    *(void **) ((u8 *) this + 0x1360) = data_020e6108;
    func_0201d02c((Unk0201cf54 *) ((u8 *) this + 0x1030));
    func_0201ce50((Unk0201c9c4 *) ((u8 *) this + 0x170));
    func_0201d4e4((Unk0201d38c *) ((u8 *) this + 0x70));
    *(void **) ((u8 *) this + 8) = data_020e6094;
}

// non-matching: size, frame: the six calls on this + 0x1360 and this + 0x6dd8 reuse the sums held in r4 and r6 (push
// {r4, r5, r6, lr}, sub sp, #48) where each call reloads its offset and adds it to r5 (push {r4, r5, lr}, sub sp, #44);
// 4 bytes smaller
void UnkStruct_0201ea2c::func_0201e8d0() {
    UnkStruct_0201e8d0B *r = mUnk_0006c;
    if (r != NULL) {
        mUnk_0006c = NULL;
        if (mUnk_00064 != NULL) {
            Unk0201e8d0C t;
            Unk0201e8d0C *q = (Unk0201e8d0C *) &mUnk_00064->mUnk_08;
            t.mUnk_00 = q->mUnk_00;
            t.mUnk_04 = q->mUnk_04;
            t.mUnk_08 = q->mUnk_08;
            t.mUnk_0c = q->mUnk_0c;
            t.mUnk_10 = q->mUnk_10;
            t.mUnk_14 = q->mUnk_14;
            t.mUnk_18 = q->mUnk_18;
            t.mUnk_1c = q->mUnk_1c;
            t.mUnk_20 = q->mUnk_20;
            t.mUnk_24 = q->mUnk_24;
            t.mUnk_28 = q->mUnk_28;
            delete mUnk_00064;
            func_0201eec4(&t);
            if (mUnk_0006c != NULL) {
                r = mUnk_0006c;
                mUnk_0006c = NULL;
            }
        }
        if (mUnk_00068 != NULL) {
            DC_FlushAll();
            IC_InvalidateAll();
            FS_UnloadOverlay(0, mUnk_00068->func_v1());
        }
        FS_LoadOverlay(0, r->func_v1());
        DC_FlushAll();
        IC_InvalidateAll();
        mUnk_00068 = r;
        mUnk_00064 = r->func_v0();
    }
    if (mUnk_00064 != NULL) {
        UnkStruct_0201e8d0B *t = mUnk_00064->func_v118();
        if (mUnk_0006c == NULL) {
            mUnk_0006c = t;
        }
    }
    if (mUnk_14606 != 0) {
        mUnk_14606--;
    }
    if (mUnk_14607 != 0) {
        mUnk_14607--;
        if (mUnk_14607 == 0) {
            mUnk_14606 = mUnk_14608;
            mUnk_14608 = 0;
        }
    }
    func_02029354((Unk020f1984 *) ((u8 *) this + 0x1360));
    func_02029354((Unk020f1984 *) ((u8 *) this + 0x6dd8));
    func_02029328((Unk020f1984 *) ((u8 *) this + 0x1360));
    func_02029328((Unk020f1984 *) ((u8 *) this + 0x6dd8));
    func_020292a0((Unk020f1984 *) ((u8 *) this + 0x1360));
    func_020292a0((Unk020f1984 *) ((u8 *) this + 0x6dd8));
    func_0201ffac(this);
    func_020a5a50((Unk020f4fb0 *) ((u8 *) this + 0xcf14));
    func_02065f9c((Unk020f458c *) ((u8 *) this + 0xceec));
}

s32 UnkStruct_0201ea2c::func_v0(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v0((&data_020f18ac->mUnk_56e8)[a], b);
        return b;
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_0201e868(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        s32 t = (&data_020f18ac->mUnk_56e8)[a];
        if (b != 0) {
            mUnk_00064->func_v1(t, 7);
        } else {
            mUnk_00064->func_v1(t, 3);
        }
        return b;
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_0201e834(s32 a) {
    s32 n = data_020f18ac->mUnk_56e2;
    s32 i = 0;
    for (; i < n; i++) {
        func_0201e868(i, a);
    }
    return a;
}

s32 UnkStruct_0201ea2c::func_0201e7f8(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        s32 t = (&data_020f18ac->mUnk_56e8)[a];
        if (b != 0) {
            mUnk_00064->func_v1(t, 7);
        } else {
            mUnk_00064->func_v1(t, 3);
        }
        return b;
    }
    return 0;
}

s32 func_0201e7cc(Unk0201e754 *a, s32 b) {
    s32 i = 0;
    s32 n = a->mUnk_08;
    for (; i < n; i++) {
        if (a->mUnk_1c[i].mUnk_00 != 3 && b == a->mUnk_1c[i].mUnk_04) {
            return 1;
        }
    }
    return 0;
}

s32 func_0201e7a4(Unk0201e754 *a, s32 b, s32 c) {
    s32 i = 0;
    s32 n = a->mUnk_08;
    for (; i < n; i++) {
        if (b == a->mUnk_1c[i].mUnk_00 && c == a->mUnk_1c[i].mUnk_04) {
            return 1;
        }
    }
    return 0;
}

s32 func_0201e784(Unk0201e754 *a, s32 b) {
    s32 i = 0;
    s32 n = a->mUnk_08;
    for (; i < n; i++) {
        if (b == a->mUnk_1c[i].mUnk_04) {
            return 1;
        }
    }
    return 0;
}

void func_0201e754(Unk0201e754 *a) {
    s32 i;
    func_020b7ce0(data_020f500c, 0);
    func_020b7e74(data_020f500c);
    a->mUnk_04 = -1;
    a->mUnk_08 = 0;
    for (i = 0; i < 4; i++) {
        a->mUnk_0c[i] = -1;
    }
}

// non-matching: order: the -1 store value is loaded inside the second loop (movs r0, #0; mvns r1, r0 after the entry
// branch at +0x3e) and the exit of the first loop branches to the loop test; same size
void func_0201e6fc(Unk0201e754 *a, s32 b) {
    s32 v = a->mUnk_0c[b];
    if (v != -1) {
        s32 i;
        s32 n;
        a->mUnk_04 = v;
        func_020b7dfc(data_020f500c, a->mUnk_04);
        for (i = 0, n = a->mUnk_08; i < n; i++) {
            if (b == a->mUnk_1c[i].mUnk_00) {
                a->mUnk_08 = i;
                break;
            }
        }
        for (; b < 4; b++) {
            a->mUnk_0c[b] = -1;
        }
    }
}

void func_0201e6f0(Unk0201e754 *a) {
    func_0201e6fc(a, 1);
}

void func_0201e6e4(Unk0201e754 *a) {
    func_0201e6fc(a, 2);
}

void func_0201e65c(Unk0201e754 *a, s32 b) {
    Unk0201e754B t[8];
    s32 i;
    s32 n = a->mUnk_08;
    for (i = 0; i < n; i++) {
        t[i] = a->mUnk_1c[i];
    }
    func_0201e754(a);
    for (i = 0; i < n; i++) {
        if (b == t[i].mUnk_00) {
            return;
        }
        switch (t[i].mUnk_00) {
            case 0:
                func_0201e590(a, t[i].mUnk_04);
                break;
            case 1:
                func_0201e584(a, t[i].mUnk_04);
                break;
            case 2:
                func_0201e578(a, t[i].mUnk_04);
                break;
            case 3:
                func_0201e54c(a, t[i].mUnk_04);
                break;
        }
    }
}

s32 func_0201e5d0(Unk0201e754 *a, s32 b, s32 c) {
    s32 v;
    s32 i;
    if (a->mUnk_08 < 8) {
        if (func_0201e784(a, c) != 0) {
            return 1;
        }
        if (a->mUnk_0c[b] == -1) {
            v = a->mUnk_04;
            if (v == -1) {
                v = func_020b7e20(data_020f500c);
            }
            for (i = 0; i <= b; i++) {
                if (a->mUnk_0c[i] == -1) {
                    a->mUnk_0c[i] = v;
                }
            }
        }
        func_020b7e40(data_020f500c, c);
        a->mUnk_1c[a->mUnk_08].mUnk_00 = b;
        a->mUnk_1c[a->mUnk_08].mUnk_04 = c;
        a->mUnk_08++;
        a->mUnk_04 = -1;
    } else {
        return 0;
    }
}

s32 func_0201e59c(Unk0201e754 *a, s32 b, s32 c) {
    if (func_0201e7a4(a, b, c) == 0 && a->mUnk_0c[b] != -1) {
        func_0201e6fc(a, b);
    }
    return func_0201e5d0(a, b, c);
}

void func_0201e590(Unk0201e754 *a, s32 b) {
    func_0201e5d0(a, 0, b);
}

void func_0201e584(Unk0201e754 *a, s32 b) {
    func_0201e5d0(a, 1, b);
}

void func_0201e578(Unk0201e754 *a, s32 b) {
    func_0201e59c(a, 2, b);
}

void func_0201e54c(Unk0201e754 *a, s32 b) {
    if (func_0201e59c(a, 3, b) == 0) {
        func_0201e65c(a, 3);
        func_0201e59c(a, 3, b);
    }
}

void func_0201e4d4(Unk0201e754 *a, s32 b, s32 c, s32 d) {
    func_0201e54c(a, b);
    c &= 0xffff0fff;
    if (func_020b7d44(data_020f500c, c, d) == 0) {
        func_0201e754(&data_020f18c8->mUnk_08);
        func_0201e590(&data_020f18c8->mUnk_08, 3);
        func_0201e590(&data_020f18c8->mUnk_08, 2);
        func_0201e584(&data_020f18c8->mUnk_08, 6);
        func_0201e54c(a, b);
        func_020b7d44(data_020f500c, c, d);
    }
}

s32 func_0201e4c4(Unk0201e754 *a, s32 b) {
    return func_020b7d1c(data_020f500c, b);
}

s32 func_0201e4b4(Unk0201e754 *a) {
    return func_020b7cfc(data_020f500c);
}

void UnkStruct_020e5454::func_v82(s32 a, s32 b) {
    mUnk_04 = a;
    func_0201e4d4(&data_020f18c8->mUnk_08, a, b, 0);
}

void UnkStruct_020e5454::func_v83(s32 a, s32 b) {
    mUnk_04 = a;
    func_0201e4d4(&data_020f18c8->mUnk_08, a, b, 0);
}

void UnkStruct_020e5454::func_v84(s32 a, s32 b) {
    mUnk_04 = a;
    func_0201e4d4(&data_020f18c8->mUnk_08, (u32) a >> 16, a & 0xffff, b);
}

void UnkStruct_020e5454::func_v85(s32 a) {
    mUnk_04 = -0x10000;
    func_0201e4c4(&data_020f18c8->mUnk_08, a);
}

// non-matching: order: in the loop the body reloads the data_020f18ac pointer (ldr r1, [r7, #0]) before the 0x60dc
// offset load and the loop test loads it again; here the body keeps the pointer loaded for the test (2 bytes smaller,
// the later words shift)
s32 UnkStruct_020e5454::func_v2(s32 a, s32 b) {
    volatile Unk0201e330 t;
    Unk020f18ac *q;
    Unk020194b0 *p;
    s32 i;
    func_02019de8(data_020f18ac);
    func_02018830(data_020f18ac->mUnk_60dc, 0);
    p = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0];
    if (a > 0x1000) {
        p->mUnk_7cc[a - 0x1000].mUnk_00 = 2;
        func_0201950c(p);
    }
    for (i = 0; i < data_020f18ac->mUnk_56e2; i++) {
        func_020186dc(data_020f18ac->mUnk_60dc + i, 1);
    }
    func_02018864(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], a);
    if (a >= 0x1039 && a <= 0x103f) {
        func_02014de0(data_020f18ac, a);
    }
    data_020f18b4->mUnk_002 = a;
    t.mUnk_08 = 0;
    t.mUnk_0d = 0;
    t.mUnk_0c = 0;
    q = data_020f18ac;
    q->mUnk_741c = a;
    q->mUnk_7420 = b;
    q->mUnk_7424 = t.mUnk_08;
    q->mUnk_7428 = t.mUnk_0c;
    q->mUnk_7429 = t.mUnk_0d;
}

void func_0201e320(void *a, s32 b) {
    func_02014de0(data_020f18ac, b);
}

s32 UnkStruct_020e5454::func_v1(s32 a, s32 b) {
    return 1;
}

s32 UnkStruct_0201ea2c::func_v114(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v114(a);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v113(s32 a, s32 b, s32 c, s32 d) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v113(a, b, c, d);
    }
    return 0;
}

void UnkStruct_0201ea2c::func_v110(s32 a) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v110(a);
    }
}

s32 UnkStruct_0201ea2c::func_v109(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v109(a);
    }
    return 0;
}

void UnkStruct_0201ea2c::func_v108(s32 a, s32 b, s32 c) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v108(a, b, c);
    }
}

s32 UnkStruct_0201ea2c::func_v107() {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v107();
    }
    return 1;
}

void UnkStruct_0201ea2c::func_v106(s32 a) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v106(a);
    }
}

void UnkStruct_0201ea2c::func_v105(s32 a) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v105(a);
    }
}

void UnkStruct_0201ea2c::func_v103(s32 a) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v103(a);
    }
}

void UnkStruct_0201ea2c::func_v102(s32 a) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v102(a);
    }
}

void UnkStruct_0201ea2c::func_v101(s32 a) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v101(a);
    }
}

void UnkStruct_0201ea2c::func_v100(s32 a) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v100(a);
    }
}

void UnkStruct_0201ea2c::func_v99(s32 a) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v99(a);
    }
}

s32 UnkStruct_0201ea2c::func_v97() {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v97();
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v96(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v96(a, b);
    }
    return 0;
}

void UnkStruct_0201ea2c::func_v95(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v95(a, b);
    }
}

s32 UnkStruct_0201ea2c::func_v91(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v91(a, b);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v93() {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v93();
    }
    return 0;
}

void UnkStruct_0201ea2c::func_v92(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v92(a, b);
    }
}

s32 UnkStruct_0201ea2c::func_v90(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v90(a);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v89(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v89(a);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v88(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v88(a, b);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v87() {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v87();
    }
    return -0x10000;
}

s32 UnkStruct_0201ea2c::func_v86() {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v86();
    }
    return -0x10000;
}

void UnkStruct_0201ea2c::func_v85(s32 a) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v85(a);
    }
}

void UnkStruct_0201ea2c::func_v84(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v84(a, b);
    }
}

void UnkStruct_0201ea2c::func_v83(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v83(a, b);
    }
}

void UnkStruct_0201ea2c::func_v82(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v82(a, b);
    }
}

void UnkStruct_0201ea2c::func_v81(s32 a) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v81(a);
    }
}

void UnkStruct_0201ea2c::func_v80(s32 a) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v80(a);
    }
}

s32 UnkStruct_0201ea2c::func_v79(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v79(a);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v78(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v78(a, b);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v77(s32 a, s32 b, s32 c) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v77(a, b, c);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v76(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v76(a, b);
    }
    return 0;
}

void UnkStruct_0201ea2c::func_v75(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v75(a, b);
    }
}

void UnkStruct_0201ea2c::func_v74(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v74(a, b);
    }
}

s32 UnkStruct_0201ea2c::func_v73(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v73(a);
    }
    return 0;
}

void UnkStruct_0201ea2c::func_v72(s32 a, s32 b, s32 c) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v72(a, b, c);
    }
}

s32 UnkStruct_0201ea2c::func_v71(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v71(a);
    }
    return 0;
}

void UnkStruct_0201ea2c::func_v70(s32 a, s32 b, s32 c, u8 d) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v70(a, b, c, d);
    }
}

s32 UnkStruct_0201ea2c::func_v69(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v69(a);
    }
    return 0;
}

void UnkStruct_0201ea2c::func_v68(s32 a, s32 b, s32 c) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v68(a, b, c);
    }
}

void UnkStruct_0201ea2c::func_v67(s32 a) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v67(a);
    }
}

s32 UnkStruct_0201ea2c::func_v65(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v65(a);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v64(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v64(a);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v63(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v63(a);
    }
    return 0;
}

void UnkStruct_0201ea2c::func_v62(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v62(a, b);
    }
}

void UnkStruct_0201ea2c::func_v61(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v61(a, b);
    }
}

void UnkStruct_0201ea2c::func_v60(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v60(a, b);
    }
}

s32 UnkStruct_0201ea2c::func_v59(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v59(a);
    }
    return 1;
}

void UnkStruct_0201ea2c::func_v58(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v58(a, b);
    }
}

s32 UnkStruct_0201ea2c::func_v57(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v57(a);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v56(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v56(a);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v55(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v55(a);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v54(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v54(a);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v53(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v53(a);
    }
    return 0;
}

UnkStruct_0201f3d0 UnkStruct_0201ea2c::func_v50(s32 a, s32 b) {
    return mUnk_00064 != NULL ? mUnk_00064->func_v50(a, b) : func_v50(a, b);
}

s32 UnkStruct_0201ea2c::func_v49(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v49(a);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v48(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v48(a);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v47(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v47(a);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v46(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v46(a);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v45(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v45(a, b);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v44(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v44(a, b);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v43(s32 a, s32 b) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v43(a, b);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v42(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v42(a);
    }
    return 0;
}

s32 UnkStruct_0201ea2c::func_v41(s32 a) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v41(a);
    }
    return 0;
}
