#include "main/code_020222a8.h"
#include "main/code_02023760.h"
#include "main/code_020207ac.h"
#include "main/code_02021460.h"
#include "main/code_02035760.h"
#include "main/code_0204307c.h"
#include "main/code_020b2bd4.h"
#include "main/code_02007010.h"
#include "main/code_020b2bfc.h"
#include "main/code_020b6508.h"
#include "main/code_0206fd84.h"
#include "fixed_vector_math.h"
#include "main/code_02026444.h"
#include "main/code_02026f58.h"
#include "main/code_02007818.h"
#include "main/code_02047210.h"
#include "main/code_0200568c.h"

#pragma thumb off

void TrimLineToLimit(CaptureLine *line) {
    s32 length;
    s32 limit;
    s32 i;
    s32 j;
    s32 dropCount;
    s32 room;
    s32 shift;
    s32 source;
    if (line->mUnk_1000 < 0) {
        return;
    }
    length = FX_DivS32(line->mUnk_1008, line->mUnk_100c);
    limit = GetLineLengthLimit(line);
    room = limit - length;
    if (room >= 0) {
        if (line->mUnk_1000 < 127) {
            return;
        }
        s32 firstLength = line->mUnk_0400[0].mUnk_14;
        line->mUnk_1008 -= firstLength;
        line->mUnk_e2b4 += firstLength;
        FX_DivS32(line->mUnk_1008, line->mUnk_100c);
        for (i = 1; i <= line->mUnk_1000; i++) {
            line->mUnk_0400[i - 1].mUnk_00 = line->mUnk_0400[i].mUnk_00;
            line->mUnk_0400[i - 1].mUnk_02 = line->mUnk_0400[i].mUnk_02;
            *((Unk02003260W *) (&line->mUnk_0400[i - 1].mUnk_04)) = *((Unk02003260W *) (&line->mUnk_0400[i].mUnk_04));
            line->mUnk_0400[i - 1].mUnk_14 = line->mUnk_0400[i].mUnk_14;
        }

        line->mUnk_0400[0].mUnk_14 = 0;
        line->mUnk_55c0.x = (s16) line->mUnk_0400[0].mUnk_00 - 128 << 5;
        line->mUnk_55c0.y = (s16) line->mUnk_0400[0].mUnk_02 - 96 << 5;
        SetBillboardPosition(&line->mUnk_5888, &line->mUnk_55c0);
        line->mUnk_1000--;
    } else {
        dropCount = 0;
        while (room < 0) {
            dropCount++;
            s32 droppedLength = line->mUnk_0400[dropCount].mUnk_14;
            line->mUnk_1008 -= droppedLength;
            line->mUnk_e2b4 += droppedLength;
            room = limit - FX_DivS32(line->mUnk_1008, line->mUnk_100c);
        }

        shift = dropCount;
        shift -= 1;
        for (j = 1; j <= line->mUnk_1000 - shift; j++) {
            line->mUnk_0400[j - 1].mUnk_00 = line->mUnk_0400[j + shift].mUnk_00;
            line->mUnk_0400[j - 1].mUnk_02 = line->mUnk_0400[j + shift].mUnk_02;
            source = j;
            source += shift;
            *((Unk02003260W *) (&line->mUnk_0400[j - 1].mUnk_04)) =
                *((Unk02003260W *) (&line->mUnk_0400[source].mUnk_04));
            line->mUnk_0400[j - 1].mUnk_14 = line->mUnk_0400[j + shift].mUnk_14;
        }

        line->mUnk_0400[0].mUnk_14 = 0;
        line->mUnk_55c0.x = (s16) line->mUnk_0400[0].mUnk_00 - 128 << 5;
        line->mUnk_55c0.y = (s16) line->mUnk_0400[0].mUnk_02 - 96 << 5;
        SetBillboardPosition(&line->mUnk_5888, &line->mUnk_55c0);
        line->mUnk_1000 -= dropCount;
    }
}

// Stylus lifted: rolls each looped Pokemon against its capture percent.
void FinishLineCaptures(CaptureLine *line) {
    Pokemon *looped[10];
    s32 loopedCount = 0;
    s32 failed = 0;
    s32 i = 0;
    Pokemon *noCharacter = 0;
    Unk02003260A *clearedHandle = 0;
    s32 one = 1;
    s32 rollRange = 100;
    s32 neededCount;
    s32 success;
    s32 specialPending;
    s32 capturedCount;
    s32 order;
    s32 noSuccess = 0;
    s32 notHandled = 0;
    s32 noSpecial = 0;
    s32 failRoll = 255;
    Pokemon *other;
    Pokemon *character;
    s32 index;
    for (i = 0; i < 10; i++) {
        LineCharacter *entry = &line->mUnk_4cb8[i];
        if (IsCharacterHandleValid(entry) != 0) {
            if (IsCharacterHandleValid(entry) != 0) {
                character = (Pokemon *) entry->mCharacter.mCharacter;
            } else {
                character = noCharacter;
            }
            if ((character->mCharacterFlags & 0x10) && (character->mFlags & COLLISION_FLAG_ENABLED) &&
                character->mCaptureStarted == 0 && character->mCaptureOrder == 0 && character->mCaptureCount != 0 &&
                character->IsIgnoringHits() == 0) {
                looped[loopedCount] = character;
                loopedCount++;
                character->SetCaptureRoll(RandomBelow(&data_020f44bc->mUnk_04, rollRange));
                if (line->mUnk_4da8 != 0) {
                    if (character->IsCaptureRollWon() == 0) {
                        failed = one;
                    }
                }
                SetCharacterHandle(&entry->mCharacter, clearedHandle);
            } else {
                character->ResetCaptureCount();
            }
        }
    }
    if (line->mUnk_4da8 != 0) {
        neededCount = 0;
        other = data_020f44bc->mUnk_6f2c->vfunc_10()->mFirst;
        while (other != 0) {
            if ((other->mCharacterFlags & 0x10) && other->mKind == 2) {
                neededCount++;
            }
            other = other->mNext;
        }
        if (loopedCount < neededCount) {
            failed = 1;
        }
    }
    specialPending = line->mUnk_e1f8 == 14;
    capturedCount = 0;
    for (order = 0; order < loopedCount; order++) {
        success = noSuccess;
        character = looped[order];
        if (failed != 0) {
            character->SetCaptureRoll(failRoll);
        } else if (character->IsCaptureRollWon() != 0) {
            success = one;
            capturedCount++;
        }
        s32 handled = notHandled;
        if (success == 0 && specialPending != 0) {
            character->SetState93();
            specialPending = noSpecial;
            handled = one;
            AdvanceCaptureLineType(line);
        }
        if (handled == 0) {
            character->mCaptureOrder = order + 1;
            if (character->IsCaptureRollWon() != 0) {
                ShowCaptureOk(&line->mUnk_5b48, character);
            }
        }
    }
    if (failed == 0) {
        for (index = 0; index < loopedCount; index++) {
            character = looped[index];
            if (character->IsCaptureRollWon() != 0) {
                character->mUnk_72c = capturedCount;
                data_020f44bc->mUnk_6f2c->vfunc_50((Unk02003260A *) character, capturedCount);
            }
        }
    }
    if (line->mUnk_4dac < capturedCount) {
        line->mUnk_4dac = capturedCount;
    }
    if (capturedCount >= 2) {
        line->mUnk_4db0++;
    }
}
