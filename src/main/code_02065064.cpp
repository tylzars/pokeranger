#include "main/code_02065064.h"
#include "main/code_02064f60.h"
#include "main/code_020651f8.h"
#include "main/code_020539cc.h"
#include "main/code_0200568c.h"

#pragma thumb off

UnkStruct_02064f60 *func_02065064(UnkStruct_02064f60 *a, u8 b, s32 c) {
    *(void **) a = data_020e820c;
    a->mUnk_04 = b;
    a->mUnk_05 = 0xff;
    a->mUnk_06 = 0;
    a->mUnk_07 = 0x21;
    func_020651f8(&a->mUnk_08);
    a->mUnk_34 = c;
    UnkStruct_02064f60 *d = data_020f4584->mUnk_00;
    if (d) {
        d->mUnk_38 = a;
        a->mUnk_3c = d;
    } else {
        a->mUnk_3c = 0;
    }
    data_020f4584->mUnk_00 = a;
    return a;
}
