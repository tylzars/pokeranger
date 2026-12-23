#include "main/code_020295fc.h"

#pragma thumb off

void ResetObj(Obj *obj) {
    obj->mDesc = NULL;
    obj->mCharsVram = NULL;
    obj->mPaletteVram = NULL;
    obj->mX = obj->mY = 0;
    obj->mFlags = 0;
    obj->mUploadedCellIndex = -1;
    obj->mMatrixIndex = -1;
    obj->mPriority = 0;
    obj->mAttr0Mode = 0;
    obj->mAttrBits = 0;
    RewindObjAnim(obj);
}
