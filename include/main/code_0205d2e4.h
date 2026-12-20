#pragma once

#include "types.h"
#include "main/code_020519cc.h"
#include "main/code_0201c184.h"

class Unk02040018E;
struct Unk0205d34cA;
class UnkStruct_02002970;
class UnkStruct_0205e2d0;

struct Unk0205e2d0A {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mUnk_14;
    /* 18 */ Unk0201c184 mUnk_18;
    /* 24 */ Unk0201c184 mUnk_24;
};

struct Unk0205dbd4E {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 mUnk_04[0x20];
};

Unk0205dbd4E *func_0205ded4(Unk0205dbd4E *a, s32 b);
Unk0205dbd4E *func_0205dc08(Unk0205dbd4E *a);

class UnkStruct_0205dbd4 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    UnkStruct_0205dbd4();
    UnkStruct_0205dbd4(Unk02040018E *a);
    virtual ~UnkStruct_0205dbd4();
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v6(s32 a);
    virtual void func_v7(s32 a);
    virtual void func_v8(s32 a);
    virtual s32 func_v9(UnkStruct_02053f40 *a, s32 b);
    virtual Vec3 func_v10(Vec3 *a);
    virtual void func_v11(Vec3 *a);
    virtual void func_v12(s32 a);
    virtual Vec3 *func_v13();
    virtual s32 func_v14();
    virtual s32 func_v15();
    virtual s32 func_v16(s32 a);
    virtual void func_v17(s32 a, s32 b);
    virtual void func_v18(s32 a);
    virtual s32 func_v19(s32 a);
    virtual s32 func_v20(s32 a);
    virtual s32 func_v21(s32 a);
    virtual Vec3 func_v22(Vec3 *a);
    virtual s32 func_v23();
    virtual s32 func_v24();
    virtual s32 func_v25();
    virtual Unk02003260A *func_v26();
    virtual void func_v27(s32 a);
    virtual void func_v28(s32 a);
    virtual void func_v29(s32 a);
    virtual void func_v30(s32 a);
    virtual void func_v31(s32 a);
    virtual void func_v32(s32 a);
    void func_0205d9e0();
    void func_0205da40(s32 a, s32 b);
    void func_0205da78(s32 a);

    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 mUnk_06;
    /* 07 */ u8 pad_07[0x1];
    /* 08 */ Unk02040018E *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ UnkStruct_0205e2d0 *mUnk_14;
    /* 18 */ Unk0205dbd4E mUnk_18[1];
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ Unk0205dbd4C mUnk_50[4];
};

UnkStruct_0205dbd4 *func_0205e488(Unk02040018E *a, Unk020519ccB *b);

class UnkStruct_0205bf34 {
public:
    UnkStruct_0205bf34(Unk02040018E *a, s32 b);
    virtual ~UnkStruct_0205bf34();
};

struct Unk0205e2d0B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ Unk02048accO mUnk_10;
};

class UnkStruct_0205e2d0 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    UnkStruct_0205e2d0(Unk02040018E *a, Unk0205e2d0B *b, s32 c);
    virtual ~UnkStruct_0205e2d0();
    void func_0205e140();
    void func_0205e2bc(s32 a);

    /* 04 */ Unk02040018E *mUnk_04;
    /* 08 */ UnkStruct_02002970 *mUnk_08;
    /* 0c */ Unk0205e2d0A *mUnk_0c;
    /* 10 */ s16 mUnk_10;
    /* 12 */ s16 mUnk_12;
};

class UnkStruct_0205b704 : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205b704(Unk02040018E *a);
    virtual ~UnkStruct_0205b704();
    virtual Unk02003260A *func_v26();

    /* 80 */ Unk02003260G mUnk_80;
};

class UnkStruct_0205d34c : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205d34c(Unk02040018E *a, Unk0205d34cA *b, s32 c);
    virtual ~UnkStruct_0205d34c();
    void func_0205d254(s32 a);
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();

    /* 80 */ s32 mUnk_80;
    /* 84 */ Unk0205d34cA *mUnk_84;
    /* 88 */ Unk02003260G *mUnk_88;
    /* 8c */ Unk0205dbd4B mUnk_8c[9];
};

class UnkStruct_0205d950 : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205d950(Unk02040018E *a);
    virtual ~UnkStruct_0205d950();
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();
    virtual Vec3 func_v10(Vec3 *a);
    void func_0205d9c4();

    /* 80 */ s32 mUnk_80;
    /* 84 */ u16 mUnk_84;
    /* 86 */ u16 mUnk_86;
    /* 88 */ s32 mUnk_88;
};

class UnkStruct_0205bd04 : public UnkStruct_0205b704, public UnkStruct_0205bf34 {
public:
    UnkStruct_0205bd04(Unk02040018E *a);
    virtual ~UnkStruct_0205bd04();
};
