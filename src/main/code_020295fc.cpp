#include "main/code_020295fc.h"

#pragma thumb off

void ResetObj(Obj *obj) {
    obj->mUnk_1c = 0;
    obj->mUnk_20 = NULL;
    obj->mUnk_24 = NULL;
    obj->mUnk_04 = obj->mUnk_08 = 0;
    obj->mUnk_28 = 0;
    obj->mUploadedCellIndex = -1;
    obj->mUnk_2b = -1;
    obj->mUnk_2c = 0;
    obj->mUnk_2e = 0;
    obj->mUnk_30 = 0;
    func_02029eb4(obj);
}
