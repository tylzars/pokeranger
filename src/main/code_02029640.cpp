#include "main/code_02029640.h"
#include "main/code_0201dba4.h"
#include "main/code_0202ac08.h"

#pragma thumb off

void SetObjMatrix(Obj *obj, s32 *values) {
    ObjMgrBase *mgr = GetObjMgr(obj);
    ObjMatrix *matrix;
    if (obj->mMatrixIndex == -1) {
        obj->mMatrixIndex = AllocBit(&mgr->mUsedMatrixMask);
    }
    matrix = &mgr->mOamBuffer[obj->mMatrixIndex];
    matrix->mEntries[0].mMatrixElement = values[0] >> 4;
    matrix->mEntries[1].mMatrixElement = values[1] >> 4;
    matrix->mEntries[2].mMatrixElement = values[2] >> 4;
    matrix->mEntries[3].mMatrixElement = values[3] >> 4;
}

void FreeObjMatrix(Obj *obj) {
    if (obj->mMatrixIndex != -1) {
        u32 *usedMask = &GetObjMgr(obj)->mUsedMatrixMask;
        FreeBit(usedMask, obj->mMatrixIndex);
        obj->mMatrixIndex = -1;
    }
}
