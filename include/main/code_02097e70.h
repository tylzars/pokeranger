#pragma once

#include "types.h"
#include "main/code_02006e80.h"
#include "main/code_02003260.h"

class MessageBitmap;

struct Unk02097e70 {
    static void *operator new[](unsigned long a) {
        return func_020b20e8(a);
    }
    /* 00 */ u8 mUnk_00;
};

void func_02097ea4(MessageBitmap *bitmap, s32 tileWidth, s32 tileHeight, u8 *pixels);
void func_02097ed8(MessageBitmap *bitmap, s32 proportional);

struct Unk02096248B;

#define MESSAGE_BITMAP_OWNS_PIXELS 1
class MessageBitmap {
public:
    MessageBitmap();
    virtual void func_v0();
    virtual s32 func_v1();
    ~MessageBitmap();

    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ u8 *mUnk_0c;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 mUnk_12;
    /* 13 */ u8 mUnk_13;
    /* 14 */ u8 mUnk_14;
    /* 15 */ u8 pad_15[0x3];
    /* 18 */ Unk02096248B *mUnk_18;
};

class MessageBitmap;

extern MessageBitmap *gMessageBitmap;
