#pragma once

#include "types.h"
#include "main/code_0202b680.h"
#include "main/code_0202c330.h"
#include "main/code_02096248.h"
#include "main/code_02072d54.h"
#include "main/code_0208eebc.h"

struct Unk020295fc;
class Unk020f4724B;
class UnkStruct_0209a610;

extern void *data_020e9db4[];
extern void *data_020e98a8[];
extern u8 data_020eb6bc[];
extern u8 data_020eb6d8[];
extern u8 data_020eb6ec[];
extern u8 data_020eb704[];
extern u8 data_020eb714[];
extern u8 data_020eb730[];
extern u8 data_020eb74c[];

Unk020f4724B *func_0208c340(Unk020f4724B *a, s32 *b);

class UnkStruct_0208c8b4 : public UnkStruct_02071058 {
public:
    UnkStruct_0208c8b4();
    virtual ~UnkStruct_0208c8b4();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10(s32 a);
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual void func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();

    /* 0042 */ u8 pad_0042[0x802];
    /* 0844 */ void *mUnk_0844;
    /* 0848 */ Unk0202c330 mUnk_0848;
    /* 0870 */ UnkStruct_0208eebc mUnk_0870;
    /* 08e0 */ s32 mUnk_08e0;
    /* 08e4 */ u8 mUnk_08e4;
};

s32 func_0208c744(UnkStruct_0208c8b4 *a, s32 b, s32 c);

class UnkStruct_0208bf1c : public UnkStruct_02071058 {
public:
    UnkStruct_0208bf1c(s32 *a);
    virtual ~UnkStruct_0208bf1c();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10(s32 a);
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19(s32 a, s32 b, s32 c);
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();
    virtual void func_v26() = 0;
    virtual void func_v27() = 0;
    virtual void func_v28() = 0;
    virtual s32 func_v29(s32 a) = 0;

    /* 0042 */ u8 pad_0042[0x2f42];
    /* 2f84 */ Unk02096248 mUnk_2f84;
    /* 2fa8 */ u8 pad_2fa8[0x156e];
    /* 4516 */ u8 pad_4516[0x1292];
    /* 57a8 */ void *mUnk_57a8;
    /* 57ac */ void *mUnk_57ac;
    /* 57b0 */ void *mUnk_57b0;
    /* 57b4 */ void *mUnk_57b4;
    /* 57b8 */ u8 pad_57b8[0x28];
    /* 57e0 */ Unk0202b680 mUnk_57e0;
    /* 57ec */ u8 pad_57ec[0x6c];
    /* 5858 */ void *mUnk_5858;
    /* 585c */ void *mUnk_585c;
    /* 5860 */ Unk020295fc *mUnk_5860[0x15];
    /* 58b4 */ Unk020295fc *mUnk_58b4[0x1e];
    /* 592c */ u8 pad_592c[0x40];
    /* 596c */ void *mUnk_596c;
    /* 5970 */ u8 pad_5970[0x28];
    /* 5998 */ s32 mUnk_5998;
    /* 599c */ s32 mUnk_599c;
    /* 59a0 */ s32 mUnk_59a0;
    /* 59a4 */ UnkStruct_0209a610 *mUnk_59a4;
    /* 59a8 */ s32 mUnk_59a8;
    /* 59ac */ s32 mUnk_59ac;
    /* 59b0 */ u8 mUnk_59b0;
    /* 59b1 */ u8 mUnk_59b1;
};
