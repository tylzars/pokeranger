#include "code_020cbf14.h"
#include "code_020cc154.h"
#include "code_020cc0bc.h"
#include "code_020caef8.h"
#include "code_020cb358.h"
#include "code_020cfc70.h"
#include "sound_archive_load.h"
#include "code_020cc0b4.h"
#include "code_020cc0c4.h"
#include "code_020cc15c.h"

s32 OS_GetLockID(void);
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
    if (((OSSystemWork *) 0x027ffc00)->mWmBootBuf.mBootType == 2) {
        fsi_ovt9.mData = -1;
        fsi_ovt9.mSize = 0;
        fsi_ovt7.mData = -1;
        fsi_ovt7.mSize = 0;
        SetArchiveProc(&fsi_arc_rom, FSi_EmptyArchiveProc, -1);
        LoadArchive(&fsi_arc_rom, 0, 0, 0, 0, 0, ReadDummyCallback, WriteDummyCallback);
    } else {
        const CARDRomRegion *const v1 = func_0206a820_inline1();
        const CARDRomRegion *const v2 = func_0206a820_inline2();
        SetArchiveProc(&fsi_arc_rom, FSi_RomArchiveProc, 0x602);
        if (v1->mOffset == (void *) -1 || v1->mOffset == 0 || v2->mOffset == (void *) -1 || v2->mOffset == 0) {
            return;
        }
        LoadArchive(&fsi_arc_rom, 0, (u32) v2->mOffset, v2->mLength, (u32) v1->mOffset, v1->mLength,
                    FSi_ReadRomCallback, WriteDummyCallback);
    }
}
