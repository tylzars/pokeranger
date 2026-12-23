#include "rom_archive_init_and_callbacks.h"
#include "archive_register_load_and_command_queue.h"
#include "card_rom_read_and_dma.h"
#include "card_locks_init_and_backup_identify.h"
#include "card_backup_requests_and_access_init.h"
#include "file_and_archive_types.h"
#include "interrupt_and_copy_declarations.h"
#include "file_open_read_and_seek.h"
#include "lock_id_and_cartridge_unlock.h"

void OnRomReadDone(void *arc) {
    NotifyArchiveAsyncEnd(arc, 0);
}

// Archive read callback that reads from the card in the background.
FSResult FSi_ReadRomCallback(FSArchive *archive, void *dst, u32 src, u32 len) {
    ReadRom(fsi_default_dma_no, src, dst, len, OnRomReadDone, archive, 1);
    return ARCHIVE_RESULT_RUNNING_IN_BACKGROUND;
}

s32 WriteDummyCallback(FSArchive *arc, const void *src, u32 dst, u32 len) {
    return 1;
}

FSResult FSi_RomArchiveProc(FSFile *file, FSCommandType command) {
    switch (command) {
        case 9:
            CARD_LockRom(fsi_card_lock_id);
            return 0;
        case 10:
            CARD_UnlockRom(fsi_card_lock_id);
            return 0;
        case 1:
            return 4;
        default:
            return 8;
    }
}

s32 ReadDummyCallback(FSArchive *arc, void *dst, u32 src, u32 len) {
    return 1;
}

// Archive callback that rejects every command.
FSResult FSi_EmptyArchiveProc(FSFile *file, FSCommandType command) {
    return ARCHIVE_RESULT_UNSUPPORTED;
}

static u8 gRomArchiveLabel[4] = "rom";

u32 is_init;
u32 fsi_card_lock_id;
OverlayTableImage fsi_ovt9;
OverlayTableImage fsi_ovt7;
u32 fsi_default_dma_no;
FSArchive fsi_arc_rom;

void FSi_InitRom(u32 dmaNo) {
    fsi_default_dma_no = dmaNo;
    fsi_card_lock_id = OS_GetLockID();
    fsi_ovt9.mData = 0;
    fsi_ovt9.mSize = 0;
    fsi_ovt7.mData = 0;
    fsi_ovt7.mSize = 0;
    InitCardAccess();
    InitArchive(&fsi_arc_rom);
    RegisterArchiveName(&fsi_arc_rom, gRomArchiveLabel, 3);
    if (SYSTEM_WORK_PTR->mWmBootBuf.mBootType == 2) {
        fsi_ovt9.mData = -1;
        fsi_ovt9.mSize = 0;
        fsi_ovt7.mData = -1;
        fsi_ovt7.mSize = 0;
        SetArchiveProc(&fsi_arc_rom, FSi_EmptyArchiveProc, -1);
        LoadArchive(&fsi_arc_rom, 0, 0, 0, 0, 0, ReadDummyCallback, WriteDummyCallback);
    } else {
        const CARDRomRegion *const v1 = GetNameTableRegion();
        const CARDRomRegion *const v2 = GetFileTableRegion();
        SetArchiveProc(&fsi_arc_rom, FSi_RomArchiveProc, 0x602);
        if (v1->mOffset == -1 || v1->mOffset == 0 || v2->mOffset == -1 || v2->mOffset == 0) {
            return;
        }
        LoadArchive(&fsi_arc_rom, 0, v2->mOffset, v2->mLength, v1->mOffset, v1->mLength,
                    FSi_ReadRomCallback, WriteDummyCallback);
    }
}

u32 SetDefaultFsDma(u32 dmaNo) {
    u32 enabled;
    u32 prevDmaNo;
    u32 wasRunning;

    enabled = OS_DisableInterrupts();
    prevDmaNo = fsi_default_dma_no;
    wasRunning = SuspendArchive(&fsi_arc_rom);
    fsi_default_dma_no = dmaNo;
    if (wasRunning != 0) {
        ResumeArchive(&fsi_arc_rom);
    }
    OS_RestoreInterrupts(enabled);
    return prevDmaNo;
}

// Copies the ROM archive tables into the given memory.
u32 FS_TryLoadTable(u32 mem, u32 size) {
    return LoadArchiveTables(&fsi_arc_rom, mem, size);
}

void FS_Init(u32 dmaNo) {
    if (is_init != 0) {
        return;
    }
    is_init = 1;
    FSi_InitRom(dmaNo);
}

s32 IsAvailable(void) {
    return is_init;
}
