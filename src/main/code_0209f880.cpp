#include "main/code_0209f880.h"
#include "main/code_02002e00.h"
#include "main/code_02002e6c.h"
#include "main/code_020029a8.h"
#include "main/code_02003260.h"
#include "main/code_02007bc4.h"
#include "main/code_020148d4.h"
#include "main/code_02091280.h"
#include "main/code_0209b054.h"
#include "main/code_020346f0.h"
#include "main/code_020b132c.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_020147d4.h"
#include "main/code_0209af3c.h"
#include "code_020c1750.h"
#include "main/code_02001afc.h"
#include "main/code_02002708.h"

#pragma thumb on

s32 ScriptThread::ScriptProcessTargetCharacter(s32) {
    s32 operand;
    PokemonMemberRecord spawnData;
    Vec3 fromPosition;
    Vec3 toPosition;
    Vec3 position;
    Vec3 pointCopy;
    Vec3 pointPosition;
    s32 subCommand = mUnk_34[mStackTop--];
    operand = mUnk_34[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, operand);
    if (character == NULL) {
        mUnk_34[++mStackTop] = 0;
        return 3;
    }
    switch (subCommand) {
        case 1:
            if (mUnk_34[mStackTop--] != 0) {
                character->mUnk_418 |= 0x00080000;
            } else {
                character->mUnk_418 &= 0xfff7ffff;
            }
            mUnk_34[++mStackTop] = 0;
            break;
        case 2:
            mUnk_34[++mStackTop] = (character->mUnk_418 & 0x00080000) == 0 ? 1 : 0;
            break;
        case 3:
            if (character != NULL) {
                mUnk_34[++mStackTop] = 1;
                break;
            }
            mUnk_34[++mStackTop] = 0;
            break;
        case 4:
            GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->vfunc_bc(TRUE);
            mUnk_34[++mStackTop] = 0;
            break;
        case 5:
            GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->vfunc_bc(FALSE);
            mUnk_34[++mStackTop] = 0;
            break;
        case 6:
            character->vfunc_bc(TRUE);
            mUnk_34[++mStackTop] = 0;
            break;
        case 7:
            character->vfunc_bc(FALSE);
            mUnk_34[++mStackTop] = 0;
            break;
        case 8:
            func_02003d4c(character, FALSE);
            mUnk_34[++mStackTop] = 0;
            break;
        case 9:
            func_02003d4c(character, TRUE);
            mUnk_34[++mStackTop] = 0;
            break;
        case 10:
            character->mUnk_418 |= 0x00800000;
            mUnk_34[++mStackTop] = 0;
            break;
        case 11:
            if (character->vfunc_08() == 3) {
                UnkStruct_02007bc4 *leader = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
                spawnData.mSpecies = character->vfunc_10();
                spawnData.mPokemonFlags = 0;
                spawnData.mPosition.mVec = *character->vfunc_130();
                spawnData.mSpawnMapId = character->vfunc_2c();
                spawnData.mSpawnId = character->vfunc_28();
                spawnData.mUnk_2c = 0;
                spawnData.mKind = 1;
                spawnData.mPlayerIndex = mPartyIndex;
                spawnData.mUnk_2a = 0;
                s32 characterId = character->mUnk_478;
                if (character != NULL) {
                    character->vfunc_04();
                }
                character = SpawnPartyCharacter(
                    &gGameData->mParties[mPartyIndex],
                    InsertPokemonMember(&gGameData->mParties[mPartyIndex], &spawnData, characterId, -1),
                    leader->mUnk_2f8);
                func_02002e00(gCharacterMgr, character);
                mUnk_34[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, character);
                break;
            }
            AddPlayerCharacter(&gGameData->mParties[mPartyIndex], character, -1);
            mUnk_34[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, character);
            break;
        case 12:
            mUnk_34[++mStackTop] = character->vfunc_24();
            break;
        case 13:
            character->mUnk_418 |= 0x00010000;
            mUnk_34[++mStackTop] = 0;
            break;
        case 14:
            character->mUnk_418 &= 0xfffeffff;
            mUnk_34[++mStackTop] = 0;
            break;
        case 15:
            SetCharacterRemovable(&gGameData->mParties[mPartyIndex], character, TRUE);
            mUnk_34[++mStackTop] = 0;
            break;
        case 16:
            SetCharacterRemovable(&gGameData->mParties[mPartyIndex], character, FALSE);
            mUnk_34[++mStackTop] = 0;
            break;
        case 17: {
            Unk02003260A *other = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
            if (character != NULL && other != NULL) {
                fromPosition = *character->vfunc_130();
                toPosition = *other->vfunc_130();
                s32 distance = VEC_Distance(&fromPosition, &toPosition) >> 9;
                mUnk_34[++mStackTop] = distance;
                break;
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 18:
            if (mUnk_34[mStackTop--] != 0) {
                character->mUnk_418 &= 0xffdfffff;
            } else {
                character->mUnk_418 |= 0x00200000;
            }
            mUnk_34[++mStackTop] = 0;
            break;
        case 19:
            mUnk_34[++mStackTop] = func_02003e48(character);
            break;
        case 20:
            if (mUnk_34[mStackTop--] != 0) {
                character->mUnk_418 |= 0x00400000;
            } else {
                character->mUnk_418 &= 0xffbfffff;
            }
            mUnk_34[++mStackTop] = 0;
            break;
        case 21:
            mUnk_34[++mStackTop] = (character->mUnk_418 & 0x00400000) != 0 ? 1 : 0;
            break;
        case 22:
            StartYakumonoReactionByIndex((Yakumono *) character, 0, -1);
            func_02002e6c(gCharacterMgr, character);
            mUnk_34[++mStackTop] = 0;
            break;
        case 28:
            StartYakumonoReactionByIndex((Yakumono *) character, mUnk_34[mStackTop--], -1);
            func_02002e6c(gCharacterMgr, character);
            mUnk_34[++mStackTop] = 0;
            break;
        case 23:
            position = *character->vfunc_130();
            position.y = mUnk_34[mStackTop--] << 9;
            character->vfunc_128(&position);
            mUnk_34[++mStackTop] = 0;
            break;
        case 24:
            func_02002e6c(gCharacterMgr, character);
            if (character->vfunc_d4() != 0) {
                character->vfunc_d0();
            }
            character->vfunc_70();
            mUnk_34[++mStackTop] = 0;
            break;
        case 25:
            func_02002e6c(gCharacterMgr, character);
            if (character->vfunc_d4() != 0) {
                character->vfunc_d0();
            }
            character->vfunc_74();
            mUnk_34[++mStackTop] = 0;
            break;
        case 26:
            if (character->vfunc_78() == 0) {
                return 1;
            }
            mUnk_34[++mStackTop] = 1;
            break;
        case 27: {
            s32 removedCount = 0;
            s32 i = gGameData->mParties[mPartyIndex].mMemberCount - 1;
            for (; i > 0; i--) {
                UnkStruct_02007bc4 *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
                if (member != NULL && member->vfunc_08() == 4) {
                    s32 species = member->vfunc_10();
                    if (species != 0xbf && species != 0xc1 && species == operand) {
                        RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], member);
                        removedCount++;
                        if (member != NULL) {
                            member->vfunc_04();
                        }
                    }
                }
            }
            mUnk_34[++mStackTop] = removedCount;
            break;
        }
        case 29:
            if (character->vfunc_e8() == 1) {
                return 1;
            }
            mUnk_34[++mStackTop] = 0;
            break;
        case 30:
            StartYakumonoAnim((Yakumono *) character, mUnk_34[mStackTop--]);
            mUnk_34[++mStackTop] = 0;
            break;
        case 31:
            if (IsYakumonoAnimFinished((Yakumono *) character) == 1) {
                return 1;
            }
            mUnk_34[++mStackTop] = 0;
            break;
        case 32:
            pointPosition = GetMapPointPosition(gScriptMgr, mUnk_34[mStackTop--]);
            pointCopy = pointPosition;
            CopyVec(&position, &pointCopy);
            SetRunSpeedControl(gCharacterMgr, character, &position, mUnk_34[mStackTop--] << 16);
            character->mUnk_418 |= 2;
            mUnk_34[++mStackTop] = 0;
            break;
        case 33:
            data_020f18c8->vfunc_102(mUnk_34[mStackTop--] != 0 ? TRUE : FALSE);
            mUnk_34[++mStackTop] = 0;
            break;
        case 34:
            character->mUnk_4f4 = mUnk_34[mStackTop--] != 0 ? TRUE : FALSE;
            mUnk_34[++mStackTop] = 0;
            break;
    }
    return 3;
}

#pragma thumb off
