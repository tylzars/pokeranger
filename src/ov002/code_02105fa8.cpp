#include "ov002/code_02105fa8.h"
#include "main/code_0201a5c8.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "main/code_0204fef8.h"
#include "main/code_02047210.h"
#include "main/code_02047be0.h"
#include "main/code_02047c6c.h"
#include "main/code_02045a9c.h"
#include "main/code_020621d8.h"
#include "main/code_0201950c.h"
#include "main/code_02070808.h"
#include "main/code_02015cb4.h"
#include "main/code_0201800c.h"
#include "main/code_0201a2f0.h"
#include "main/code_020b5504.h"
#include "main/code_0201dba4.h"
#include "main/code_0204f568.h"
#include "main/code_02048acc.h"
#include "main/code_0201c424.h"
#include "main/code_02053f40.h"
#include "ov002/code_020fb90c.h"
#include "ov002/code_020fa3a0_ov002.h"
#include "ov002/code_0210b2c0.h"
#include "main/code_0201b854.h"
#include "main/code_0205d2e4.h"
#include "main/code_0206450c.h"
#include "main/code_02092d04.h"
#include "main/code_020a9b4c.h"
#include "main/code_020aef18.h"
#include "main/code_020b567c.h"
#include "main/code_0201a654.h"
#include "main/code_0207018c.h"
#include "main/code_020a5df4.h"
#include "main/code_020a6d18.h"
#include "main/code_02002970.h"
#include "main/code_02007bc4.h"
#include "main/code_0209a708.h"
#include "main/code_020a2fb4.h"
#include "main/code_02019218.h"
#include "main/code_02003e88.h"
#include "main/code_0201f8d4.h"
#include "main/code_02085d20.h"
#include "main/code_02001184.h"

s32 func_ov002_02106d04(Unk020fb90c *a, s32 b) {
    if (a->mUnk_1cC != 0) {
        s32 r = a->mUnk_1cC->vfunc_12((void *) a->mUnk_20, b);
        if (r != 0) {
            return r;
        }
    }
    ((UnkStruct_02053f40 *) a->mUnk_20)->func_02053b28(b);
}

s32 func_ov002_02106cd8(UnkStruct_0210b9d8 *a, s32 b, s32 c) {
    Unk020fb90c *p = a->mUnk_bfa4[data_020f18ac->mUnk_56e4];
    if (p != 0) {
        return func_ov002_020fbbbc(p, b, c);
    }
    return 0;
}

s32 func_ov002_02106ca8(UnkStruct_0210b9d8 *a) {
    Unk020fb90c *p = a->mUnk_bfa4[data_020f18ac->mUnk_56e4];
    if (p != 0) {
        return func_ov002_020fbbac(p);
    }
    return 0;
}

Unk020fb90cG::Unk020fb90cG() : mUnk_00(0), mUnk_08(1) {}

Unk020fb90c::Unk020fb90c(s32 b, UnkStruct_0210b9d8 *c)
    : mUnk_00(c), mUnk_04(0), mUnk_08(0), mUnk_0c(b), mUnk_0d(0), mUnk_0e(0), mUnk_0f(0), mUnk_10(0), mUnk_11(0),
      mUnk_12(0), mUnk_13(0), mUnk_14(0), mUnk_15(0), mUnk_18(0), mUnk_20(0), mUnk_64(0), mUnk_68(0), mUnk_88(0),
      mUnk_9c(0), mUnk_aa(0), mUnk_ac(0), mUnk_b0(0), mUnk_b8(0), mUnk_c0(0), mUnk_184(0), mUnk_188(0), mUnk_18c(0),
      mUnk_190(0), mUnk_194(0), mUnk_198(0), mUnk_1cc(0), mUnk_1d0(0), mUnk_1d8(0), mUnk_1e8(0), mUnk_3f0(0),
      mUnk_428(0), mUnk_488(0), mUnk_48a(0), mUnk_4d4(0), mUnk_4f0(0), mUnk_580(0), mUnk_584(0), mUnk_588(-1),
      mUnk_5dc(0), mUnk_5e4(0), mUnk_5e8(0), mUnk_5ec(0), mUnk_5f0(0), mUnk_5f1(0), mUnk_5f2(0), mUnk_5f8(0),
      mUnk_600(0), mUnk_608(0), mUnk_618(0), mUnk_619(0), mUnk_61a(0), mUnk_61b(0), mUnk_620(0), mUnk_62a(0),
      mUnk_634(0), mUnk_638(0), mUnk_63c(0), mUnk_640(0) {
    mUnk_20B = data_020f44bc->func_02047ee4(b);
    if (b == data_020f18ac->mUnk_56e4) {
        data_020f44bc->mUnk_6f18 = mUnk_20B;
    }
    mUnk_414 = 0;
    mUnk_415 = 0;
    mUnk_416 = 0;
    mUnk_417 = 0;
    mUnk_418 = 0;
    mUnk_41c = 0;
    mUnk_420 = 0;
    mUnk_424 = 0;
}

