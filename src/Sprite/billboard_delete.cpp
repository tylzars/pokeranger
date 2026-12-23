#include "Sprite/billboard_delete.h"
#include "Graphics/texture_vram.h"
#include "Sprite/billboard_anim_restart.h"

#pragma thumb off

inline Billboard::~Billboard() {}

static void DeleteBillboard(Billboard *billboard) {
    delete billboard;
}
