#include "main/code_020a0a80.h"
#include "main/code_020a410c.h"
#include "main/code_020a5584.h"
#include "main/code_02007818.h"
#include "main/code_02047210.h"
#include "main/code_0209b0fc.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_0209af3c.h"
#include "main/code_02007bc4.h"
#include "main/code_02001afc.h"
#include "main/code_0201f8d4.h"
#include "main/code_020029a8.h"
#include "main/code_020b132c.h"
#include "main/code_0201f150.h"

#pragma thumb on

s32 ScriptThread::ScriptRemoveNpcMemberNoResult(s32) {
    s32 count;
    s32 npcId = mUnk_34[mStackTop--];
    s32 i;
    count = gGameData->mParties[mPartyIndex].mMemberCount;
    for (i = 0; i < count; i++) {
        Unk02003260A *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
        if (member != NULL && member->vfunc_08() == 2 && npcId == member->vfunc_10()) {
            RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], member);
            break;
        }
    }
    return 3;
}

s32 ScriptThread::ScriptHasPokemonMember(s32) {
    s32 count;
    BOOL found;
    s32 i;
    s32 species = mUnk_34[mStackTop--];
    count = gGameData->mParties[mPartyIndex].mMemberCount;
    found = FALSE;
    for (i = 0; i < count; i++) {
        Unk02003260A *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
        if (member != NULL && member->vfunc_08() == 4 && species == member->vfunc_10()) {
            found = TRUE;
            break;
        }
    }
    mUnk_34[++mStackTop] = found;
    return 3;
}

s32 ScriptThread::ScriptPlaceNpcAtMapPoint(s32) {
    s32 pointId = mUnk_34[mStackTop--];
    s32 stackIndex = mStackTop--;
    CharacterMgr *mgr = gCharacterMgr;
    Unk02003260A *npc = FindCharacter(mgr, FindKind2Character(mgr, mUnk_34[stackIndex]));
    Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
    npc->vfunc_128(&position);
    return 3;
}

s32 ScriptThread::ScriptPlacePlayerAtMapPoint(s32) {
    s32 pointId = mUnk_34[mStackTop--];
    Unk02003260A *player = GetMemberCharacter(&gGameData->mParties[0], 0);
    Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
    player->vfunc_128(&position);
    return 3;
}

s32 ScriptThread::ScriptHasNpcMember(s32) {
    s32 count;
    BOOL found;
    s32 i;
    s32 npcId = mUnk_34[mStackTop--];
    count = gGameData->mParties[mPartyIndex].mMemberCount;
    found = FALSE;
    for (i = 0; i < count; i++) {
        Unk02003260A *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
        if (member != NULL && member->vfunc_08() == 2 && npcId == member->vfunc_10()) {
            found = TRUE;
            break;
        }
    }
    mUnk_34[++mStackTop] = found;
    return 3;
}

s32 ScriptThread::ScriptPlayStreamSound(s32) {
    PlayStream(gStreamSound, mUnk_34[mStackTop--], 0);
    return 3;
}

s32 ScriptThread::ScriptSetCharacterScript(s32) {
    s32 scriptId = mUnk_34[mStackTop--];
    SetCharacterScript(gCharacterMgr, FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]), scriptId);
    return 3;
}

s32 ScriptThread::ScriptRemoveCharacterScript(s32) {
    RemoveCharacterScript(gCharacterMgr, FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]));
    return 3;
}

s32 ScriptThread::ScriptDeleteSpecies58Members(s32) {
    s32 i = 0;
    do {
        Unk02003260A *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
        if (member != NULL && member->vfunc_08() == 4 && member->vfunc_10() == 0x3a) {
            RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], member);
            if (member != NULL) {
                member->vfunc_04();
            }
        } else {
            i++;
        }
    } while (i < (s32) gGameData->mParties[mPartyIndex].mMemberCount);
    return 3;
}

s32 ScriptThread::ScriptStartApproachAction(s32) {
    s32 yakumonoId = mUnk_34[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
    CharacterMgr *mgr = gCharacterMgr;
    Unk02003260A *yakumono = FindCharacter(mgr, FindYakumono(mgr, yakumonoId));
    if (character != NULL) {
        character->vfunc_4c((s32) yakumono, 0);
        character->vfunc_58();
    }
    return 3;
}

s32 ScriptThread::ScriptWaitApproachAction(s32) {
    Unk02003260A *character = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character->vfunc_60() != 0) {
        return 3;
    }
    return 1;
}

