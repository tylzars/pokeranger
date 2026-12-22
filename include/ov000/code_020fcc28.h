#pragma once

#include "types.h"
#include "main/code_02096248.h"

struct Unk02101820B {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u32 mUnk_10;
};

struct Unk020fcc28C {
    /* 00 */ void *mUnk_00;
    /* 04 */ Unk02101820B mUnk_04[21];
};

class UnkStruct_020fcc28D {
public:
    virtual ~UnkStruct_020fcc28D();
    virtual void func_v2(s32 a);
};

struct Unk020fdb7cB {
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ Unk02101820B mUnk_08;
    /* 1c */ Unk02101820B mUnk_1c;
};

struct Unk020fcc28 {
    /* 00 */ Unk020fdb7cB *mUnk_00;
    /* 04 */ Unk020fcc28C *mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mUnk_0f;
    /* 10 */ u8 mUnk_10[0x4];
    /* 14 */ u32 mUnk_14;
    /* 18 */ u32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d[0x3];
    /* 20 */ UnkStruct_020fcc28D mUnk_20;
};

void func_ov000_020fcc28(Unk020fcc28 *a);

extern u8 data_ov000_02101820[];
extern u8 data_ov000_021017fc[];
extern char data_ov000_02101e34[];
extern char data_ov000_02101e14[];
extern char data_ov000_02101df0[];
extern char data_ov000_02101dcc[];
extern char data_ov000_02101dac[];
extern char data_ov000_02101d8c[];
extern char data_ov000_02101d6c[];
extern char data_ov000_02101d4c[];
extern u8 data_ov000_02101008[];
extern u8 data_ov000_02100fc4[];
extern char data_ov000_02101d34[];
extern char data_ov000_02101d1c[];
extern char data_ov000_02101e94[];
extern char data_ov000_02101e7c[];
extern char data_ov000_02101e68[];
extern char data_ov000_02101e54[];
extern char data_ov000_02101d04[];
extern char data_ov000_02101cec[];
extern char data_ov000_02101cd8[];
extern char data_ov000_02101cc4[];
extern char data_ov000_02101cb0[];
extern char data_ov000_02101c9c[];
extern char data_ov000_02101c88[];
extern char data_ov000_02101c74[];
extern char data_ov000_02101c60[];
extern char data_ov000_02101c4c[];
extern char data_ov000_02101c38[];
extern char data_ov000_02101c24[];
extern char data_ov000_02101c0c[];
extern char data_ov000_02101bf4[];
extern Unk020fdb7cB *data_ov000_02101ec4;
