#include "code_020cc0c4.h"

void CARD_LockRom(u16 lockId);
void CARD_UnlockRom(u16 lockId);
extern u32 fsi_card_lock_id;

s32 FSi_RomArchiveProc(FSFile *file, u32 command) {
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