Unk020fb90c::~Unk020fb90c() {
    if (mUnk_20B != 0) {
        data_020f44bc->func_02047e84(mUnk_20B);
    }
    if (mUnk_600 != 0) {
        delete mUnk_600;
    }
    if (mUnk_1cC != 0) {
        func_020476d4(data_020f44bc, mUnk_1c);
    }
    if (mUnk_1d8 != 0) {
        func_020476d4(data_020f44bc, mUnk_1d8);
    }
    if (mUnk_428 != 0) {
        delete mUnk_428;
    }
    if (mUnk_620 != 0) {
        delete mUnk_620;
    }
    if (mUnk_5e8 != 0) {
        func_020b20cc(mUnk_5e8);
    }
}

Unk020fb90cG::~Unk020fb90cG() {}

void func_ov002_021067f8(Unk020fb90c *a, Unk020519ccB *b) {
    if (a->mUnk_1cC != 0) {
        a->mUnk_1cC->func_02051260(b);
    }
    b->mUnk_14e0 = 1;
    b->mUnk_14e4 = a->mUnk_190;
    b->mUnk_14e8 = a->mUnk_18c;
    b->mUnk_14ec = a->mUnk_188;
    b->mUnk_14f0 = a->mUnk_184;
    b->mUnk_14f4 = a->mUnk_194;
    b->mUnk_14f8 = a->mUnk_198;
    b->mUnk_14fc = a->mUnk_1cc;
    b->mUnk_1500 = a->mUnk_1d0;
    b->mUnk_1504 = a->mUnk_638;
    b->mUnk_1508 = a->mUnk_4f0;
}

void func_ov002_02106748(Unk020fb90c *a, Unk020519ccB *b) {
    if (b->mUnk_14e0 != 0) {
        a->mUnk_190 = b->mUnk_14e4;
        a->mUnk_18c = b->mUnk_14e8;
        a->mUnk_188 = b->mUnk_14ec;
        a->mUnk_184 = b->mUnk_14f0;
        a->mUnk_194 = b->mUnk_14f4;
        a->mUnk_198 = b->mUnk_14f8;
        a->mUnk_1cc = b->mUnk_14fc;
        a->mUnk_1d0 = b->mUnk_1500;
        a->mUnk_638 = b->mUnk_1504;
        a->mUnk_4f0 = b->mUnk_1508;
    }
}

inline s32 func_ov002_02106068_inline(s32 b) {
    s32 k;
    if (b < 0x1000) {
        return b;
    }
    k = b - 0x1000;
    if (k < 0) {
        k = 0;
    }
    return ((Unk02105fa8D *) data_020f18b4->mUnk_144)[k].mUnk_2a;
}

