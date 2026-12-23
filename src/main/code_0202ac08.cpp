#include "main/code_0202ac08.h"
#include "main/code_020295fc.h"
#include "main/code_0201dba4.h"

#pragma thumb off

// Takes the lowest free bit of the mask, or -1 when all 32 are taken.
s32 AllocBit(u32 *usedMask) {
    u32 bits = *usedMask;
    s32 i = 0;
    for (; i < 32; bits >>= 1, i++) {
        if ((bits & 1) == 0) {
            *usedMask = *usedMask | (1 << i);
            return i;
        }
    }
    return -1;
}

void FreeBit(u32 *usedMask, s32 bit) {
    *usedMask = *usedMask & ~(1 << bit);
}

ObjMgrBase *GetObjMgr(Obj *obj) {
    if (obj->mFlags & OBJ_FLAG_SUB_SCREEN) {
        return gObjSubMgr;
    }
    return gObjMainMgr;
}
