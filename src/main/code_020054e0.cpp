#include "main/code_020054e0.h"
#include "main/code_02002398.h"
#include "main/code_02064420.h"
#include "main/code_02064440.h"
#include "main/code_0206445c.h"
#include "main/code_02005214.h"
#include "fixed_vector_math.h"
#include "main/code_02002708.h"

#pragma thumb on

s32 Control::func_v5() {
    return TRUE;
}

s32 Character::IsControlDone() {
    if (mControl != NULL) {
        return mControl->func_v5();
    }
    return 1;
}

void TurnCharacterTowardHeading(Unk02003260A *character, s32 targetHeading) {
    s32 turnStep = character->mTurnPerFrame;
    s32 heading = character->mCharacterHeading;
    s32 difference = targetHeading - heading;
    if (difference > 0x3244) {
        difference -= FX_DivS32(difference + 0x3244, 0x6488) * 0x6488;
    } else if (difference < -0x3244) {
        difference += FX_DivS32((difference < 0 ? -difference : difference) + 0x3244, 0x6488) * 0x6488;
    }
    if ((difference < 0 ? -difference : difference) < turnStep) {
        heading = targetHeading;
    } else if ((difference < 0 ? -difference : difference) == 0x3244) {
        heading += turnStep;
    } else if (difference > 0) {
        heading += turnStep;
    } else if (difference < 0) {
        heading -= turnStep;
    }
    if (heading > 0x3244) {
        heading -= FX_DivS32(heading + 0x3244, 0x6488) * 0x6488;
    } else if (heading < -0x3244) {
        heading += FX_DivS32((heading < 0 ? -heading : heading) + 0x3244, 0x6488) * 0x6488;
    }
    character->mCharacterHeading = heading;
}

void SetCharacterTurnEnabled(Unk02003260A *character, s32 enabled) {
    if (enabled) {
        if ((character->mCharacterFlags & 0x1000) == 0) {
            character->mCharacterFlags |= 0x1000;
            func_02003d04(character,
                          GetDirectionAnimIndex(character->mUnk_3f4, character->mCharacterHeading, character->mUnk_404),
                          0);
        }
    } else {
        if ((character->mCharacterFlags & 0x1000) != 0) {
            character->mCharacterFlags &= ~0x1000;
        }
    }
}

BOOL LoadObjDescEntries(CachedDataFileRef *fileRef, const void *fileName, const Unk020054e0B *entryNames, s32 count,
                        ObjDescEntry **entries) {
    s32 entryIndex;
    if (fileRef != NULL) {
        ReleaseDataFileRef(fileRef);
        if (fileRef != NULL) {
            fileRef = LoadDataFileRef(fileRef, fileName);
        }
        if (fileRef != NULL) {
            for (entryIndex = 0; entryIndex < count; entryIndex++) {
                entries[entryIndex] = (ObjDescEntry *) FindDataFileRefEntry(fileRef, entryNames[entryIndex].mName);
            }
            return TRUE;
        }
    }
    return FALSE;
}