// non-matching: regs, order: 23 words differ; ldr r2, [r0] and movs r1 at +0x4c vs ldr r1, [r0] and movs r2; movs r2 #1
// before ldr r1, [r5, #28] at +0xc8 vs ldr r2 before movs r1 #1; movs r2 #60 before ldr r1, [r5, #28] vs ldr r2 before
// movs r1 #60
void func_ov002_021065e0(Unk020fb90c *a, Unk020519ccB *b) {
    a->func_ov002_020fb854(0);
    func_0201665c(&data_020f18ac->mUnk_60dc[a->mUnk_0c]);
    func_020182c8(&data_020f18ac->mUnk_60dc[a->mUnk_0c], (Unk02014c24 *) b);
    if (b != 0 && b->mUnk_1e48 != 0) {
        Unk0201c46cA l;
        l.mUnk_00 = b->mUnk_1e4c;
        l.mUnk_04 = func_ov002_02106068_inline(data_020f18b4->mUnk_000);
        l.mUnk_08 = 2;
        l.mUnk_0c = 0;
        l.mUnk_0d = data_020f18b8->mUnk_0c[0];
        l.mUnk_0f = 0;
        l.mUnk_0e = 0;
        l.mUnk_10 = 0;
        a->mUnk_1cC = (UnkStruct_02049e1c *) func_02047814(data_020f44bc, (Unk0204efa8A *) &l, b);
    } else {
        a->mUnk_1cC = (UnkStruct_02049e1c *) func_0201c46c((Unk0201c46c *) data_020f18b8);
        func_0201a2f0(data_020f18b0, 0x41000000, a->mUnk_1cC->mUnk_1a68->mUnk_1c, 1);
    }
    if (*(s32 *) a->mUnk_00->mUnk_00d0 != 0x1012) {
        func_0204f5b4(a->mUnk_1cC);
    }
    a->mUnk_1cC->mUnk_1a1c = 1;
    a->mUnk_1cC->mUnk_1a20 = 60;
    func_ov002_02106d04(a, 0);
    func_02047c6c(data_020f44bc, a->mUnk_0c, (Unk02040018E *) a->mUnk_1cC, 0);
    func_ov002_0210727c(a->mUnk_00, a->mUnk_0c, a->mUnk_1c);
    func_02045b18(OFFSET_PTR(UnkStruct_02045bc0, a->mUnk_00, 0x34), (&data_020f18ac->mUnk_56e8)[a->mUnk_0c], 1);
    func_ov002_02106748(a, b);
    a->mUnk_04 = 1;
    a->mUnk_08 = 90;
}

void func_ov002_02106564(Unk020fb90c *a) {
    a->mUnk_a4 = 0;
    func_0201665c(&data_020f18ac->mUnk_60dc[a->mUnk_0c]);
    func_02047be0(data_020f44bc, a->mUnk_0c);
    func_020476d4(data_020f44bc, a->mUnk_1c);
    a->mUnk_1cC = 0;
    func_020644b8(func_02064494());
    func_020b55d0((Unk020b5504 *) data_020f5004);
    if (a->mUnk_1cc == 0) {
        a->mUnk_1d0 = 0;
        a->mUnk_1cc = 0;
    }
    a->mUnk_04 = 45;
}

void func_ov002_0210655c(Unk020fb90c *a) {
    a->mUnk_04 = 46;
}

s32 func_ov002_02106558(Unk020fb90c *a) {
    return 0;
}

void func_ov002_021063cc(Unk020fb90c *a) {
    u16 v = a->mUnk_62a;
    if (v == 0) {
        return;
    }
    if (v == 1) {
        UnkStruct_02049e1c *p;
        a->mUnk_62a = v + 1;
        data_020f18c8->vfunc_85(30);
        p = a->mUnk_1cC;
        p->mUnk_1a1c = 2;
        p->mUnk_1a20 = 30;
    } else if (v < 30) {
        a->mUnk_62a = v + 1;
    } else if (v == 30) {
        u32 t;
        a->mUnk_62a = 40;
        t = a->mUnk_628;
        if (t < 100) {
            t += 16;
        } else if (t < 200) {
            t -= 73;
        } else {
            t -= 170;
        }
        a->mUnk_00->func_v92(t, 0);
        data_020f18c8->vfunc_84(0x002f102f, 0);
    } else if (v < 70) {
        if (a->mUnk_00->func_v93() != 0) {
            return;
        }
        if (func_0201e4b4(OFFSET_PTR(Unk0201e754, data_020f18c8, 8)) != 0) {
            return;
        }
        a->mUnk_62a = a->mUnk_62a + 1;
    } else {
        UnkStruct_02049e1c *p;
        a->mUnk_00->func_v92(0, 0);
        func_0204ff28(a->mUnk_1cC, 0x7fff, 10);
        func_ov002_021080ac(a->mUnk_00, 0, 0);
        a->mUnk_00->func_v0((&data_020f18ac->mUnk_56e8)[a->mUnk_0c], 1);
        a->func_ov002_020fe4a4(1);
        func_0201e754(OFFSET_PTR(Unk0201e754, data_020f18c8, 8));
        func_0201e590(OFFSET_PTR(Unk0201e754, data_020f18c8, 8), 3);
        func_0201e590(OFFSET_PTR(Unk0201e754, data_020f18c8, 8), 2);
        func_0201e584(OFFSET_PTR(Unk0201e754, data_020f18c8, 8), 6);
        func_0204f5b4(a->mUnk_1cC);
        a->mUnk_00->func_v83(a->mUnk_00->func_v87(), 120);
        p = a->mUnk_1cC;
        p->mUnk_1a1c = 1;
        p->mUnk_1a20 = 120;
        a->mUnk_62a = 0;
    }
}

