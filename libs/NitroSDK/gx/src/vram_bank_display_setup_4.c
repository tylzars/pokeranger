#include "vram_bank_display_setup_4.h"
#include "model_texture_bind_2.h"
#include "code_020c1f28.h"

u32 disableBankForX_(u16 *group) {
    u32 r;

    r = *group;
    *group = 0;
    if (r & 1) {
        reg_GX_VRAMCNT_A = 0;
    }
    if (r & 2) {
        reg_GX_VRAMCNT_B = 0;
    }
    if (r & 4) {
        reg_GX_VRAMCNT_C = 0;
    }
    if (r & 8) {
        reg_GX_VRAMCNT_D = 0;
    }
    if (r & 0x10) {
        reg_GX_VRAMCNT_E = 0;
    }
    if (r & 0x20) {
        reg_GX_VRAMCNT_F = 0;
    }
    if (r & 0x40) {
        reg_GX_VRAMCNT_G = 0;
    }
    if (r & 0x80) {
        reg_GX_VRAMCNT_H = 0;
    }
    if (r & 0x100) {
        reg_GX_VRAMCNT_I = 0;
    }
    OSi_UnlockVram(r, gVramLockId);
    return r;
}
