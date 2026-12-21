#include "main/code_020058f0.h"
#include "main/code_02006e80.h"
#include "main/code_020b6494.h"
#include "main/code_02007574.h"
#include "main/code_02002274.h"
#include "main/code_02006f38.h"
#include "main/code_02065064.h"
#include "main/code_020585a8.h"
#include "main/code_02046e8c.h"
#include "main/code_02006d48.h"
#include "main/code_020651f8.h"
#include "main/code_0200568c.h"
#include "main/code_02002398.h"
#include "main/code_02003260.h"
#include "main/code_020075cc.h"

extern u8 data_020e48ec[];
extern u32 data_020e4210;
extern u8 data_020e48fc[];
extern u8 data_020e434c[];
extern u8 data_020e44f0[];
extern u8 data_020e4508[];
extern u8 data_020e4530[];

#pragma thumb on

inline Unk02007048::Unk02007048() {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

inline UnkStruct_02005d5c::UnkStruct_02005d5c() {
    mUnk_04 = data_020e4210;
    data_020e4210++;
    if (data_020e4210 == 0) {
        data_020e4210++;
    }
}

inline UnkStruct_02005c68::UnkStruct_02005c68() {
    mUnk_28 = 0;
}

UnkStruct_0200568c::UnkStruct_0200568c(Unk02040018E *b) : UnkStruct_02064f60(0, (s32) this), UnkStruct_020e421c(b) {
    mUnk_37c = 0;
    mUnk_380 = 0;
    mUnk_3cc = 0;
    mUnk_3d0 = 0;
    mUnk_3d4 = 0x7fffffff;
    mUnk_3d8 = 0;
    mUnk_3dc = 0;
    mUnk_3e0 = 0x1000;
    mUnk_3e4 = 0x1000;
    mUnk_3e8 = 0x1000;
    mUnk_3ec = 0;
    mUnk_3f0 = 0;
    mUnk_3f4 = 0;
    mUnk_3f8 = 0;
    mUnk_3fc = 0;
    mUnk_400 = 0;
    mUnk_404 = 0;
    mUnk_408 = 0x400;
    mUnk_40c = 0;
    mUnk_40e = 0x7fff;
    mUnk_410 = 0x7fff;
    mUnk_412 = 0;
    mUnk_414 = 0;
    mUnk_418 = 0;
    mUnk_41c = 0;
    mUnk_41e = 0xff;
    mUnk_41f = 0x1e;
    func_020075f0((Unk020075cc *) &mUnk_420, 0, 0);
    func_020075f0((Unk020075cc *) &mUnk_434, 0, 0);
    mUnk_44b = 0;
    mUnk_44c = 0;
    mUnk_450 = 0;
    mUnk_454 = 0;
    mUnk_458 = 0;
    mUnk_45c = 0;
    mUnk_464 = 0;
    mUnk_468 = 0;
    mUnk_46c = 0;
    mUnk_470 = 0;
    mUnk_474 = 0;
    mUnk_478 = 0;
    func_02003a4c(data_020f1884, (Unk02003260A *) this);
    mUnk_384.x = mUnk_384.y = mUnk_384.z = 0;
    mUnk_390 = mUnk_394 = mUnk_398 = 0;
    mUnk_39c.x = mUnk_39c.y = mUnk_39c.z = 0;
    mUnk_3a8 = mUnk_3ac = mUnk_3b0 = 0;
    mUnk_3b4.x = mUnk_3b4.y = mUnk_3b4.z = 0;
    mUnk_3c0 = mUnk_3c4 = mUnk_3c8 = 0;
    mUnk_70 = 0x1000;
    mUnk_74 = 0x1000;
    mUnk_78 = 0x1000;
    mUnk_418 = 0x1c00;
    func_02006d48((Unk02006d48 *) this);
}