void func_ov002_02106240(Unk020fb90c *a) {
    if (a->mUnk_63c > 0) {
        if (a->mUnk_640 == 0) {
            if (data_020f4724->mUnk_204 >= data_020f4724->mUnk_0b4.mUnk_104) {
                a->mUnk_63c = 0;
                a->mUnk_640 = 0;
            } else {
                func_02070838(data_020f4724);
                a->mUnk_24[a->mUnk_63c % 4].func_v2(0x3a);
                a->mUnk_63c = a->mUnk_63c - 1;
                if (a->mUnk_63c == 0 || data_020f4724->mUnk_204 >= data_020f4724->mUnk_0b4.mUnk_104) {
                    if (a->mUnk_642 != 0) {
                        func_02062218(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4), 0);
                    }
                    a->mUnk_640 = 0;
                } else {
                    if (a->mUnk_642 != 0) {
                        func_02062218(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4), 1);
                    }
                    a->mUnk_640 = 10;
                }
            }
        } else {
            a->mUnk_640 = a->mUnk_640 - 1;
            if (a->mUnk_640 == 0) {
                if (data_020f4724->mUnk_204 >= data_020f4724->mUnk_0b4.mUnk_104) {
                    if (a->mUnk_642 != 0) {
                        func_02062218(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4), 0);
                    }
                    a->mUnk_63c = 0;
                    a->mUnk_640 = 0;
                } else {
                    func_02070838(data_020f4724);
                    a->mUnk_24[a->mUnk_63c % 4].func_v2(0x3a);
                    a->mUnk_63c = a->mUnk_63c - 1;
                    if (a->mUnk_63c == 0 || data_020f4724->mUnk_204 >= data_020f4724->mUnk_0b4.mUnk_104) {
                        if (a->mUnk_642 != 0) {
                            func_02062218(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4), 0);
                        }
                        a->mUnk_640 = 0;
                    } else {
                        a->mUnk_640 = 10;
                    }
                }
            }
        }
        func_02019920(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]], data_020f4724->mUnk_204);
    }
}

s32 func_ov002_0210623c(Unk020fb90c *a) {
    return 0;
}

Unk020f18ac *func_ov002_02106230() {
    return data_020f18ac;
}

Unk020194b0 *func_ov002_02106210(Unk020f18ac *a, s32 b) {
    return &a->mUnk_56ec[a->mUnk_56e6[b]];
}

UnkStruct_020f1878 *func_ov002_02106204() {
    return data_020f1878;
}

u16 func_ov002_021061f4(Unk020f18ac *a, s32 b) {
    return (&a->mUnk_56e8)[b];
}

Unk02017a30 *func_ov002_021061e8(Unk020f18ac *a) {
    return a->mUnk_60dc;
}

Unk02017a30 *func_ov002_021061dc(Unk02017a30 *a, s32 b) {
    return &a[b];
}

void func_ov002_021061d0(Unk02003260A *a, u8 b) {
    a->mUnk_617 = b;
}

Unk020519ccH *func_ov002_021061c4(UnkStruct_020519cc *a) {
    return &a->mUnk_19b0;
}

Unk020519ccF *func_ov002_021061b8(UnkStruct_020519cc *a) {
    return &a->mUnk_19a0;
}

UnkStruct_0210b9d8 *func_ov002_021061b4(Unk020fb90c *a) {
    return a->mUnk_00;
}

UnkStruct_020346f0 *func_ov002_021061a8(UnkStruct_020346f0 *a) {
    return a->mUnk_488;
}

u8 func_ov002_0210619c(UnkStruct_020346f0 *a) {
    return a->mUnk_65c;
}

void func_ov002_02106180(UnkStruct_020519cc *a, s32 b) {
    if (a->mUnk_1ae0 != 0) {
        a->mUnk_1ae0->func_v8(b);
    }
}

