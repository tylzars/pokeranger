#include "main/code_020b60f8.h"
#include "main/code_020b5504.h"
#include "main/code_020b6508.h"
#include "main/code_0206fd84.h"
#include "code_020c52ec.h"
#include "code_020c833c.h"

#pragma thumb off
#pragma optimize_for_size off

void UploadOrQueueTexture(TextureVram *handle, VramRef *ref, s32 format, const void *texels, u32 size,
                          TexturePiece *pieces, s32 indexSize) {
    u32 address = ref->mBlock->mStart;
    if (!(handle->mFlags & TEXTURE_VRAM_UPLOAD_NOW)) {
        QueueCall(gCallQueue, QUEUED_CALL_START_TEXTURE_UPLOAD);
        if (format == TEXTURE_FORMAT_TWO_PART) {
            QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_TEXTURE, (s32) texels, address, size);
            QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_TEXTURE, (s32) pieces, (address >> 1) + 0x20000,
                               indexSize);
        } else if (pieces != NULL) {
            do {
                QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_TEXTURE, (s32) pieces->mData,
                                   address + pieces->mOffset, pieces->mSize);
                if (pieces->mSize + pieces->mOffset >= size) {
                    break;
                }
                pieces++;
            } while (1);
        } else {
            QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_TEXTURE, (s32) texels, address, size);
        }
        QueueCall(gCallQueue, QUEUED_CALL_FINISH_TEXTURE_UPLOAD);
    } else {
        MI_WaitDma(GXi_DmaId);
        GX_BeginLoadTex();
        if (format == TEXTURE_FORMAT_TWO_PART) {
            GX_LoadTex(texels, address, size);
            GX_LoadTex(pieces, (address >> 1) + 0x20000, indexSize);
        } else if (pieces != NULL) {
            do {
                GX_LoadTex(pieces->mData, address + pieces->mOffset, pieces->mSize);
                if (pieces->mSize + pieces->mOffset >= size) {
                    break;
                }
                pieces++;
            } while (1);
        } else {
            GX_LoadTex(texels, address, size);
        }
        GX_EndLoadTex();
        handle->mFlags |= TEXTURE_VRAM_TEXTURE_UPLOADED;
    }
}
