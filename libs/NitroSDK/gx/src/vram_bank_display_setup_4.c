#include "vram_bank_display_setup_4.h"
#include "model_texture_bind_2.h"
#include "code_020c1f28.h"

u32 disableBankForX_(u16 *group) {
    u32 banks;

    banks = *group;
    *group = 0;
    if (banks & 1) {
        reg_GX_VRAMCNT_A = 0;
    }
    if (banks & 2) {
        reg_GX_VRAMCNT_B = 0;
    }
    if (banks & 4) {
        reg_GX_VRAMCNT_C = 0;
    }
    if (banks & 8) {
        reg_GX_VRAMCNT_D = 0;
    }
    if (banks & 0x10) {
        reg_GX_VRAMCNT_E = 0;
    }
    if (banks & 0x20) {
        reg_GX_VRAMCNT_F = 0;
    }
    if (banks & 0x40) {
        reg_GX_VRAMCNT_G = 0;
    }
    if (banks & 0x80) {
        reg_GX_VRAMCNT_H = 0;
    }
    if (banks & 0x100) {
        reg_GX_VRAMCNT_I = 0;
    }
    OSi_UnlockVram(banks, gVramLockId);
    return banks;
}