s32 ScriptThread::ScriptWaitActionControl(s32) {
    Unk02003260A *character = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != NULL && character->vfunc_b0() == 0) {
        return 1;
    }
    return 3;
}

s32 ScriptThread::ScriptWalkCharacterToMapPoint(s32) {
    s32 pointId = mUnk_34[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != NULL) {
        Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
        SetWalkControl(gCharacterMgr, character, &position);
        character->mUnk_418 = character->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::ScriptRunCharacterToMapPoint(s32) {
    s32 pointId = mUnk_34[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != NULL) {
        Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
        SetRunControl(gCharacterMgr, character, &position);
        character->mUnk_418 = character->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::ScriptKeepPlayerTurnedToCharacter(s32) {
    s32 characterId = mUnk_34[mStackTop--];
    Unk02003260A *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    Unk02003260A *character = FindCharacter(gCharacterMgr, characterId);
    if (player != NULL && character != NULL) {
        SetKeepTurnedControl(gCharacterMgr, player, character, 0x6488);
        player->mUnk_418 = player->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::ScriptSetDirectionUnchecked(s32) {
    s32 direction = mUnk_34[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
    character->vfunc_134(GetEighthTurnHeading(direction));
    return 3;
}

s32 ScriptThread::ScriptStartShakePattern2(s32) {
    Map *map = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mUnk_2f8;
    if (map != NULL) {
        StartShakePattern2(&map->mUnk_1948);
    }
    return 3;
}

s32 ScriptThread::ScriptWaitScreenShake(s32) {
    Map *map = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mUnk_2f8;
    if (map != NULL) {
        ScreenShake *shake = &map->mUnk_1948;
        if (shake->mRandomShakeEnabled != 0 || shake->mPatternId != 0) {
            return 1;
        }
    }
    return 3;
}

s32 ScriptThread::ScriptWalkCharacterToPlayer(s32) {
    s32 characterId = mUnk_34[mStackTop--];
    Unk02003260A *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    Unk02003260A *character = FindCharacter(gCharacterMgr, characterId);
    if (player != NULL && character != NULL) {
        Vec3 position = *player->vfunc_130();
        SetWalkControl(gCharacterMgr, character, &position);
        character->mUnk_418 = character->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::ScriptDropValue(s32) {
    mStackTop--;
    return 3;
}

s32 ScriptThread::ScriptIsPartyMember(s32) {
    s32 stackIndex = mStackTop--;
    BOOL found = FALSE;
    Unk02003260A *character = FindCharacter(gCharacterMgr, mUnk_34[stackIndex]);
    if (character != NULL) {
        s32 count = gGameData->mParties[mPartyIndex].mMemberCount;
        s32 i;
        for (i = 0; i < count; i++) {
            if (GetMemberCharacter(&gGameData->mParties[mPartyIndex], i) == character) {
                found = TRUE;
                break;
            }
        }
    }
    mUnk_34[++mStackTop] = found;
    return 3;
}

s32 ScriptThread::ScriptRemovePartyMember(s32) {
    s32 count;
    s32 i;
    s32 characterId = mUnk_34[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, characterId);
    if (character != NULL) {
        count = gGameData->mParties[mPartyIndex].mMemberCount;
        for (i = 0; i < count; i++) {
            Unk02003260A *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
            if (member == character) {
                RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], member);
                break;
            }
        }
    }
    mUnk_34[++mStackTop] = characterId;
    return 3;
}

s32 ScriptThread::ScriptDeletePartyMember(s32) {
    s32 count;
    s32 i;
    Unk02003260A *character = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != NULL) {
        count = gGameData->mParties[mPartyIndex].mMemberCount;
        for (i = 0; i < count; i++) {
            Unk02003260A *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
            if (member == character) {
                RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], member);
                break;
            }
        }
        if (character != NULL) {
            character->vfunc_04();
        }
    }
    return 3;
}

s32 ScriptThread::ScriptSetCharacterHeadingToPoint(s32) {
    s32 pointId = mUnk_34[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != NULL) {
        Vec3 *positionPointer = character->vfunc_130();
        Vec3 position;
        position.x = positionPointer->x;
        position.y = positionPointer->y;
        position.z = positionPointer->z;
        Vec3 direction;
        direction = GetMapPointPosition(gScriptMgr, pointId);
        SubtractFromVec(&direction, &position);
        NormalizeVec(&direction);
        character->vfunc_134(FX_Atan2(-direction.x, -direction.z));
    }
    return 3;
}

s32 ScriptThread::ScriptDeletePokemonMembers(s32) {
    s32 i;
    for (i = gGameData->mParties[mPartyIndex].mMemberCount - 1; i > 0; i--) {
        Unk02003260A *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
        if (member != NULL && member->vfunc_08() == 4) {
            s32 species = member->vfunc_10();
            if (species != 0xbf && species != 0xc1) {
                RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], member);
                if (member != NULL) {
                    member->vfunc_04();
                }
            }
        }
    }
    return 3;
}

s32 ScriptThread::ScriptRequestCapture(s32) {
    s32 captureValue = mUnk_34[mStackTop--];
    s32 requestValue = mUnk_34[mStackTop--];
    s32 characterId = mUnk_34[mStackTop--];
    Unk02003260A *character = NULL;
    if (characterId != -1) {
        character = FindCharacter(gCharacterMgr, characterId);
    }
    if (character != NULL) {
        Map *map = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mUnk_2f8;
        UnkStruct_02053f40 *camera = data_020f18c8->vfunc_94(mPartyIndex);
        UnkStruct_020f18c8 *modeMgr = data_020f18c8;
        const Vec3 &lookAt = func_02053dd0(camera, map);
        UnkStruct_0201f3d0 request = modeMgr->vfunc_50(&lookAt, 0);
        request.mPartyIndex = mPartyIndex;
        request.mPokemonCount = 1;
        request.mPokemon.mUnk_00[0].mUnk_00 = character->vfunc_10();
        request.mPokemon.mUnk_00[0].mUnk_09 = 1;
        SetCharacterHandle(&request.mPokemon.mUnk_00[0].mUnk_0c, character);
        request.mPokemon.mUnk_00[0].mUnk_04 = character->vfunc_138();
        request.mPokemon.mUnk_00[0].mUnk_08 = (character->mUnk_418 & 0x1000000) != 0;
        if (requestValue != 0) {
            request.mUnk_02 = requestValue;
        }
        if (captureValue == -1) {
            captureValue = 0x91003;
        }
        request.mUnk_20 = captureValue;
        data_020f18c8->vfunc_53(&request);
    }
    return 3;
}

s32 ScriptThread::ScriptRequestPairCapture(s32) {
    s32 captureValue = mUnk_34[mStackTop--];
    s32 requestValue = mUnk_34[mStackTop--];
    s32 secondId = mUnk_34[mStackTop--];
    s32 firstId = mUnk_34[mStackTop--];
    Unk02003260A *first = NULL;
    Unk02003260A *second;
    if (firstId != -1) {
        first = FindCharacter(gCharacterMgr, firstId);
    }
    second = NULL;
    if (secondId != -1) {
        second = FindCharacter(gCharacterMgr, secondId);
    }
    if (first == NULL) {
        if (second == NULL) {
            return 3;
        }
        first = second;
        second = NULL;
    }
    Map *map = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mUnk_2f8;
    UnkStruct_02053f40 *camera = data_020f18c8->vfunc_94(mPartyIndex);
    UnkStruct_020f18c8 *modeMgr = data_020f18c8;
    const Vec3 &lookAt = func_02053dd0(camera, map);
    UnkStruct_0201f3d0 request = modeMgr->vfunc_50(&lookAt, 0);
    request.mPartyIndex = mPartyIndex;
    request.mPokemonCount = 1;
    request.mPokemon.mUnk_00[0].mUnk_00 = first->vfunc_10();
    request.mPokemon.mUnk_00[0].mUnk_09 = 1;
    SetCharacterHandle(&request.mPokemon.mUnk_00[0].mUnk_0c, first);
    request.mPokemon.mUnk_00[0].mUnk_04 = first->vfunc_138();
    request.mPokemon.mUnk_00[0].mUnk_08 = (first->mUnk_418 & 0x1000000) != 0;
    if (second != NULL) {
        request.mPokemonCount = 2;
        request.mPokemon.mUnk_00[1].mUnk_00 = second->vfunc_10();
        request.mPokemon.mUnk_00[1].mUnk_09 = 1;
        SetCharacterHandle(&request.mPokemon.mUnk_00[1].mUnk_0c, second);
        request.mPokemon.mUnk_00[1].mUnk_04 = second->vfunc_138();
        request.mPokemon.mUnk_00[1].mUnk_08 = (second->mUnk_418 & 0x1000000) != 0;
    }
    if (requestValue != 0) {
        request.mUnk_02 = requestValue;
    }
    if (captureValue == -1) {
        captureValue = 0x91003;
    }
    request.mUnk_20 = captureValue;
    data_020f18c8->vfunc_53(&request);
    return 3;
}

s32 ScriptThread::ScriptFindNearbyYakumono(s32) {
    s32 maxDistance = mUnk_34[mStackTop--];
    s32 pointId = mUnk_34[mStackTop--];
    s32 yakumonoId = mUnk_34[mStackTop--];
    Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
    mUnk_34[++mStackTop] = FindNearbyYakumono(gCharacterMgr, yakumonoId, &position, maxDistance);
    return 3;
}

s32 ScriptThread::ScriptGetPlayerMapId(s32) {
    Unk02003260A *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    s32 mapId = player->mUnk_2f8->mUnk_04;
    mUnk_34[++mStackTop] = mapId;
    return 3;
}

s32 ScriptThread::ScriptShowMapWeatherKiri3(s32) {
    s32 frames = mUnk_34[mStackTop--];
    Unk02003260A *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    SetMapWeatherKiri3(&player->mUnk_2f8->mUnk_0374, TRUE, frames);
    return 3;
}

s32 ScriptThread::ScriptHideMapWeatherKiri3(s32) {
    s32 frames = mUnk_34[mStackTop--];
    Unk02003260A *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    SetMapWeatherKiri3(&player->mUnk_2f8->mUnk_0374, FALSE, frames);
    return 3;
}

s32 ScriptThread::ScriptSetHelpDoneScriptByIndex(s32) {
    s32 scriptId = mUnk_34[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != NULL && character->vfunc_08() == 5) {
        character->vfunc_c0(scriptId);
    }
    return 3;
}

s32 ScriptThread::ScriptGetCharacterKind(s32) {
    Unk02003260A *character = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
    mUnk_34[++mStackTop] = character != NULL ? character->vfunc_08() : 0;
    return 3;
}

s32 ScriptThread::ScriptSpawnPokemonMember(s32) {
    PokemonMemberRecord spawnData;
    s32 species = mUnk_34[mStackTop--];
    Unk02003260A *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    spawnData.mSpecies = species;
    spawnData.mPokemonFlags = 0;
    spawnData.mPosition.mVec = *player->vfunc_130();
    spawnData.mSpawnMapId = 0;
    spawnData.mSpawnId = -1;
    spawnData.mUnk_2c = 0;
    spawnData.mKind = 1;
    spawnData.mPlayerIndex = mPartyIndex;
    spawnData.mUnk_2a = 0;
    Unk02003260A *pokemon = SpawnPartyCharacter(
        &gGameData->mParties[mPartyIndex], InsertPokemonMember(&gGameData->mParties[mPartyIndex], &spawnData, 0, -1),
        player->mUnk_2f8);
    func_02002e00(gCharacterMgr, pokemon);
    mUnk_34[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, pokemon);
    return 3;
}

s32 ScriptThread::ScriptSpawnNpc(s32) {
    s32 pointId = mUnk_34[mStackTop--];
    s32 npcId = mUnk_34[mStackTop--];
    Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
    s32 index = SpawnKind2Character(gCharacterMgr, npcId, &position);
    CharacterMgr *mgr = gCharacterMgr;
    func_02002e00(mgr, FindCharacter(mgr, index));
    mUnk_34[++mStackTop] = index;
    return 3;
}

s32 ScriptThread::ScriptCountPokemonMembers(s32) {
    s32 species = mUnk_34[mStackTop--];
    s32 count = gGameData->mParties[mPartyIndex].mMemberCount;
    s32 matches = 0;
    s32 i;
    for (i = 0; i < count; i++) {
        Unk02003260A *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
        if (member != NULL && member->vfunc_08() == 4 && species == member->vfunc_10()) {
            matches++;
        }
    }
    mUnk_34[++mStackTop] = matches;
    return 3;
}

s32 ScriptThread::ScriptSetCharacterTalkScript(s32) {
    s32 scriptId = mUnk_34[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != NULL) {
        character->mUnk_46c = scriptId;
    }
    return 3;
}

s32 ScriptThread::ScriptSpawnEffect(s32) {
    s32 duration = mUnk_34[mStackTop--];
    s32 pointId = mUnk_34[mStackTop--];
    s32 effectId = mUnk_34[mStackTop--];
    Unk02003260A *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (player != NULL) {
        Map *map = player->mUnk_2f8;
        if (map != NULL) {
            Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
            Unk0206a318C effect;
            SetEffectHandle(
                &effect, SpawnEffect(&map->mUnk_19b0, effectId, NULL, &position, NULL, NULL, (u16) duration, 0, 0, 6));
        }
    }
    return 3;
}

s32 ScriptThread::ScriptSpawnAnimLoopEffect(s32) {
    s32 loops = mUnk_34[mStackTop--];
    s32 pointId = mUnk_34[mStackTop--];
    s32 effectId = mUnk_34[mStackTop--];
    Unk02003260A *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (player != NULL) {
        Map *map = player->mUnk_2f8;
        if (map != NULL) {
            Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
            Unk0206a318C effect;
            SetEffectHandle(&effect, SpawnEffect(&map->mUnk_19b0, effectId, NULL, &position, NULL, NULL, (u16) loops, 0,
                                                 0, EFFECT_END_ANIM_LOOPS));
        }
    }
    return 3;
}

s32 ScriptThread::ScriptClearCharacterTalkScript(s32) {
    Unk02003260A *character = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != NULL) {
        character->mUnk_46c = 0;
    }
    return 3;
}

s32 ScriptThread::ScriptClearHelpDoneScriptByIndex(s32) {
    Unk02003260A *character = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != NULL && character->vfunc_08() == 5) {
        character->vfunc_c0(0);
    }
    return 3;
}

