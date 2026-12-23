#include "main/code_02007574.h"
#include "main/code_02007558.h"

#pragma thumb off

PaletteBlend *InitPaletteBlend(PaletteBlend *handle) {
    ConstructTextureVram(handle);
    ResetPaletteBlend(handle);
    return handle;
}
