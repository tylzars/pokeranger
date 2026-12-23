#include "Sprite/billboard_and_telop.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Sprite/anim_player.h"
#include "Sprite/billboard.h"
#include "Memory/heap_setting_exchange.h"
#include "Menu/hp_gauge.h"
#include "File/data_file_cache.h"
#include "File/data_file_relocate.h"
#include "Menu/menu_screens.h"
#include "Math/vector_arithmetic.h"
#include "Memory/new_and_delete.h"
#include "File/compressible_file.h"
#include "types.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "Graphics/texture_vram.h"
#include "Graphics/palette_blend.h"
#include "Runtime/string_append_and_compare.h"
#include "Runtime/string_copy.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "file_open_read_and_seek.h"
#include "registers.h"
#include "Camera/camera.h"
#include "Sound/sound_mgr.h"

#define TELOP_COUNT 39
// Full alpha, 30 in fx12
#define TELOP_ALPHA_MAX 0x1e000

#pragma thumb on

inline Billboard::Billboard() {
    InitBillboard(this);
}

inline Billboard::~Billboard() {}

u8 *GetDataFileRefEntryByIndex(CachedDataFileRef *ref, u32 index) {
    CachedDataFile *file = ref->mFile;
    GetDataFileCache();
    if (file != NULL) {
        return GetDataEntryByIndex(file, index);
    }
    return NULL;
}

#pragma thumb off
