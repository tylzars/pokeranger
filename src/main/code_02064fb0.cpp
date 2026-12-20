#include "main/code_02064fb0.h"
#include "main/code_020b20b0.h"
#include "main/code_020539cc.h"
#include "main/code_0200568c.h"
#include "main/code_02064f60.h"

#pragma thumb off

UnkStruct_02064f60 *func_02064fb0(UnkStruct_02064f60 *a) {
    *(void **) a = data_020e820c;
    if (data_020f4584->mUnk_00 == a) {
        data_020f4584->mUnk_00 = a->mUnk_3c;
    } else {
        if (a->mUnk_38 != 0) {
            a->mUnk_38->mUnk_3c = a->mUnk_3c;
        }
        if (a->mUnk_3c != 0) {
            a->mUnk_3c->mUnk_38 = a->mUnk_38;
        }
    }
    func_020b20cc(a);
    return a;
}

UnkStruct_02064f60 *func_02065014(UnkStruct_02064f60 *a) {
    *(void **) a = data_020e820c;
    if (data_020f4584->mUnk_00 == a) {
        data_020f4584->mUnk_00 = a->mUnk_3c;
        return a;
    }
    if (a->mUnk_38 != 0) {
        a->mUnk_38->mUnk_3c = a->mUnk_3c;
    }
    if (a->mUnk_3c != 0) {
        a->mUnk_3c->mUnk_38 = a->mUnk_38;
    }
    return a;
}
