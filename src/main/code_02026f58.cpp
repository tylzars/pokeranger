#include "main/code_02026f58.h"
#include "main/code_0204307c.h"
#include "main/code_02026ff0.h"
#include "main/code_02007818.h"

void RemoveAllLineCharacters(CaptureLine *line) {
    s32 i;
    s32 j;
    UnkStruct_020346f0 *noCharacter = NULL;
    Unk02003260A *emptyLooped = NULL;
    Unk02003260A *emptyRepeat = NULL;
    LineCharacter *entry;
    LineCharacter *repeatEntry;
    for (i = 0; i < 10; i++) {
        entry = &line->mUnk_4cb8[i];
        if (IsCharacterHandleValid(entry) != 0) {
            UnkStruct_020346f0 *character;
            if (IsCharacterHandleValid(entry) != 0) {
                character = (UnkStruct_020346f0 *) entry->mCharacter.mUnk_00;
            } else {
                character = noCharacter;
            }
            character->ResetCaptureCount();
            SetCharacterHandle(&entry->mCharacter, emptyLooped);
        }
    }
    for (j = 0; j < 10; j++) {
        repeatEntry = &line->mUnk_4d30[j];
        if (IsCharacterHandleValid(repeatEntry) != 0) {
            SetCharacterHandle(&repeatEntry->mCharacter, emptyRepeat);
        }
    }
}

s32 GetLineLengthLimit(CaptureLine *line) {
    if (line->mUnk_e1f8 == 16) {
        return line->mUnk_1010 << 1;
    }
    return line->mUnk_1010;
}