void func_ov002_02106164(UnkStruct_020519cc *a, s32 b) {
    if (a->mUnk_1ae0 != 0) {
        a->mUnk_1ae0->func_v7(b);
    }
}

Unk020f4fbc *func_ov002_02106158() {
    return data_020f4fbc;
}

Unk0201a5c8 *func_ov002_0210614c() {
    return data_020f18b0;
}

s8 func_ov002_02106140(Unk02063384 *a) {
    return a->mUnk_10a;
}

s16 func_ov002_02106134(Unk02063384 *a) {
    return a->mUnk_110;
}

s32 func_ov002_0210612c(Unk02105fa8B *a, s32 b) {
    return a->mUnk_00[b].mUnk_00;
}

Unk02003260A *func_ov002_02106120() {
    return data_020f18b8;
}

Unk020f18b4 *func_ov002_02106114() {
    return data_020f18b4;
}

s32 func_ov002_021060d0(Unk020f18b4 *a) {
    s32 r = 0;
    s32 v = a->mUnk_000;
    if (v != 0) {
        if (v <= 20) {
            r = 1;
        } else if (v >= 0x1000) {
            v -= 0x1000;
            if (v < 0) {
                v = 0;
            }
            if (((Unk02105fa8D *) a->mUnk_144)[v].mUnk_20 != 0) {
                r = 1;
            } else {
                r = 0;
            }
        }
    }
    return r;
}

s32 func_ov002_02106090(Unk020f18b4 *a) {
    s32 r = 0;
    s32 v = a->mUnk_000;
    if (v != 0 && v > 20 && v >= 0x1000) {
        v -= 0x1000;
        if (v < 0) {
            v = 0;
        }
        if (((Unk02105fa8D *) a->mUnk_144)[v].mUnk_21 != 0) {
            r = 1;
        } else {
            r = 0;
        }
    }
    return r;
}

s32 func_ov002_02106068(Unk020f18b4 *a, s32 b) {
    s32 k;
    if (b < 0x1000) {
        return b;
    }
    k = b - 0x1000;
    if (k < 0) {
        k = 0;
    }
    return ((Unk02105fa8D *) a->mUnk_144)[k].mUnk_2a;
}

u8 func_ov002_0210605c(UnkStruct_020519cc *a) {
    return a->mUnk_1a68->mUnk_1c;
}

Unk02003260F *func_ov002_02106050() {
    return data_020f44bc;
}

Unk020f4724 *func_ov002_02106044() {
    return data_020f4724;
}

void func_ov002_02106038(Unk02003260A *a, u8 b) {
    ((u8 *) &a->mUnk_3b4)[1] = b;
}

UnkStruct_0210b9d8 *func_ov002_02106034(Unk020fb90c *a) {
    return a->mUnk_00;
}

Unk020519ccK *func_ov002_02106028(UnkStruct_020519cc *a) {
    return &a->mUnk_1920;
}

UnkStruct_0210b9d8 *func_ov002_02106024(Unk020fb90c *a) {
    return a->mUnk_00;
}

void func_ov002_02105ff8(Unk02003260A *a, s32 b) {
    if (b != 0) {
        a->mUnk_418 |= 0x10000;
    } else {
        a->mUnk_418 &= ~0x10000;
    }
}

s32 func_ov002_02105fec(UnkStruct_020346f0 *a) {
    return a->mUnk_484;
}

UnkStruct_0210b9d8 *func_ov002_02105fe8(Unk020fb90c *a) {
    return a->mUnk_00;
}

UnkStruct_020346f0 *func_ov002_02105fdc(UnkStruct_020346f0 *a) {
    return a->mUnk_490;
}

Unk020519ccG *func_ov002_02105fd0(UnkStruct_020519cc *a) {
    return &a->mUnk_19a4;
}

UnkStruct_0210b9d8 *func_ov002_02105fcc(Unk020fb90c *a) {
    return a->mUnk_00;
}

s32 func_ov002_02105fc0(UnkStruct_020346f0 *a) {
    return a->mUnk_484;
}

UnkStruct_020f18c8 *func_ov002_02105fb4() {
    return data_020f18c8;
}

Unk020f4fb4 *func_ov002_02105fa8() {
    return data_020f4fb4;
}
