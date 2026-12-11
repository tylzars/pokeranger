#include "code_020cbf14.h"

s32 func_020cc154(FSArchive *archive, const void *src, u32 dst, u32 len);
extern FSArchive fsi_arc_rom;
s32 FSi_EmptyArchiveProc(FSFile *file, u32 command);
s32 FSi_RomArchiveProc(FSFile *file, u32 command);
s32 OS_GetLockID(void);
u32 func_020cb1d0(FSArchive *archive, u8 *base, u32 fat, u32 fatSize, u32 fnt, u32 fntSize,
                   FS_ARCHIVE_READ_FUNC readFunc, FS_ARCHIVE_WRITE_FUNC writeFunc);
extern u32 fsi_default_dma_no;
s32 func_020cc0bc(FSArchive *archive, void *dst, u32 src, u32 len);
u32 func_020cb248(FSArchive *archive, const u8 *name, s32 nameLen);
void func_020cb358(FSArchive *archive);
void func_020cff10(void);
extern u32 fsi_card_lock_id;
s32 FSi_ReadRomCallback(FSArchive *archive, void *dst, u32 src, u32 len);
void func_020caf78(FSArchive *archive, FS_ARCHIVE_PROC_FUNC proc, u32 flags);
extern u8 gRomArchiveLabel[4];
extern Unk020cbf14 fsi_ovt7;
extern Unk020cbf14 fsi_ovt9;

void FSi_InitRom(u32 dmaNo) {
    fsi_default_dma_no = dmaNo;
    fsi_card_lock_id = OS_GetLockID();
    fsi_ovt9.mUnk_00 = 0;
    fsi_ovt9.mUnk_04 = 0;
    fsi_ovt7.mUnk_00 = 0;
    fsi_ovt7.mUnk_04 = 0;
    func_020cff10();
    func_020cb358(&fsi_arc_rom);
    func_020cb248(&fsi_arc_rom, gRomArchiveLabel, 3);
    if (((OSSystemWork *) 0x027ffc00)->mWmBootBuf.mBootType == 2) {
        fsi_ovt9.mUnk_00 = -1;
        fsi_ovt9.mUnk_04 = 0;
        fsi_ovt7.mUnk_00 = -1;
        fsi_ovt7.mUnk_04 = 0;
        func_020caf78(&fsi_arc_rom, FSi_EmptyArchiveProc, -1);
        func_020cb1d0(&fsi_arc_rom, 0, 0, 0, 0, 0, func_020cc0bc, func_020cc154);
    } else {
        const CARDRomRegion *const v1 = func_0206a820_inline1();
        const CARDRomRegion *const v2 = func_0206a820_inline2();
        func_020caf78(&fsi_arc_rom, FSi_RomArchiveProc, 0x602);
        if (v1->mOffset == (void *) -1 || v1->mOffset == 0 || v2->mOffset == (void *) -1 || v2->mOffset == 0) {
            return;
        }
        func_020cb1d0(&fsi_arc_rom, 0, (u32) v2->mOffset, v2->mLength, (u32) v1->mOffset, v1->mLength,
                       FSi_ReadRomCallback, func_020cc154);
    }
}
