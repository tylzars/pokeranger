#pragma once

#include "types.h"
#include "main/code_0202c330.h"
#include "main/code_02089a2c.h"

class UnkStruct_02089174;

u8 func_02088990(UnkStruct_02089174 *a, s32 b, s32 c);
void func_02088a1c(UnkStruct_02089174 *a);

struct Unk020e95ac {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
};

extern Unk020e95ac data_020e95ac[];
extern u8 data_020e9074[];
extern u8 data_020eb578[];
extern u8 data_020eb594[];
extern u8 data_020eb5a8[];
extern u8 data_020eb5c4[];
extern u8 data_020eb5d8[];

class UnkStruct_0208880c : public UnkStruct_0208a0b4 {
public:
    UnkStruct_0208880c(s32 *a);
    virtual ~UnkStruct_0208880c();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9();
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();

    /* 4516 */ u8 pad_4516[0x802];
    /* 4d18 */ void *mUnk_4d18;
    /* 4d1c */ Unk0202c330 mUnk_4d1c;
    /* 4d44 */ u8 mUnk_4d44;
};
