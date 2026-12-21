#include "main/code_02064f60.h"
#include "main/code_020539cc.h"
#include "main/code_0200568c.h"

#pragma thumb off

CollCommon *func_02064f60(CollCommon *a) {
    *(void **) a = data_020e820c;
    if (data_020f4584->mUnk_00 == a) {
        data_020f4584->mUnk_00 = a->mUnk_3c;
        return a;
    }
    if (a->mUnk_38 != 0) {
        ((CollCommon *) a->mUnk_38)->mUnk_3c = a->mUnk_3c;
    }
    if (a->mUnk_3c != 0) {
        ((CollCommon *) a->mUnk_3c)->mUnk_38 = a->mUnk_38;
    }
    return a;
}
