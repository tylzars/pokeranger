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
        gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, GX_LoadOBJ, data,
                                      obj->mCharsVram->mBlock->mStart, size);
    }
}

void QueueSubObjChars(Obj *obj, void *data, u32 size) {
    if (obj->mCharsVram != NULL && (obj->mFlags & OBJ_FLAG_STREAM_CHARS) == 0) {
        DC_FlushRange(data, size);
        gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, GXS_LoadOBJ, data,
                                      obj->mCharsVram->mBlock->mStart, size);
    }
}

void QueueMainObjPalette(Obj *obj, void *data, u16 size) {
    if (obj->mPaletteVram != NULL) {
        DC_FlushRange(data, size);
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_OBJ_PALETTE, data,
                                       obj->mPaletteVram->mEntry->mBlock->mStart, size);
    }
}

void QueueSubObjPalette(Obj *obj, void *data, u16 size) {
    if (obj->mPaletteVram != NULL) {
        DC_FlushRange(data, size);
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_OBJ_PALETTE, data,
                                       obj->mPaletteVram->mEntry->mBlock->mStart, size);
    }
}
