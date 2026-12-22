#include "main/code_0202b5c8.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b89c.h"
#include "main/code_0202b7d4.h"
#include "main/code_0202b750.h"

#pragma thumb off

// Sets the sizes and BG number, then sets up the chars, palette and screen map blocks.
void InitBg(Unk0202ba08 *background, u32 bgNumber, u16 charsSize, u16 paletteSize, u32 screenEntries) {
    SetBgCharsSize(background, charsSize);
    SetBgPaletteSize(background, paletteSize);
    SetBgScreenEntryCount(background, screenEntries);
    background->mBgNumber = bgNumber;
    SetupBgChars(background, bgNumber);
    SetupBgPalette(background);
    SetupBgScreenMap(background);
}
