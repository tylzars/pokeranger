#include "code_020cc15c.h"

void func_020cc1a8(void *arg);
extern u32 fsi_default_dma_no;
void func_020cff94(u32 dma, u32 src, u32 dst, u32 len, CARDCallback callback, void *callbackArg, u32 isAsync);

// Archive read callback that reads from the card in the background.
s32 FSi_ReadRomCallback(FSArchive *archive, void *dst, u32 src, u32 len) {
    func_020cff94(fsi_default_dma_no, src, (u32) dst, len, func_020cc1a8, archive, 1);
    return ARCHIVE_RESULT_RUNNING_IN_BACKGROUND;
}
