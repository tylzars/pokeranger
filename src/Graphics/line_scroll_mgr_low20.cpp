#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Sprite/anim_player.h"
#include "Sprite/billboard.h"
#include "Graphics/palette_blend.h"
#include "Graphics/texture_vram.h"
#include "File/data_file_cache.h"
#include "Memory/new_and_delete.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "Sprite/billboard_and_telop.h"
#include "Effect/polygon_effect.h"
#include "registers.h"
#include "Message/text_printer.h"

#pragma thumb off

inline Billboard::Billboard() {
    InitBillboard(this);
}

inline Billboard::~Billboard() {}

void GetMainBg0Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2_BG0OFS & 0x1ff;
    *outY = (reg_G2_BG0OFS & 0x1ff0000) >> 16;
}

void GetMainBg1Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2_BG1OFS & 0x1ff;
    *outY = (reg_G2_BG1OFS & 0x1ff0000) >> 16;
}

void GetMainBg2Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2_BG2OFS & 0x1ff;
    *outY = (reg_G2_BG2OFS & 0x1ff0000) >> 16;
}

void GetMainBg3Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2_BG3OFS & 0x1ff;
    *outY = (reg_G2_BG3OFS & 0x1ff0000) >> 16;
}

void GetSubBg0Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2S_DB_BG0OFS & 0x1ff;
    *outY = (reg_G2S_DB_BG0OFS & 0x1ff0000) >> 16;
}

void GetSubBg1Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2S_DB_BG1OFS & 0x1ff;
    *outY = (reg_G2S_DB_BG1OFS & 0x1ff0000) >> 16;
}

void GetSubBg2Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2S_DB_BG2OFS & 0x1ff;
    *outY = (reg_G2S_DB_BG2OFS & 0x1ff0000) >> 16;
}

void GetSubBg3Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2S_DB_BG3OFS & 0x1ff;
    *outY = (reg_G2S_DB_BG3OFS & 0x1ff0000) >> 16;
}

s32 GetMainBgMode() {
    return reg_GX_DISPCNT & 7;
}
