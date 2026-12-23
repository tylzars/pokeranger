#include "main/code_02007574.h"
#include "main/code_02007558.h"

#pragma thumb off

Unk02007558 *InitPaletteBlend(Unk02007558 *handle) {
    ConstructTextureVram(handle);
    ResetPaletteBlend(handle);
    return handle;
}
