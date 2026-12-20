#include "code_020cc15c.h"
#include "code_020cc1a8.h"
#include "code_020cff94.h"

extern u32 fsi_default_dma_no;

// Archive read callback that reads from the card in the background.
s32 FSi_ReadRomCallback(FSArchive *archive, void *dst, u32 src, u32 len) {
    func_020cff94(fsi_default_dma_no, src, dst, len, func_020cc1a8, archive, 1);
    return ARCHIVE_RESULT_RUNNING_IN_BACKGROUND;
}