s32 ScriptThread::ScriptClearHelpDoneScript(s32) {
    s32 index = FindYakumono(gCharacterMgr, mUnk_34[mStackTop--]);
    if (index != -1) {
        Unk02003260A *yakumono = FindCharacter(gCharacterMgr, index);
        if (yakumono != NULL) {
            yakumono->vfunc_c0(0);
        }
    }
    return 3;
}

s32 ScriptThread::NopScriptCommandBB(s32) {
    return 3;
}

s32 ScriptThread::ScriptTurnToEachOther(s32) {
    s32 secondId = mUnk_34[mStackTop--];
    Unk02003260A *first = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
    Unk02003260A *second = FindCharacter(gCharacterMgr, secondId);
    if (first != NULL && second != NULL) {
        SetTurnToCharacterControl(gCharacterMgr, first, second, 0x6488);
        SetTurnToCharacterControl(gCharacterMgr, second, first, 0x6488);
        first->mUnk_418 = first->mUnk_418 | 2;
        second->mUnk_418 = second->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::ScriptWaitBothCharacterControls(s32) {
    s32 secondId = mUnk_34[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != NULL && character->vfunc_b0() == 0) {
        return 1;
    }
    character = FindCharacter(gCharacterMgr, secondId);
    if (character != NULL && character->vfunc_b0() == 0) {
        return 1;
    }
    return 3;
}

s32 ScriptThread::ScriptResetCameraToPlayer(s32) {
    s32 frames = mUnk_34[mStackTop--];
    data_020f18c8->vfunc_95(mPartyIndex, frames);
    return 3;
}

s32 ScriptThread::ScriptCameraToCharacter(s32) {
    s32 isFollowing = mUnk_34[mStackTop--];
    s32 frames = mUnk_34[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
    if (character != NULL) {
        UnkStruct_02053f40 *camera = data_020f18c8->vfunc_94(mPartyIndex);
        if (isFollowing != 0) {
            camera->func_02053a20(character, frames);
        } else {
            Vec3 position = *character->vfunc_130();
            camera->func_02053adc(&position, frames);
        }
    }
    return 3;
}

#pragma thumb off
