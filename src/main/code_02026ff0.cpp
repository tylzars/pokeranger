#include "main/code_02026ff0.h"
#include "main/code_02022808.h"
#include "main/code_02007818.h"

void RemoveLineCharacter(CaptureLine *line, void *character) {
    s32 i;
    s32 j;
    s32 noLooped = 0;
    Unk02003260A *emptyLooped = NULL;
    s32 noRepeat = 0;
    Unk02003260A *emptyRepeat = NULL;
    LineCharacter *entry;
    LineCharacter *repeatEntry;

    for (i = 0; i < 10; i++) {
        entry = &line->mUnk_4cb8[i];
        if (IsCharacterHandleValid(entry) != 0) {
            s32 current;
            if (IsCharacterHandleValid(entry) != 0) {
                current = (s32) entry->mCharacter.mCharacter;
            } else {
                current = noLooped;
            }
            if ((s32) character == current) {
                SetCharacterHandle(&entry->mCharacter, emptyLooped);
            }
        }
    }
    for (j = 0; j < 10; j++) {
        repeatEntry = &line->mUnk_4d30[j];
        if (IsCharacterHandleValid(repeatEntry) != 0) {
            s32 repeatCurrent;
            if (IsCharacterHandleValid(repeatEntry) != 0) {
                repeatCurrent = (s32) repeatEntry->mCharacter.mCharacter;
            } else {
                repeatCurrent = noRepeat;
            }
            if ((s32) character == repeatCurrent) {
                SetCharacterHandle(&repeatEntry->mCharacter, emptyRepeat);
            }
        }
    }
}
