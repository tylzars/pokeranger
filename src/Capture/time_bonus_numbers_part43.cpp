#include "Capture/capture_numbers.h"
#include "Capture/time_bonus_numbers.h"
#include "Capture/capture_line_class.h"
#include "Sprite/billboard.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "Math/hardware_divide.h"
#include "Sprite/anim_player.h"
#include "Graphics/palette_blend.h"
#include "Graphics/texture_vram.h"
#include "Runtime/array_runtime.h"
#include "Memory/new_and_delete.h"
#include "File/compressible_file.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_relocate.h"
#include "File/data_file_load.h"
#include "Menu/menu_screens.h"
#include "fixed_divide_and_square_root.h"
#include "registers.h"
#include "Map/map.h"
#include "Pokemon/hit_rate.h"
#include "Mode/mode_mgr_classes.h"

#pragma thumb on

inline Billboard::Billboard() {
    InitBillboard(this);
}

void AdvanceTimeBonuses(TimeBonusMgr *views) {
    s32 i;
    for (i = 0; i < 4; i++) {
        views->mNumbers[i].AdvanceTimeBonusNumber();
    }
}

void DrawTimeBonuses(TimeBonusMgr *views) {
    s32 i;
    for (i = 0; i < 4; i++) {
        views->mNumbers[i].DrawTimeBonusNumber();
    }
}
