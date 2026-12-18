#pragma once

#include "types.h"
#include "main/code_02003260.h"
#include "main/code_020f4730.h"
#include "main/code_020b2bfc.h"
#include "main/code_02053f40.h"
#include "main/code_02053f70.h"
#include "main/code_02007048.h"
#include "main/code_0205399c.h"
#include "main/code_02067a20.h"
#include "main/code_020b20e8.h"
#include "main/code_0206f0a8.h"
#include "main/code_0206f4cc.h"
#include "main/code_0206fa4c.h"

struct Unk02048accH : public Unk020b2bfc {
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    Unk02048accH();
};

struct Unk02048accA {
    Unk02048accA();
    ~Unk02048accA();

    /* 0x00 */ u32 mUnk_00[2];
    /* 0x08 */ Unk02007048 mUnk_08[32];
};

struct Unk02048accB : public Unk020f4730 {
    Unk02048accB();
    ~Unk02048accB();
};

struct Unk02048accM {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u16 mUnk_02;
    /* 0x04 */ u8 pad_04[0x4];
};

struct Unk02048accK {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ Unk02048accM *mUnk_04;
    /* 0x08 */ u8 mUnk_08;
    /* 0x09 */ u8 pad_09[0x1];
    /* 0x0a */ u8 mUnk_0a;
    /* 0x0b */ u8 mUnk_0b;
    /* 0x0c */ u8 mUnk_0c;
    /* 0x0d */ u8 mUnk_0d;
    /* 0x0e */ u16 mUnk_0e;
    /* 0x10 */ u16 mUnk_10;
    /* 0x12 */ u16 mUnk_12;
    /* 0x14 */ u16 mUnk_14;
    /* 0x16 */ u16 mUnk_16;
    /* 0x18 */ u16 mUnk_18;
    /* 0x1a */ u16 mUnk_1a;
    /* 0x1c */ u16 mUnk_1c;
    /* 0x1e */ u8 mUnk_1e;
    /* 0x1f */ u8 pad_1f[0x3];
    /* 0x22 */ u16 mUnk_22;
    /* 0x24 */ u16 mUnk_24;
    /* 0x26 */ u16 mUnk_26;
    /* 0x28 */ u16 mUnk_28;
    /* 0x2a */ u8 mUnk_2a;
    /* 0x2b */ u8 mUnk_2b;
};

struct Unk02048accL {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u16 mUnk_02;
};

struct Unk02048accD {
    Unk02048accD();
    ~Unk02048accD();

    /* 0x00 */ Unk020b2bfc mUnk_00;
    /* 0x08 */ u8 *mUnk_08;
    /* 0x0c */ Unk02048accK *mUnk_0c;
    /* 0x10 */ Unk02048accL *mUnk_10;
};

struct Unk02048accJ : public Unk0206f0a8 {
    Unk02048accJ();
    ~Unk02048accJ();
};

struct Unk02048accE {
    Unk02048accE();
    ~Unk02048accE();

    /* 0x00 */ Unk0206fa4c mUnk_00[3];
};

struct Unk02048accF : public Unk0206f4cc {
    Unk02048accF();
    ~Unk02048accF();
};

struct Unk02048accO {
    /* 00 */ Vec3 mUnk_00;
    /* 0c */ Vec3 mUnk_0c;
};

struct Unk02048accN {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ Unk02048accO mUnk_14;
};

class Unk02003260F : public UnkStruct_0205399c {
public:
    Unk02003260F();
    virtual ~Unk02003260F();
    Vec3 func_02047d24(Vec3 *a);
    void func_02047e84(u8 *a);
    u8 *func_02047ee4(s32 a);
    void func_02047f58();
    void func_020480bc();
    void func_020480cc();
    void func_020480dc();
    void func_020480ec(s32 a);
    void func_020486f4();

    /* 0x0004 */ Unk02048accH mUnk_04;
    /* 0x000c */ Unk02048accA mUnk_0c;
    /* 0x5614 */ Unk02048accB mUnk_5614;
    /* 0x56b8 */ UnkStruct_02003b30 mUnk_56b8;
    /* 0x5a08 */ Unk020f44cc mUnk_5a08;
    /* 0x5ac8 */ Unk02048accD mUnk_5ac8;
    /* 0x5adc */ Unk02048accJ mUnk_5adc;
    /* 0x5af0 */ Unk02048accE mUnk_5af0;
    /* 0x5afc */ Unk02048accF mUnk_5afc;
    /* 0x5be4 */ Unk020f46b0 mUnk_5be4;
    /* 0x6b6c */ UnkStruct_02053f40 mUnk_6b6c[5];
    /* 0x6f18 */ u8 *mUnk_6f18;
    /* 0x6f1c */ Unk02003260C *mUnk_6f1c[4];
    /* 0x6f2c */ UnkStruct_020f44bc_2 *mUnk_6f2c;
    /* 0x6f30 */ Unk02003260C *mUnk_6f30;
    /* 0x6f34 */ void *mUnk_6f34;
    /* 0x6f38 */ Unk02003260P *mUnk_6f38;
    /* 0x6f3c */ Unk02003260X mUnk_6f3c[32];
    /* 0x73bc */ Unk02048accN *mUnk_73bc;
    /* 0x73c0 */ s32 mUnk_73c0;
    /* 0x73c4 */ Unk02003260Q *mUnk_73c4;
    /* 0x73c8 */ s32 mUnk_73c8;
    /* 0x73cc */ Unk02003260R *mUnk_73cc;
};
