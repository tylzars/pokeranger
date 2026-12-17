#pragma once

#include "types.h"
#include "main/code_02053f40.h"
#include "main/code_02053f70.h"
#include "main/code_02007048.h"
#include "main/code_0205399c.h"
#include "main/code_02067a20.h"
#include "main/code_020b20e8.h"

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

struct Unk02048accB {
    Unk02048accB();
    ~Unk02048accB();

    /* 0x00 */ u8 pad_00[0xa4];
};

struct Unk02048accD {
    Unk02048accD();
    ~Unk02048accD();

    /* 0x00 */ u8 pad_00[0x14];
};

struct Unk02048accJ {
    Unk02048accJ();
    ~Unk02048accJ();

    /* 0x00 */ u8 pad_00[0x14];
};

struct Unk02048accE {
    Unk02048accE();
    ~Unk02048accE();

    /* 0x00 */ u8 pad_00[0xc];
};

struct Unk02048accF {
    Unk02048accF();
    ~Unk02048accF();

    /* 0x00 */ u8 pad_00[0xe8];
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
    /* 0x73bc */ u8 *mUnk_73bc;
    /* 0x73c0 */ s32 mUnk_73c0;
    /* 0x73c4 */ Unk02003260Q *mUnk_73c4;
    /* 0x73c8 */ s32 mUnk_73c8;
    /* 0x73cc */ Unk02003260R *mUnk_73cc;
};
