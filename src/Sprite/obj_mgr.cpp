#include "Sprite/obj_mgr.h"
#include "Sprite/obj.h"
#include "Mode/mode_mgr.h"
#include "Graphics/obj_chars_vram_mgr.h"
#include "Graphics/obj_palette_vram_mgr.h"
#include "Script/script_commands.h"

#pragma thumb off

void ReadObjMatrix(ObjMatrix *matrix, s32 *values) {
    values[0] = matrix->mEntries[0].mMatrixElement << 4;
    values[1] = matrix->mEntries[1].mMatrixElement << 4;
    values[2] = matrix->mEntries[2].mMatrixElement << 4;
    values[3] = matrix->mEntries[3].mMatrixElement << 4;
}

ObjSubMgr *gObjSubMgr;
u32 gStagingWordCount;
u32 gStagingWords[0x800];

// Words for a queued load come from a ring buffer that wraps to the start when full.
u32 *TakeStagingWords(u32 count) {
    u32 *words = gStagingWords;
    if (gStagingWordCount + count > 0x800) {
        gStagingWordCount = 0;
    }
    u32 used = gStagingWordCount;
    u32 next = used + count;
    u32 *start = words + used;
    gStagingWordCount = next;
    return start;
}

void ClearBitMask(u32 *usedMask) {
    *usedMask = 0;
}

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

#pragma thumb on

ObjMainMgr *gObjMainMgr;

#pragma thumb off

ObjMainMgr::ObjMainMgr(s32 vramSize) : ObjMgrBase(vramSize) {
    gObjMainMgr = this;
}

ObjSubMgr::ObjSubMgr(s32 vramSize) : ObjMgrBase(vramSize) {
    gObjSubMgr = this;
}

#pragma thumb on
