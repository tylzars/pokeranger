#include "main/code_02095d48.h"
#include "main/code_02029ab4.h"
#include "main/code_0206fd84.h"
#include "code_020c5034.h"
#include "code_020c4fd4.h"
#include "main/code_020b6508.h"

#pragma thumb off

void QueueMainObjChars(Obj *obj, void *data, u32 size) {
    if (obj->mCharsVram != NULL && (obj->mFlags & OBJ_FLAG_STREAM_CHARS) == 0) {
        DC_FlushRange(data, size);
        QueueCallFourArgs(gCallQueue, 0x96, (s32) GX_LoadOBJ, (s32) data, obj->mCharsVram->mBlock->mStart, size);
    }
}

void QueueSubObjChars(Obj *obj, void *data, u32 size) {
    if (obj->mCharsVram != NULL && (obj->mFlags & OBJ_FLAG_STREAM_CHARS) == 0) {
        DC_FlushRange(data, size);
        QueueCallFourArgs(gCallQueue, 0x96, (s32) GXS_LoadOBJ, (s32) data, obj->mCharsVram->mBlock->mStart, size);
    }
}

void QueueMainObjPalette(Obj *obj, void *data, u32 size) {
    if (obj->mPaletteVram != NULL) {
        DC_FlushRange(data, size);
        QueueCallThreeArgs(gCallQueue, 0x37, (s32) data, obj->mPaletteVram->mEntry->mBlock->mStart, size);
    }
}

void QueueSubObjPalette(Obj *obj, void *data, u32 size) {
    if (obj->mPaletteVram != NULL) {
        DC_FlushRange(data, size);
        QueueCallThreeArgs(gCallQueue, 0x68, (s32) data, obj->mPaletteVram->mEntry->mBlock->mStart, size);
    }
}
