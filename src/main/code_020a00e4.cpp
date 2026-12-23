#include "main/code_020a00e4.h"
#include "types.h"
#include "main/code_0209b0fc.h"
#include "main/code_0209cb24.h"
#include "main/code_0209cfd4.h"
#include "main/code_02003260.h"
#include "main/code_02002e90.h"
#include "main/code_02002e00.h"
#include "main/code_020148d4.h"
#include "main/code_0206fd84.h"
#include "main/code_020b2bd4.h"
#include "main/code_020346f0.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_020147d4.h"
#include "main/code_02007bc4.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f150.h"
#include "main/code_02001afc.h"
#include "main/code_02002708.h"

// The player values the script commands read and set, by selector
#define SCRIPT_PLAYER_VALUE_HP 1
#define SCRIPT_PLAYER_VALUE_HP_MAX 2
#define SCRIPT_PLAYER_VALUE_HP_LOST 3
#define SCRIPT_PLAYER_VALUE_REVIVES 4
#define SCRIPT_PLAYER_VALUE_REVIVES_MAX 5
#define SCRIPT_PLAYER_VALUE_REVIVES_USED 6
// What a position is read from, by selector
#define SCRIPT_POSITION_CHARACTER 1
#define SCRIPT_POSITION_MAP_POINT 3
// The coordinate a script reads, by selector
#define SCRIPT_COORDINATE_X 100
#define SCRIPT_COORDINATE_Z 101
#define SCRIPT_COORDINATE_Y 102
#pragma thumb on

s32 ScriptThread::ScriptGetParam(s32) {
    s32 paramIndex = mStack[mStackTop--];
    mStack[++mStackTop] = GetScriptParam(mScriptMgr, paramIndex);
    return 3;
}

s32 ScriptThread::ScriptFreezeWithLimitsRestored(s32) {
    ((ModeMgr *) data_020f18c8)->func_0201e834(FALSE);
    data_020f18c8->vfunc_49(TRUE);
    return 3;
}

s32 ScriptThread::ScriptUnfreezeWithLimitsRaised(s32) {
    data_020f18c8->vfunc_49(FALSE);
    ((ModeMgr *) data_020f18c8)->func_0201e834(TRUE);
    data_020f18c8->vfunc_105(0);
    func_020a5320(mPartyIndex, TRUE);
    return 3;
}

s32 ScriptThread::ScriptPushMapPoint(s32) {
    s32 cellY = mStack[mStackTop--];
    s32 cellX = mStack[mStackTop--];
    mStack[++mStackTop] =
        PushMapPoint(gScriptMgr, cellX, cellY,
                     GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mUnk_2f8->mUnk_04, mStack[74]);
    return 3;
}

s32 ScriptThread::ScriptPushOffsetMapPoint(s32) {
    s32 offsetY = mStack[mStackTop--];
    s32 offsetX = mStack[mStackTop--];
    Vec3 base = GetMapPointPosition(gScriptMgr, mStack[mStackTop--]);
    mStack[++mStackTop] =
        PushMapPointAtPosition(gScriptMgr, base, offsetX, offsetY,
                               GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mUnk_2f8->mUnk_04, mStack[74]);
    return 3;
}

s32 ScriptThread::ScriptPushCharacterOffsetPoint(s32) {
    s32 offsetY = mStack[mStackTop--];
    s32 offsetX = mStack[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        Vec3 position = *character->vfunc_130();
        if (character->mUnk_2f8 != NULL) {
            mStack[++mStackTop] = PushMapPointAtPosition(gScriptMgr, position, offsetX, offsetY,
                                                         character->mUnk_2f8->mUnk_04, mStack[74]);
        } else {
            mStack[++mStackTop] = 0;
        }
    } else {
        mStack[++mStackTop] = 0;
    }
    return 3;
}

s32 ScriptThread::ScriptGetMapPointX(s32) {
    Vec3 point = GetMapPointPosition(gScriptMgr, mStack[mStackTop--]);
    Vec3 origin = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mUnk_2f8->mUnk_19ec;
    mStack[++mStackTop] = (point.x - origin.x) >> 9;
    return 3;
}

s32 ScriptThread::ScriptGetMapPointY(s32) {
    Vec3 point = GetMapPointPosition(gScriptMgr, mStack[mStackTop--]);
    Vec3 origin = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mUnk_2f8->mUnk_19ec;
    mStack[++mStackTop] = (point.y - origin.y) >> 9;
    return 3;
}

s32 ScriptThread::ScriptResetTrail(s32) {
    ResetTrail(&gGameData->mParties[mPartyIndex]);
    return 3;
}

s32 ScriptThread::ScriptGetPlayerHpOrRevives(s32) {
    s32 selector = mStack[mStackTop--];
    s32 value = 0;
    switch (selector) {
        case 0:
            break;
        case SCRIPT_PLAYER_VALUE_HP:
            value = (gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex])->mHp;
            break;
        case SCRIPT_PLAYER_VALUE_HP_MAX:
            value = (gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex])->mHpMax;
            break;
        case SCRIPT_PLAYER_VALUE_HP_LOST: {
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            value = record->mHpMax - record->mHp;
            break;
        }
        case SCRIPT_PLAYER_VALUE_REVIVES:
            value = (gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex])->mReviveCount;
            break;
        case SCRIPT_PLAYER_VALUE_REVIVES_MAX:
            value = (gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex])->mReviveMax;
            break;
        case SCRIPT_PLAYER_VALUE_REVIVES_USED: {
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            value = record->mReviveMax - record->mReviveCount;
            break;
        }
    }
    mStack[++mStackTop] = value;
    return 3;
}

