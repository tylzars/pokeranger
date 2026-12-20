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

// non-matching: size: new (&a->mUnk_08) Unk02007048 with cmp r4, #0 / beq.n before the inlined constructor body vs the
// body without a check; movs r0, #0 before the call vs movs r2, #0
Unk02003260A *func_020058f0(Unk02003260A *a, s32 b) {
    *(const void **) a = data_020e48ec;
    a->mUnk_04 = data_020e4210;
    data_020e4210++;
    if (data_020e4210 == 0) {
        data_020e4210++;
    }
    new (&a->mUnk_08) Unk02007048;
    func_02065064((UnkStruct_02064f60 *) &a->mUnk_2b8, 0, (s32) a);
    a->mUnk_2f8 = (Unk02040018E *) b;
    a->mUnk_2fc = 0;
    a->mUnk_340 = 0;
    a->mUnk_300 = 0x1000;
    a->mUnk_304 = func_02058668(0, 0x1000);
    a->mUnk_308 = 6;
    a->mUnk_30c = 0;
    a->mUnk_310 = 0;
    a->mUnk_311 = 0;
    a->mUnk_338 = 0;
    a->mUnk_33c = 0;
    func_02046e8c((Unk02046e8c *) &a->mUnk_344);
    a->mUnk_344 = (u32) data_020e48fc;
    a->mUnk_36c = 0;
    *(const void **) a = data_020e434c;
    a->mUnk_08 = (u32) data_020e44f0;
    a->mUnk_2b8 = (u32) data_020e4508;
    a->mUnk_344 = (u32) data_020e4530;
    a->mUnk_37c = 0;
    a->mUnk_380 = 0;
    a->mUnk_3cc = 0;
    a->mUnk_3d0 = 0;
    a->mUnk_3d4 = 0x7fffffff;
    a->mUnk_3d8 = 0;
    a->mUnk_3dc = 0;
    a->mUnk_3e0 = 0x1000;
    a->mUnk_3e4 = 0x1000;
    a->mUnk_3e8 = 0x1000;
    a->mUnk_3ec = 0;
    a->mUnk_3f0 = 0;
    a->mUnk_3f4 = 0;
    a->mUnk_3f8 = 0;
    a->mUnk_3fc = 0;
    a->mUnk_400 = 0;
    a->mUnk_404 = 0;
    a->mUnk_408 = 0x400;
    a->mUnk_40c = 0;
    a->mUnk_40e = 0x7fff;
    a->mUnk_410 = 0x7fff;
    a->mUnk_412 = 0;
    a->mUnk_414 = 0;
    a->mUnk_418 = 0;
    a->mUnk_41c = 0;
    a->mUnk_41e = 0xff;
    a->mUnk_41f = 0x1e;
    func_020075f0(&a->mUnk_420, 0, 0);
    func_020075f0(&a->mUnk_434, 0, 0);
    a->mUnk_44b = 0;
    a->mUnk_44c = 0;
    a->mUnk_450 = 0;
    a->mUnk_454 = 0;
    a->mUnk_458 = 0;
    a->mUnk_45c = 0;
    a->mUnk_464 = 0;
    a->mUnk_468 = 0;
    a->mUnk_46c = 0;
    a->mUnk_470 = 0;
    a->mUnk_474 = 0;
    a->mUnk_478 = 0;
    func_02003a4c(data_020f1884, a);
    a->mUnk_384 = a->mUnk_388 = a->mUnk_38c = 0;
    a->mUnk_390 = a->mUnk_394 = a->mUnk_398 = 0;
    a->mUnk_39c = a->mUnk_3a0 = a->mUnk_3a4 = 0;
    a->mUnk_3a8 = a->mUnk_3ac = a->mUnk_3b0 = 0;
    a->mUnk_3b4 = a->mUnk_3b8 = a->mUnk_3bc = 0;
    a->mUnk_3c0 = a->mUnk_3c4 = a->mUnk_3c8 = 0;
    ((Unk02007048 *) &a->mUnk_08)->mUnk_70 = 0x1000;
    ((Unk02007048 *) &a->mUnk_08)->mUnk_74 = 0x1000;
    ((Unk02007048 *) &a->mUnk_08)->mUnk_78 = 0x1000;
    a->mUnk_418 = 0x1c00;
    func_02006d48((Unk02006d48 *) a);
    return a;
}
