#include "main/code_02029640.h"
#include "main/code_0201dba4.h"
#include "main/code_0202ac08.h"

#pragma thumb off

void func_0202967c(Obj *obj, s32 *values) {
    ObjMgrBase *mgr = func_0202ac08(obj);
    Unk020f1984C *matrix;
    if (obj->mUnk_2b == -1) {
        obj->mUnk_2b = AllocBit(&mgr->mUnk_3c38);
    }
    matrix = &mgr->mUnk_0008[obj->mUnk_2b];
    matrix->mUnk_00[0].mUnk_06 = values[0] >> 4;
    matrix->mUnk_00[1].mUnk_06 = values[1] >> 4;
    matrix->mUnk_00[2].mUnk_06 = values[2] >> 4;
    matrix->mUnk_00[3].mUnk_06 = values[3] >> 4;
}

void func_02029640(Obj *obj) {
    if (obj->mUnk_2b != -1) {
        u32 *usedMask = &func_0202ac08(obj)->mUnk_3c38;
        FreeBit(usedMask, obj->mUnk_2b);
        obj->mUnk_2b = -1;
    }
}