s32 ScriptThread::ScriptSetPlayerHpOrRevives(s32) {
    s32 selector = mStack[mStackTop--];
    s32 value = mStack[mStackTop--];
    switch (selector) {
        case 0:
        case SCRIPT_PLAYER_VALUE_HP_MAX:
        case SCRIPT_PLAYER_VALUE_HP_LOST:
        case SCRIPT_PLAYER_VALUE_REVIVES_MAX:
            break;
        case SCRIPT_PLAYER_VALUE_HP: {
            if (value == -1) {
                GameData *game = gGameData;
                PlayerRecord *record = game->mPlayerRecords + game->mPlayerRecordIndices[mPartyIndex];
                SetHp(record, record->mHpMax);
            } else {
                GameData *game = gGameData;
                SetHp(game->mPlayerRecords + game->mPlayerRecordIndices[mPartyIndex], value);
            }
            GameData *game = gGameData;
            func_02070884(data_020f4724, (game->mPlayerRecords + game->mPlayerRecordIndices[mPartyIndex])->mHp);
            game = gGameData;
            func_02070878(data_020f4724, (game->mPlayerRecords + game->mPlayerRecordIndices[mPartyIndex])->mHpMax);
            break;
        }
        case SCRIPT_PLAYER_VALUE_REVIVES: {
            if (value == -1) {
                GameData *game = gGameData;
                PlayerRecord *record = game->mPlayerRecords + game->mPlayerRecordIndices[mPartyIndex];
                SetReviveCount(record, record->mReviveMax);
            } else {
                GameData *game = gGameData;
                SetReviveCount(game->mPlayerRecords + game->mPlayerRecordIndices[mPartyIndex], value);
            }
            break;
        }
    }
    return 3;
}

s32 ScriptThread::ScriptGetCharacterIdOrIndex(s32) {
    s32 value = mStack[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, value);
    if (character != NULL) {
        if (value < 0x5000) {
            s32 characterId = character->mUnk_478;
            mStack[++mStackTop] = characterId;
        } else {
            mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, character);
        }
    } else {
        mStack[++mStackTop] = 0;
    }
    return 3;
}

s32 ScriptThread::ScriptSetCharacterId(s32) {
    s32 characterId = mStack[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        character->mUnk_478 = characterId;
    }
    return 3;
}

s32 ScriptThread::ScriptRandomBelow(s32) {
    s32 limit = mStack[mStackTop--];
    mStack[++mStackTop] = RandomBelow(&gMapMgr->mUnk_04, limit);
    return 3;
}

s32 ScriptThread::ScriptSpawnPokemonWithId(s32) {
    s64 characterId = mStack[mStackTop--];
    s32 pointId = mStack[mStackTop--];
    s32 species = mStack[mStackTop--];
    Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
    s32 index = func_0200305c(gCharacterMgr, species, &position);
    Unk02003260A *character = FindCharacter(gCharacterMgr, index);
    if (character != NULL) {
        character->mUnk_478 = characterId;
        func_02002e00(gCharacterMgr, character);
    }
    mStack[++mStackTop] = index;
    return 3;
}

s32 ScriptThread::ScriptGetPartnerSpecies(s32) {
    GameData *game = gGameData;
    mStack[++mStackTop] = func_020194f4(game->mPlayerRecords + game->mPlayerRecordIndices[mPartyIndex]);
    return 3;
}

s32 ScriptThread::ScriptGetOwnerIndex(s32) {
    Unk02003260A *owner = IsCharacterHandleValid(&mOwner) ? mOwner.mCharacter : 0;
    if (owner != 0) {
        Unk02003260A *ownerAgain = IsCharacterHandleValid(&mOwner) ? mOwner.mCharacter : 0;
        mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, ownerAgain);
    } else {
        mStack[++mStackTop] = -1;
    }
    return 3;
}

s32 ScriptThread::ScriptFindCharacterIndex(s32) {
    s32 value = mStack[mStackTop--];
    Unk02003260A *character = value < 0x5000 ? 0 : FindCharacter(gCharacterMgr, value);
    if (character != NULL) {
        mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, character);
    } else {
        mStack[++mStackTop] = -1;
    }
    return 3;
}

s32 ScriptThread::ScriptGetCoordinate(s32) {
    s32 coordinate = mStack[mStackTop--];
    s32 targetId = mStack[mStackTop--];
    s32 source = mStack[mStackTop--];
    s32 x;
    s32 y;
    s32 z;
    switch (source) {
        case SCRIPT_POSITION_CHARACTER: {
            Unk02003260A *character = FindCharacter(gCharacterMgr, targetId);
            if (character != NULL) {
                Vec3 *position = character->vfunc_130();
                x = position->x;
                y = position->y;
                z = position->z;
            } else {
                mStack[++mStackTop] = 0;
                return 3;
            }
            break;
        }
        case SCRIPT_POSITION_MAP_POINT: {
            Vec3 point;
            point = GetMapPointPosition(gScriptMgr, targetId);
            x = point.x;
            y = point.y;
            z = point.z;
            break;
        }
        default:
            ++mStackTop;
            mStack[mStackTop] = 0;
            return 3;
    }
    if (coordinate == SCRIPT_COORDINATE_X) {
        mStack[++mStackTop] = x >> 9;
    } else if (coordinate == SCRIPT_COORDINATE_Z) {
        mStack[++mStackTop] = z >> 9;
    } else if (coordinate == SCRIPT_COORDINATE_Y) {
        mStack[++mStackTop] = y >> 9;
    } else {
        mStack[++mStackTop] = 0;
    }
    return 3;
}

#pragma thumb off
