#include "main/code_02005420.h"

#pragma thumb on

BOOL LoadBillboardObjDescs(CachedDataFileRef *fileRef, Billboard *billboard, const void *fileName,
                           const Unk020054e0B *entryNames, s32 count, ObjDescEntry **entries, u8 streamed) {
    if (LoadObjDescEntries(fileRef, fileName, entryNames, count, entries) != 0) {
        AllocBillboardDescTexture(billboard, entries, count, streamed);
        return TRUE;
    }
    return FALSE;
}
