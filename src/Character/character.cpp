#include "Character/outline_and_character_defaults.h"
#include "Character/character_mgr.h"
#include "Character/character_touch_default.h"
#include "Character/control_stubs_and_toon_table.h"
#include "Character/character_destructors.h"
#include "Character/character_forward_declaration_and_defaults.h"
#include "Input/tp_target_mgr.h"
#include "Sprite/billboard.h"
#include "Graphics/texture_vram.h"
#include "Graphics/palette_blend.h"
#include "Sprite/anim_player.h"
#include "Collision/cell_collision_and_radius.h"
#include "Character/move_controls_and_palette_anim.h"
#include "Collision/coll_common.h"
#include "Graphics/color_fade_class.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Character/character_script_remove.h"
#include "Character/control_remove.h"
#include "File/data_file_cache.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Map/map.h"
#include "Character/turning_and_obj_desc_load.h"
#include "Character/direction_anim_index.h"
#include "fixed_divide_and_square_root.h"
#include "Sprite/billboard_desc_texture.h"
#include "Sprite/billboard_load_descs.h"
#include "Pokemon/pokemon_data_file_ref.h"
#include "Character/character_obj_desc.h"
#include "Character/heading_way_anim_index.h"
#include "Character/character_move_input.h"
#include "fixed_arctangent.h"
#include "Collision/hit_area_find.h"
#include "Character/slow_condition_effect_hold.h"
#include "Effect/effect_handle.h"
#include "Effect/effect_emitter.h"
#include "Math/vector_arithmetic.h"
#include "Character/slow_condition_effect.h"
#include "Player/player_condition_flags.h"
#include "Character/condition4_effect_hold.h"
#include "Character/condition4_effect.h"
#include "Character/character_tint_and_velocity.h"
#include "Script/script_commands.h"
#include "fixed_vector_operations.h"
#include "Character/character_draw.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "Map/terrain_params_and_gene_lists.h"
#include "Math/hardware_divide.h"
#include "Script/script_threads.h"
#include "Character/character_update_and_draw.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Player/player_states_and_movement.h"
#include "Character/character_in_view.h"
#include "Player/player_hidden_by_state.h"
#include "Character/character_talk.h"
#include "Character/character_visibility.h"
#include "Map/map_screen_position.h"
#include "Message/text_printer.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Mode/mode_mgr_classes.h"
#include "Mission/mission_load_and_play_stats.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Map/spawn_slot.h"
#include "Yakumono/yakumono.h"
#include "Pokemon/pokemon_data.h"
#include "Player/player.h"
#include "Runtime/memory_clear.h"
#include "Runtime/array_runtime.h"
#include "Mission/mission_variables.h"
#include "Character/character_handle.h"
#include "Map/map_point_spawns.h"
#include "Pokemon/pokemon.h"
#include "Item/item.h"
#include "Character/control_remove_all.h"
#include "Character/control_set_wait.h"
#include "Character/control_set_wait_all_and_moves.h"
#include "Character/script_control_and_microphone.h"
#include "Math/vec3_clear.h"
#include "Character/script_control_create.h"
#include "Character/character_script_set.h"
#include "Script/map_point.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Graphics/vram_upload.h"
#include "Character/character_default_queries.h"
#include "Character/character_mgr_counted_declarations.h"

u16 gConditionTintPhase;
CharacterMgr *gCharacterMgr;
static u32 gNextCharacterSerial = 1;
// Not read anywhere.
static u32 gUnusedCharacterWord;

const OutlineColorPulse gOutlinePulseColors[5] = {
    {0x7fff, 0x001f, 60}, {0x7fff, 0x7fe0, 60}, {0x7fff, 0x027f, 30}, {0x7fff, 0x03e0, 60}, {0x280a, 0x7fff, 30},
};

const u16 gToonTable[32] = {
    0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff,
    0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff,
    0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff,
};

const u16 *GetToonTable() {
    return gToonTable;
}

inline Billboard::Billboard() {
    InitBillboard(this);
}

inline CharacterHandleKey::CharacterHandleKey() {
    mSerial = gNextCharacterSerial;
    gNextCharacterSerial++;
    if (gNextCharacterSerial == 0) {
        gNextCharacterSerial++;
    }
}

Character::Character(Map *map) : CollCommon(0, this), MapAccess(map), MapColl(0x1000) {
    mMgrNext = NULL;
    mMgrPrev = NULL;
    mCharacterHeading = 0;
    mCharacterSpeed = 0;
    mVelocityMax = 0x7fffffff;
    mVelocityMin = 0;
    mTurnPerFrame = 0;
    mSpeedScale = 0x1000;
    mBodyRadiusScale = 0x1000;
    mBodyRadius = 0x1000;
    mViewExtent = 0;
    mAnimWritten = 0;
    mFacing = 0;
    mAnimation = 0;
    mMoveInputX = 0;
    mMoveInputY = 0;
    mFacingMode = FACING_MODE_NONE;
    mOutlineOffset = 0x400;
    mColorOffset = 0;
    mVertexColor = 0x7fff;
    mTintColor = 0x7fff;
    mTintAlpha = 0;
    mUnk_414 = 0;
    mCharacterFlags = 0;
    mConditionFlags = 0;
    mMemberIndex = 0xff;
    mAlpha = 0x1e;
    ConstructColorFadeEx(&mConditionFade, 0, 0);
    ConstructColorFadeEx(&mDamageFlashFade, 0, 0);
    mEffectsHidden = 0;
    mCondition8Effect.mEmitter = NULL;
    mCondition8Effect.mSerial = 0;
    mCondition4Effect.mEmitter = NULL;
    mCondition4Effect.mSerial = 0;
    mDataFileRef = 0;
    mControl = NULL;
    mScriptControl = NULL;
    mTalkScriptId = 0;
    mTalkMessageId = 0;
    mScriptThread = NULL;
    mSpawnCharacterId = 0;
    AddActiveCharacter(gCharacterMgr, this);
    mPos.x = mPos.y = mPos.z = 0;
    mPrevPos.x = mPrevPos.y = mPrevPos.z = 0;
    mCollisionPos.x = mCollisionPos.y = mCollisionPos.z = 0;
    mBodyOffsetX = mBodyOffsetY = mBodyOffsetZ = 0;
    mCharacterVelocity.x = mCharacterVelocity.y = mCharacterVelocity.z = 0;
    mAddedVelocityX = mAddedVelocityY = mAddedVelocityZ = 0;
    mScale.x = 0x1000;
    mScale.y = 0x1000;
    mScale.z = 0x1000;
    mCharacterFlags = (CHARACTER_FLAG_ANIM_ADVANCES | CHARACTER_FLAG_ANIM_UPDATES | CHARACTER_FLAG_TURN_ENABLED);
    ClearPaletteAnim();
}

inline Billboard::~Billboard() {}

Character::~Character() {
    if (MapAccess::mAccessMap) {
        StopAllEffectsByOwner(&(MapAccess::mAccessMap)->mEffectMgr, this);
    }
    RemoveActionControl(gCharacterMgr, this);
    RemoveCharacterScript(gCharacterMgr, this);
    UnlinkCharacter(gCharacterMgr, this);
    AddFreeCharacter(gCharacterMgr, this);
    ReleaseDataFileRef((CachedDataFileRef *) &mDataFileRef);
}

BOOL Character::IsControlDone() {
    if (mControl != NULL) {
        return mControl->IsDone();
    }
    return TRUE;
}

void TurnCharacterTowardHeading(Character *character, s32 targetHeading) {
    s32 turnStep = character->mTurnPerFrame;
    s32 heading = character->mCharacterHeading;
    s32 difference = targetHeading - heading;
    if (difference > RADIANS_HALF_TURN) {
        difference -= FX_DivS32(difference + RADIANS_HALF_TURN, RADIANS_FULL_TURN) * RADIANS_FULL_TURN;
    } else if (difference < -RADIANS_HALF_TURN) {
        difference +=
            FX_DivS32((difference < 0 ? -difference : difference) + RADIANS_HALF_TURN, RADIANS_FULL_TURN) *
            RADIANS_FULL_TURN;
    }
    if ((difference < 0 ? -difference : difference) < turnStep) {
        heading = targetHeading;
    } else if ((difference < 0 ? -difference : difference) == RADIANS_HALF_TURN) {
        heading += turnStep;
    } else if (difference > 0) {
        heading += turnStep;
    } else if (difference < 0) {
        heading -= turnStep;
    }
    if (heading > RADIANS_HALF_TURN) {
        heading -= FX_DivS32(heading + RADIANS_HALF_TURN, RADIANS_FULL_TURN) * RADIANS_FULL_TURN;
    } else if (heading < -RADIANS_HALF_TURN) {
        heading +=
            FX_DivS32((heading < 0 ? -heading : heading) + RADIANS_HALF_TURN, RADIANS_FULL_TURN) * RADIANS_FULL_TURN;
    }
    character->mCharacterHeading = heading;
}

void SetCharacterTurnEnabled(Character *character, BOOL enabled) {
    if (enabled) {
        if ((character->mCharacterFlags & CHARACTER_FLAG_TURN_ENABLED) == 0) {
            character->mCharacterFlags |= CHARACTER_FLAG_TURN_ENABLED;
            SetCharacterAnim(
                character,
                GetDirectionAnimIndex(character->mFacing, character->mCharacterHeading, character->mFacingMode), FALSE);
        }
    } else {
        if ((character->mCharacterFlags & CHARACTER_FLAG_TURN_ENABLED) != 0) {
            character->mCharacterFlags &= ~CHARACTER_FLAG_TURN_ENABLED;
        }
    }
}

BOOL LoadObjDescEntries(CachedDataFileRef *fileRef, const char *fileName, const ObjDescName *entryNames, s32 count,
                        ObjDescEntry **entries) {
    s32 entryIndex;
    if (fileRef != NULL) {
        ReleaseDataFileRef(fileRef);
        fileRef = new (fileRef) CachedDataFileRef(fileName);
        if (fileRef != NULL) {
            for (entryIndex = 0; entryIndex < count; entryIndex++) {
                entries[entryIndex] = (ObjDescEntry *) FindDataFileRefEntry(fileRef, entryNames[entryIndex].mName);
            }
            return TRUE;
        }
    }
    return FALSE;
}

// Texture memory sized for the largest of the ObjDesc entries.
void AllocBillboardDescTexture(Billboard *billboard, ObjDescEntry **entries, s32 count, BOOL streamed) {
    u32 textureSize = 0;
    u32 paletteSize = 0;
    s32 entryIndex;
    if (streamed != FALSE) {
        for (entryIndex = 0; entryIndex < count; entryIndex++) {
            ObjDescEntry *entry = entries[entryIndex];
            if (entry != NULL) {
                u32 entryTextureSize = entry->mCells->mSize << 5;
                u32 entryPaletteSize = entry->mPalette->mSize;
                if (textureSize < entryTextureSize) {
                    textureSize = entryTextureSize;
                }
                if (paletteSize < entryPaletteSize) {
                    paletteSize = entryPaletteSize;
                }
            }
        }
        AllocTextureVram(GetBillboardTexture(*billboard), textureSize, paletteSize);
        billboard->mDrawFlags |= BILLBOARD_FLAG_STREAM_CHARS;
    } else {
        for (entryIndex = 0; entryIndex < count; entryIndex++) {
            ObjDescEntry *entry = entries[entryIndex];
            if (entry != NULL) {
                u32 entryTextureSize = entry->mTextures->mSize;
                u32 entryPaletteSize = entry->mPalette->mSize;
                if (textureSize < entryTextureSize) {
                    textureSize = entryTextureSize;
                }
                if (paletteSize < entryPaletteSize) {
                    paletteSize = entryPaletteSize;
                }
            }
        }
        AllocTextureVram(GetBillboardTexture(*billboard), textureSize, paletteSize);
    }
}

BOOL LoadBillboardObjDescs(CachedDataFileRef *fileRef, Billboard *billboard, const char *fileName,
                           const ObjDescName *entryNames, s32 count, ObjDescEntry **entries, u8 streamed) {
    if (LoadObjDescEntries(fileRef, fileName, entryNames, count, entries) != FALSE) {
        AllocBillboardDescTexture(billboard, entries, count, streamed);
        return TRUE;
    }
    return FALSE;
}

ObjDescEntry *Pokemon::FindPokemonDataFileRefEntry(const char *name) {
    CachedDataFileRef *file = (CachedDataFileRef *) &mDataFileRef;
    if (file->mFile != NULL) {
        return (ObjDescEntry *) FindDataFileRefEntry(file, name);
    }
    return NULL;
}

BOOL SetCharacterObjDesc(Character *character, s32 descIndex) {
    ObjDescEntry **descs = character->GetObjDescs();
    if (descs != NULL && descs[descIndex] != NULL) {
        SetBillboardDataAndRestart(*character, descs[descIndex]);
        character->mAnimation = descIndex;
        return TRUE;
    }
    return FALSE;
}

// Quarter sectors; a heading exactly on an axis takes one side by the previous index.
s32 GetFourWayAnimIndexFromPrev(u32 prevIndex, s32 heading) {
    if (heading == RADIANS_HALF_TURN || heading == -RADIANS_HALF_TURN) {
        if (prevIndex - 2 <= 1) {
            return 3;
        }
        return 0;
    }
    if (heading < -RADIANS_QUARTER_TURN) {
        return 3;
    }
    if (heading == -RADIANS_QUARTER_TURN) {
        if (prevIndex == 3 || prevIndex == 0) {
            return 3;
        }
        return 2;
    }
    if (heading < 0) {
        return 2;
    }
    if (heading == 0) {
        if (prevIndex - 2 <= 1) {
            return 2;
        }
        return 1;
    }
    if (heading < RADIANS_QUARTER_TURN) {
        return 1;
    }
    if (heading == RADIANS_QUARTER_TURN) {
        if (prevIndex - 1 <= 1) {
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 GetSixWayAnimIndex(s32 heading) {
    if (heading < -11259) {
        return 0;
    }
    if (heading < -8042) {
        return 5;
    }
    if (heading <= -RADIANS_EIGHTH_TURN) {
        return 4;
    }
    if (heading < RADIANS_EIGHTH_TURN) {
        return 3;
    }
    if (heading < 8042) {
        return 2;
    }
    if (heading < 11260) {
        return 1;
    }
    return 0;
}

s32 GetFourWayAnimIndex(s32 heading) {
    if (heading < -9651) {
        return 0;
    }
    if (heading <= -RADIANS_EIGHTH_TURN) {
        return 3;
    }
    if (heading < RADIANS_EIGHTH_TURN) {
        return 2;
    }
    if (heading <= 9651) {
        return 1;
    }
    return 0;
}

s32 GetEightWayAnimIndex(s32 heading) {
    return FX_DivS32(14476 - heading, RADIANS_EIGHTH_TURN) & 7;
}

// Anim index for a heading under the direction mode given.
s32 GetDirectionAnimIndex(u32 prevIndex, s32 heading, u32 directionMode) {
    s32 index = 0;
    switch (directionMode) {
        case FACING_MODE_EIGHT_WAY:
            index = GetEightWayAnimIndex(heading);
            break;
        case FACING_MODE_SIX_WAY:
            index = GetSixWayAnimIndex(heading);
            break;
        case FACING_MODE_FOUR_WAY:
            index = GetFourWayAnimIndex(heading);
            break;
        case FACING_MODE_FOUR_WAY_FROM_PREV:
            index = GetFourWayAnimIndexFromPrev(prevIndex, heading);
            break;
        case FACING_MODE_TWO_WAY:
            if (heading == 0 || heading == RADIANS_HALF_TURN || heading == -RADIANS_HALF_TURN) {
                if (prevIndex == 1) {
                    index = 1;
                } else {
                    index = 0;
                }
            } else if (heading <= 0) {
                index = 1;
            }
            break;
        case FACING_MODE_SINGLE:
            break;
    }
    return index;
}

s32 GetCharacterMoveX(Character *character) {
    return character->mMoveInputX;
}

s32 GetCharacterMoveY(Character *character) {
    return character->mMoveInputY;
}

// Short input vectors are doubled first to keep the angle precise.
s32 Character::GetMoveInputHeading() {
    s32 moveX = mMoveInputX;
    s32 moveY = mMoveInputY;
    s32 i;
    if (moveX != 0 && moveY != 0) {
        for (i = 0; i < 10 && (moveX < 0 ? -moveX : moveX) < 0x1000 && (moveY < 0 ? -moveY : moveY) < 0x1000; i++) {
            moveX <<= 1;
            moveY <<= 1;
        }
    }
    return FX_Atan2(-moveX, moveY);
}

// Turning it on checks only the hold flag; turning it off clears both flags and stops the effect.
void SetCondition8EffectHold(Character *character, BOOL enabled) {
    if (enabled) {
        if ((character->mConditionFlags & CONDITION_FLAG_CONDITION8_HOLD) == 0) {
            Vec3 offset;
            Vec3 position;
            Vec3 *characterPosition;
            EffectHandle effectHandle;
            character->mConditionFlags |= CONDITION_FLAG_CONDITION8_HOLD;
            character->mConditionFrames = 0;
            offset = character->GetEffectOffset();
            characterPosition = character->GetPosition();
            position = *characterPosition;
            AddToVec(&position, offset);
            SetEffectHandle(&effectHandle, SpawnEffect(&character->mAccessMap->mEffectMgr, 0x7d, character, &position,
                                                       0, 0, 0xffff, 0, 0, 6));
            character->mCondition8Effect.mEmitter = effectHandle.mEmitter;
            character->mCondition8Effect.mSerial = effectHandle.mSerial;
        }
    } else {
        character->mConditionFlags &= ~CONDITION_FLAGS_CONDITION8;
        if (IsEffectAlive(&character->mCondition8Effect) != FALSE) {
            StopEffect(&character->mCondition8Effect);
        }
    }
}

// Turning it on does nothing while either condition 8 flag is set; turning it off clears both flags.
void SetCondition8Effect(Character *character, BOOL enabled) {
    if (enabled) {
        if ((*(const u16 *) &character->mConditionFlags & CONDITION_FLAGS_CONDITION8) <= 0) {
            Vec3 offset;
            Vec3 position;
            Vec3 *characterPosition;
            EffectHandle effectHandle;
            character->mConditionFlags |= CONDITION_FLAG_CONDITION8_EFFECT;
            character->mConditionFrames = 0;
            offset = character->GetEffectOffset();
            characterPosition = character->GetPosition();
            position = *characterPosition;
            AddToVec(&position, offset);
            SetEffectHandle(&effectHandle, SpawnEffect(&character->mAccessMap->mEffectMgr, 0x7d, character, &position,
                                                       0, 0, 0xffff, 0, 0, 6));
            character->mCondition8Effect.mEmitter = effectHandle.mEmitter;
            character->mCondition8Effect.mSerial = effectHandle.mSerial;
        }
    } else {
        SetCondition8EffectHold(character, FALSE);
    }
}

void Player::SetConditionFlag20(BOOL enabled) {
    if (enabled) {
        if ((mConditionFlags & 0x20) == 0) {
            mConditionFlags |= 0x20;
        }
    } else {
        mConditionFlags &= ~0x30;
    }
}

void Player::SetConditionFlag80(BOOL enabled) {
    if (enabled) {
        if ((mConditionFlags & 0x80) == 0) {
            mConditionFlags |= 0x80;
        }
    } else {
        mConditionFlags &= ~0xc0;
    }
}

void SetCondition4EffectHold(Character *character, BOOL enabled) {
    if (enabled) {
        if ((character->mConditionFlags & CONDITION_FLAG_CONDITION4_HOLD) == 0) {
            character->mConditionFlags |= CONDITION_FLAG_CONDITION4_HOLD;
            character->mCondition4Frames = 0;
        }
    } else {
        character->mConditionFlags &= ~CONDITION_FLAGS_CONDITION4;
        if (IsEffectAlive(&character->mCondition4Effect) != FALSE) {
            StopEffect(&character->mCondition4Effect);
        }
    }
}

struct UnusedWord {
    u32 v;
    UnusedWord() {}
    ~UnusedWord() {}
};

void SetCondition4Effect(Character *character, BOOL enabled) {
    UnusedWord unused;
    if (enabled) {
        if ((*(const u16 *) &character->mConditionFlags & CONDITION_FLAGS_CONDITION4) <= 0) {
            character->mConditionFlags |= CONDITION_FLAG_CONDITION4_EFFECT;
            character->mCondition4Frames = 0;
        }
    } else {
        SetCondition4EffectHold(character, FALSE);
    }
}

void Character::SetDamageFlash(BOOL isOn) {
    if (isOn) {
        if ((mConditionFlags & CONDITION_FLAG_DAMAGE_FLASH) == 0) {
            mConditionFlags |= CONDITION_FLAG_DAMAGE_FLASH;
            mDamageFlashFrames = 0;
        }
    } else {
        mConditionFlags &= ~CONDITION_FLAG_DAMAGE_FLASH;
    }
}

// Rebuilds a character's tint each frame from the map and any flashes, and keeps condition effects.
void UpdateCharacterTintAndEffects(Character *character) {
    u16 frame;
    u16 elapsed;
    Vec3 offset;
    Vec3 pos;
    Vec3 emitOffset;
    Vec3 emitPos;
    EffectHandle handle;
    EffectHandle handle2;
    s32 cycleFrame;
    s32 color;
    s32 flags;
    u8 alpha;
    u8 isHidden;
    UpdateCharacterInView(character);
    character->mColorOffset = 0;
    character->mVertexColor = 0x7fff;
    if ((character->mCharacterFlags & CHARACTER_FLAG_MAP_TINT0_DISABLED) == 0) {
        color = GetMapTintColor0(&character->mAccessMap);
        character->mVertexColor = MultiplyColors(character->mVertexColor, color);
    }
    if ((character->mCharacterFlags & CHARACTER_FLAG_MAP_TINT3_DISABLED) == 0) {
        color = GetMapTintColor3(&character->mAccessMap);
        character->mVertexColor = MultiplyColors(character->mVertexColor, color);
    }
    character->mTintColor = 0;
    character->mTintAlpha = 0;
    alpha = 0;
    flags = character->mConditionFlags;
    // The tint pulses in a slow cycle: wait, fade in, hold, fade out.
    if ((flags & CONDITION_FLAG_CONDITION8_HOLD) != 0) {
        character->mConditionFrames++;
        character->mTintColor = 0x5014;
        frame = gConditionTintPhase;
        if (frame > 30) {
            elapsed = frame - 30;
            if (elapsed <= 60) {
                alpha = (elapsed * 30) / 60;
            } else {
                elapsed = frame - 90;
                if (elapsed <= 5) {
                    alpha = 30;
                } else {
                    elapsed = frame - 95;
                    if (elapsed <= 60) {
                        alpha = 30 - (elapsed * 30) / 60;
                    }
                }
            }
        }
        character->mTintAlpha = alpha;
    } else if ((flags & CONDITION_FLAG_CONDITION8_EFFECT) != 0) {
        // This condition blinks once, for two seconds, then turns into the pulsing one above.
        if (character->mConditionFrames == 120) {
            SetCondition8EffectHold(character, TRUE);
        } else {
            cycleFrame = character->mConditionFrames % 120;
            if (cycleFrame == 0) {
                StartColorFade(&character->mConditionFade, 0x5014, 31, 60);
            } else if (cycleFrame == 60) {
                StartColorFade(&character->mConditionFade, 0x5014, 0, 60);
            }
            AdvanceColorFade(&character->mConditionFade);
            character->mConditionFrames++;
            character->mTintColor = character->mConditionFade.mEndColor;
            character->mTintAlpha = character->mConditionFade.mAlpha;
        }
    }
    // A small effect is spawned at regular intervals while either lasts.
    if ((character->mConditionFlags & CONDITION_FLAGS_CONDITION8) > 0 && (character->mConditionFrames & 31) == 0 &&
        character->mEffectsHidden == 0) {
        offset = character->GetEffectOffset();
        pos = *character->GetPosition();
        AddToVec(&pos, offset);
        SetEffectHandle(&handle, SpawnEffect(&character->mAccessMap->mEffectMgr, 0x7d, character, &pos, NULL, NULL,
                                             0xffff, 0, 0, 6));
        character->mCondition8Effect.mEmitter = handle.mEmitter;
        character->mCondition8Effect.mSerial = handle.mSerial;
    }
    flags = character->mConditionFlags;
    if ((flags & CONDITION_FLAG_CONDITION4_HOLD) != 0) {
        character->mCondition4Frames++;
    } else if ((flags & CONDITION_FLAG_CONDITION4_EFFECT) != 0) {
        character->mCondition4Frames++;
        if (character->mCondition4Frames == 120) {
            SetCondition4EffectHold(character, TRUE);
        }
    }
    // The other pair of conditions keeps one effect alive that follows the character.
    if ((character->mConditionFlags & CONDITION_FLAGS_CONDITION4) > 0) {
        if (IsEffectAlive(&character->mCondition4Effect) == FALSE) {
            if (character->mEffectsHidden == 0) {
                emitOffset = character->GetEffectOffset();
                emitPos = *character->GetPosition();
                SetEffectHandle(&handle2, SpawnEffect(&character->mAccessMap->mEffectMgr, 0x7e, character, &emitPos,
                                                      NULL, &emitOffset, 0xffff, 0, 0, 6));
                character->mCondition4Effect.mEmitter = handle2.mEmitter;
                character->mCondition4Effect.mSerial = handle2.mSerial;
            }
        } else {
            SetEffectOffset(&character->mCondition4Effect, character->GetEffectOffset());
        }
    }
    // A short run of flashes after damage.
    if ((character->mConditionFlags & CONDITION_FLAG_DAMAGE_FLASH) != 0) {
        if (character->mDamageFlashFrames == 0x20) {
            character->SetDamageFlash(FALSE);
        } else {
            cycleFrame = character->mDamageFlashFrames % 16;
            if (cycleFrame == 0) {
                StartColorFade(&character->mDamageFlashFade, 31, 31, 8);
            } else if (cycleFrame == 8) {
                StartColorFade(&character->mDamageFlashFade, 31, 0, 8);
            }
            AdvanceColorFade(&character->mDamageFlashFade);
            character->mDamageFlashFrames++;
            character->mTintColor = character->mDamageFlashFade.mEndColor;
            character->mTintAlpha = character->mDamageFlashFade.mAlpha;
        }
    }
    if (character->mEffectsHidden != ((character->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0)) {
        character->mEffectsHidden = (character->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0;
        isHidden = character->mEffectsHidden;
        SetEffectHidden(&character->mCondition8Effect, isHidden);
        SetEffectHidden(&character->mCondition4Effect, isHidden);
    }
}

// Sets this frame's velocity from whatever steers the character, within its speed limits.
void Character::UpdateVelocity() {
    s32 speed;
    s32 value;
    s32 heading;
    mCharacterVelocity.x = mCharacterVelocity.y = mCharacterVelocity.z = 0;
    // A control object comes first; a script steers only a character outside the party.
    if (*(s32 *) &mControl != 0) {
        mControl->UpdateControl(this);
        mMoveInputX = mControl->GetMoveX();
        mMoveInputY = mControl->GetMoveY();
    } else if (GetMemberIndex() == 0xff && (*(s32 *) &mScriptThread != 0 || mScriptControl != NULL)) {
        if (mScriptThread != NULL) {
            SetThreadOwnerAndExec(mScriptThread, this);
            mMoveInputX = mScriptThread->mMoveInputX;
            mMoveInputY = mScriptThread->mMoveInputY;
        } else if (mScriptControl != NULL) {
            mScriptControl->UpdateControl(this);
            mMoveInputX = mScriptControl->GetMoveX();
            mMoveInputY = mScriptControl->GetMoveY();
        } else {
            mMoveInputX = mMoveInputY = 0;
        }
    } else {
        UpdateMoveInput();
    }
    if (mMoveInputX != 0 || mMoveInputY != 0) {
        if ((mCharacterFlags & CHARACTER_FLAG_TURN_ENABLED) != 0) {
            TurnCharacterTowardHeading(this, GetMoveInputHeading());
        }
        speed = MUL_FIXED12_ROUNDED(mCharacterSpeed, mSpeedScale);
        heading = mCharacterHeading;
        value = LookupSin(heading);
        mCharacterVelocity.x = -(value * speed) >> 12;
        mCharacterVelocity.y = 0;
        speed = MUL_FIXED12_ROUNDED(mCharacterSpeed, mSpeedScale);
        value = LookupCos(mCharacterHeading);
        mCharacterVelocity.z = -(value * speed) >> 12;
    }
    value = VEC_Mag(&mCharacterVelocity);
    if (value > mVelocityMax) {
        VEC_Normalize(&mCharacterVelocity, &mCharacterVelocity);
        mCharacterVelocity.x = MUL_FIXED12_ROUNDED(mCharacterVelocity.x, mVelocityMax);
        mCharacterVelocity.y = MUL_FIXED12_ROUNDED(mCharacterVelocity.y, mVelocityMax);
        mCharacterVelocity.z = MUL_FIXED12_ROUNDED(mCharacterVelocity.z, mVelocityMax);
    } else if (value < mVelocityMin) {
        mCharacterVelocity.x = mCharacterVelocity.y = mCharacterVelocity.z = 0;
    }
    mAnimWritten = 0;
}

void Character::UpdateCollisionPosition() {
    mCollisionPos.x = mPos.x + mBodyOffsetX;
    mCollisionPos.y = mPos.y + mBodyOffsetY;
    mCollisionPos.z = mPos.z + mBodyOffsetZ;
}

void Character::UpdateMovement() {
    mPrevPos.x = mPos.x;
    mPrevPos.y = mPos.y;
    mPrevPos.z = mPos.z;
    mCharacterVelocity.x += mAddedVelocityX;
    mCharacterVelocity.y += mAddedVelocityY;
    mCharacterVelocity.z += mAddedVelocityZ;
    mAddedVelocityZ = 0;
    mAddedVelocityY = mAddedVelocityZ;
    mAddedVelocityX = mAddedVelocityY;
    mPos.x += mCharacterVelocity.x;
    mPos.y += mCharacterVelocity.y;
    mPos.z += mCharacterVelocity.z;
}

void Character::UpdateAnim() {
    Billboard *billboard;
    s32 animIndex;
    u32 prevAnimIndex;
    if ((mCharacterFlags & CHARACTER_FLAG_ANIM_ADVANCES) != 0) {
        if (GetCharacterKind() != CHARACTER_KIND_FIELD_POKEMON && GetCharacterKind() != CHARACTER_KIND_FOLLOWER &&
            mAnimWritten == 0) {
            prevAnimIndex = mFacing;
            animIndex = GetDirectionAnimIndex(prevAnimIndex, GetHeading(), mFacingMode);
            if (animIndex != mFacing) {
                SetCharacterAnim(this, animIndex, FALSE);
            }
        }
        billboard = &(Billboard &) *this;
        AdvanceBillboardAnim(billboard);
        AdvancePaletteAnim(this);
    }
}

void Character::UpdateBillboardPosition() {
    SetBillboardPosition(*this, mPos);
}

void Character::DrawCharacter() {
    if ((mCharacterFlags & CHARACTER_FLAGS_HIDDEN) == 0) {
        SetZSortPolygonAttr(*this, 0, 0, 3, 0, mAlpha, 0);
        SetBillboardColor(*this, 0x7fff);
        DrawOrAddZSort(*this, GetPosition()->z, 3);
    }
}

s32 GetCharacterOutlinePalette(Character *character) {
    u32 flags = character->mCharacterFlags;
    s32 kind;
    if ((flags & CHARACTER_FLAG_ORANGE_OUTLINE) != 0) {
        return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[2]);
    }
    if ((flags & CHARACTER_FLAG_GREEN_OUTLINE) != 0) {
        return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[3]);
    }
    if ((flags & CHARACTER_FLAG_KIND_OUTLINE) != 0) {
        kind = character->GetShownKind();
        if (kind == CHARACTER_KIND_FOLLOWER || kind == CHARACTER_KIND_OTHER) {
            return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[1]);
        }
        if (kind == CHARACTER_KIND_YAKUMONO) {
            return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[3]);
        }
        if (kind == CHARACTER_KIND_ITEM) {
            return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[3]);
        }
        if (kind == CHARACTER_KIND_NPC) {
            return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[3]);
        }
        if ((character->mCharacterFlags & 0x80000) != 0) {
            return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[3]);
        }
        return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[0]);
    }
    if ((flags & CHARACTER_FLAG_CYAN_OUTLINE) != 0) {
        return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[1]);
    }
    if ((flags & CHARACTER_FLAG_PURPLE_OUTLINE) != 0) {
        return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[4]);
    }
    return 0;
}

// A radius of 0 or less means a default extent; without a map every point counts as in view.
BOOL Character::IsPointInView(Vec3 *position, s32 radius) {
    if (MapAccess::mAccessMap != 0) {
        Vec3 center = *position;
        Vec3 maxCorner;
        Vec3 minCorner;
        if (radius > 0) {
            maxCorner.x = center.x + radius;
            maxCorner.y = center.y;
            maxCorner.z = center.z + radius;
            minCorner.x = center.x - radius;
            minCorner.y = center.y;
            minCorner.z = center.z - radius;
        } else {
            maxCorner.x = center.x + 0x3000;
            maxCorner.y = center.y;
            maxCorner.z = center.z + 0x3000;
            minCorner.x = center.x - 0x3000;
            minCorner.y = center.y;
            minCorner.z = center.z - 0x3000;
        }
        if (IsSpanInMapView(MapAccess::mAccessMap, &maxCorner, &minCorner) == FALSE) {
            return FALSE;
        }
    }
    return TRUE;
}

BOOL Character::IsInView() {
    if ((mCharacterFlags & CHARACTER_FLAG_OUT_OF_VIEW) == 0) {
        return TRUE;
    }
    return FALSE;
}

void UpdateCharacterInView(Character *character) {
    if (character->IsPointInView(character->GetPosition(), character->mViewExtent) != FALSE) {
        character->mCharacterFlags &= ~CHARACTER_FLAG_OUT_OF_VIEW;
    } else {
        character->mCharacterFlags |= CHARACTER_FLAG_OUT_OF_VIEW;
    }
}

// When outlined, draws four more copies offset to each side in the outline palette.
void Character::Draw() {
    u16 color;
    Vec3 *positionPtr;
    Billboard::Draw();
    if ((mCharacterFlags & CHARACTER_FLAGS_OUTLINES) != 0) {
        s32 outlinePalette = GetCharacterOutlinePalette(this);
        if (outlinePalette != 0) {
            mPaletteOverride = outlinePalette;
            positionPtr = &mBillboardPos;
            Vec3 position = *positionPtr;
            Vec3 offsetPosition = position;
            color = GetBillboardColor(*this);
            SetBillboardColor(*this, 0x7fff);
            mOutlineOffset = gCharacterMgr->mOutlineOffset;
            offsetPosition.x = offsetPosition.x + mOutlineOffset;
            SetBillboardPosition(*this, offsetPosition);
            Billboard::Draw();
            offsetPosition.x = position.x;
            offsetPosition.y = position.y;
            offsetPosition.z = position.z;
            offsetPosition.y = offsetPosition.y + mOutlineOffset;
            SetBillboardPosition(*this, offsetPosition);
            Billboard::Draw();
            offsetPosition.x = position.x;
            offsetPosition.y = position.y;
            offsetPosition.z = position.z;
            offsetPosition.x = offsetPosition.x - mOutlineOffset;
            SetBillboardPosition(*this, offsetPosition);
            Billboard::Draw();
            offsetPosition.x = position.x;
            offsetPosition.y = position.y;
            offsetPosition.z = position.z;
            offsetPosition.y = offsetPosition.y - mOutlineOffset;
            SetBillboardPosition(*this, offsetPosition);
            Billboard::Draw();
            SetBillboardColor(*this, color);
            mPaletteOverride = 0;
            SetBillboardPosition(*this, position);
        }
    }
}

void RefreshCharacterTouchable(Character *character) {
    if ((character->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0) {
        character->TPTarget::mTouchFlags &= ~TOUCH_TARGET_FLAG_TOUCHABLE;
    } else {
        character->TPTarget::mTouchFlags |= TOUCH_TARGET_FLAG_TOUCHABLE;
    }
}

void Player::SetHiddenByState(s32 hidden) {
    if (hidden != 0) {
        mCharacterFlags |= CHARACTER_FLAG_HIDDEN_BY_STATE;
    } else {
        mCharacterFlags &= ~CHARACTER_FLAG_HIDDEN_BY_STATE;
    }
    RefreshCharacterTouchable(this);
}

void SetCharacterScriptHidden(Character *character, s32 hidden) {
    s32 wasHidden;
    if ((character->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0) {
        wasHidden = 1;
    } else {
        wasHidden = 0;
    }
    if (hidden != 0) {
        character->mCharacterFlags |= CHARACTER_FLAG_SCRIPT_HIDDEN;
    } else {
        character->mCharacterFlags &= ~CHARACTER_FLAG_SCRIPT_HIDDEN;
    }
    if (character->GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON ||
        character->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
        s32 isHidden;
        if ((character->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0) {
            isHidden = 1;
        } else {
            isHidden = 0;
        }
        if (wasHidden != isHidden) {
            if (hidden != 0) {
                if (character->IsHiddenOutOfPlay() == FALSE) {
                    character->EnterOutOfPlayState();
                }
            } else {
                if (character->IsHiddenOutOfPlay() != FALSE) {
                    character->LeaveOutOfPlayState();
                }
            }
        }
    }
    RefreshCharacterTouchable(character);
}

void SetCharacterHidden(Character *character, s32 hidden) {
    if (hidden != 0) {
        character->mCharacterFlags |= CHARACTER_FLAG_HIDDEN;
    } else {
        character->mCharacterFlags &= ~CHARACTER_FLAG_HIDDEN;
    }
    RefreshCharacterTouchable(character);
}

static inline ScreenPoint GetTPTargetScreenPosition(Character *character) {
    ScreenPoint position;
    position.mX = character->TPTarget::mScreenX;
    position.mY = character->TPTarget::mScreenY;
    return position;
}

BOOL IsCharacterOnScreen(Character *character) {
    ScreenPoint position;
    s32 extent;
    s32 top;
    s32 bottom;
    s32 left;
    s32 right;
    if ((character->mCharacterFlags & CHARACTER_FLAG_ALWAYS_ON_SCREEN) != 0) {
        return TRUE;
    }
    if ((character->TPTarget::mTouchFlags & TOUCH_TARGET_FLAG_LISTED) > 0) {
        position = GetTPTargetScreenPosition(character);
    } else {
        position = GetMapScreenPosition(&character->MapAccess::mAccessMap, character->GetPosition());
    }
    if (character->TPTarget::mTouchShape == TOUCH_SHAPE_ROUND) {
        extent = character->TPTarget::mTouchExtent;
        top = position.mY - extent;
        bottom = position.mY + extent;
        left = position.mX - extent;
        right = position.mX + extent;
    } else if (character->TPTarget::mTouchShape == TOUCH_SHAPE_RECT) {
        extent = character->TPTarget::mTouchExtentY;
        top = position.mY - extent;
        bottom = position.mY + extent;
        extent = character->TPTarget::mTouchExtentX;
        left = position.mX - extent;
        right = position.mX + extent;
    } else {
        return FALSE;
    }
    if (bottom > 24 && top < 176 && right > 8 && left < 248) {
        return TRUE;
    }
    return FALSE;
}

BOOL Character::TryTouch(s32 playerIndex, s32 mode) {
    return FALSE;
}

BOOL Pokemon::IsHiddenOutOfPlay() {
    if ((mPokemonFlags & POKEMON_FLAG_HIDDEN_OUT_OF_PLAY) != 0) {
        return TRUE;
    }
    return FALSE;
}

void ModeBase::QueueScript(s32 playerIndex, s32 script, Character *owner, u8 lowPriority) {}

void ModeMgr::QueueScript(s32 playerIndex, s32 script, Character *owner, u8 lowPriority) {
    if (mCurrentMode != NULL) {
        mCurrentMode->QueueScript(playerIndex, script, owner, lowPriority);
    }
}

BOOL ModeBase::StartTalk(s32 playerIndex, s32 messageId, Character *character) {
    return FALSE;
}

BOOL ModeMgr::StartTalk(s32 playerIndex, s32 messageId, Character *character) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->StartTalk(playerIndex, messageId, character);
    }
    return FALSE;
}

// Starts the first talk or script this character has for a player; FALSE when blocked or there is none.
BOOL Character::TryStartTalkOrScript(s32 playerIndex) {
    s32 scriptId;
    s32 talkScriptId;
    Map *map;
    MapSpawnMgr *spawns;
    s32 mapScript;
    if ((mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0 ||
        ((GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON || GetCharacterKind() == CHARACTER_KIND_FOLLOWER) &&
         IsHiddenOutOfPlay() != FALSE)) {
        return FALSE;
    }
    // Only the first found runs: own script, queued mission script, own message, then the others.
    if (mTalkScriptId != 0) {
        gModeMgr->QueueScript(playerIndex, mTalkScriptId, this, 1);
        return TRUE;
    }
    if (gMissionState != NULL) {
        scriptId = FindYakuQueuedScriptId(gMissionData, this);
        if (scriptId != 0) {
            gModeMgr->QueueScript(playerIndex, scriptId, this, 1);
            return TRUE;
        }
    }
    if (mTalkMessageId != 0) {
        gModeMgr->StartTalk(playerIndex, mTalkMessageId, this);
        return TRUE;
    }
    if (gMissionState != NULL) {
        scriptId = FindYakuMessageId(gMissionData, this);
        if (scriptId != 0) {
            gModeMgr->StartTalk(playerIndex, scriptId, this);
            return TRUE;
        }
    }
    map = MapAccess::mAccessMap;
    if (map != NULL) {
        spawns = map->mSpawnMgr;
        if (spawns != NULL) {
            scriptId = GetCharacterTalkScriptId(spawns, this);
            talkScriptId = GetCharacterTalkMessageId(spawns, this);
            if (scriptId != 0) {
                gModeMgr->QueueScript(playerIndex, scriptId, this, 1);
                return TRUE;
            }
            if (talkScriptId != 0) {
                gModeMgr->StartTalk(playerIndex, talkScriptId, this);
                return TRUE;
            }
        }
        mapScript = FindMapYakumonoMessage(map, this);
        if (mapScript != 0) {
            gModeMgr->StartTalk(playerIndex, mapScript, this);
            return TRUE;
        }
    }
    return FALSE;
}

BOOL IsCharacterShownOnMap(Character *character) {
    if (gMissionState != NULL) {
        if (GetVariable(gMissionState, 0x1000d6) == 1) {
            return FALSE;
        }
    }
    if ((character->mCharacterFlags & CHARACTER_FLAG_NOT_SHOWN_ON_MAP) == 0) {
        return TRUE;
    }
    return FALSE;
}

s32 Character::GetMapIconKind() {
    u32 flags;
    if (IsCharacterShownOnMap(this) != FALSE) {
        if ((mCharacterFlags & CHARACTER_FLAG_MAP_ICON7) != 0) {
            return 7;
        }
        if (HasMapIcon() != FALSE) {
            flags = mCharacterFlags;
            if ((flags & CHARACTER_FLAG_MAP_ICON2) != 0) {
                return 2;
            }
            if ((flags & CHARACTER_FLAG_MAP_ICON4) != 0) {
                return 4;
            }
            if ((flags & CHARACTER_FLAG_MAP_ICON3) != 0) {
                return 3;
            }
            if ((flags & CHARACTER_FLAG_MAP_ICON5) != 0) {
                return 5;
            }
            if (GetCharacterKind() == CHARACTER_KIND_PLAYER) {
                return 1;
            }
            if (GetCharacterKind() == CHARACTER_KIND_NPC) {
                return 2;
            }
            if (GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
                return 4;
            }
            if (GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON) {
                return 3;
            }
            if (GetCharacterKind() == CHARACTER_KIND_YAKUMONO) {
                return 5;
            }
        }
    }
    return 0;
}

void SetCharacterAnimPaused(Character *character, s32 paused) {
    if (paused != 0) {
        character->mCharacterFlags &= ~CHARACTER_FLAG_ANIM_ADVANCES;
    } else {
        character->mCharacterFlags |= CHARACTER_FLAG_ANIM_ADVANCES;
    }
}

s32 SetCharacterAnim(Character *character, u32 facing, s32 force) {
    if ((character->mCharacterFlags & CHARACTER_FLAG_ANIM_UPDATES) != 0 || force != 0) {
        SetAnim(&character->mAnim, character->mData, facing);
        character->mFacing = facing;
        character->mAnimWritten = 1;
    }
    return 1;
}

s32 GetCharacterControlScriptId(Character *character) {
    if (character->mScriptControl != NULL) {
        return character->mScriptControl->GetScriptControlId();
    }
    return 0;
}

// Each character slot is built and deleted at once: the destructor is what puts it on the free list.
CharacterMgr::CharacterMgr(u32 characterCount)
    : mCharacterCount(characterCount), mUsedHead(0), mFreeHead(0), mUnk_24(0), mUnk_28(-1) {
    u32 i;
    u32 j;
    Player *characters;
    s32 k;
    Map *map;

    gCharacterMgr = this;
    mCharacters = (Player *) AllocBlock(mCharacterCount * 0x920);
    characters = mCharacters;
    map = NULL;
    class CharacterClear : public Character {
    public:
        CharacterClear(Map *map) : Character(map) {}
        virtual ObjDescEntry **GetObjDescs() {
            return NULL;
        }
    };
    for (i = 0; i < mCharacterCount; i++) {
        CharacterClear *character = new (characters + i) CharacterClear(map);
        delete character;
    }
    mCharacterHandles = new ClearedCharacterHandle[mCharacterCount];
    mIdCacheHandles = new ClearedCharacterHandle[8];
    mIdCacheIndex = 0;
    mControls = (ControlSlot *) AllocBlock(mCharacterCount * 0x74);
    ControlSlot *controls = mControls;
    class ControlClear : public Control {
    public:
        static void operator delete(void *block) {}
        virtual void UpdateControl(Character *owner) {}
        virtual s32 GetMoveX() {
            return 0;
        }
        virtual s32 GetMoveY() {
            return 0;
        }
    };
    for (j = 0; j < mCharacterCount; j++) {
        ControlClear *control = new (controls + j) ControlClear;
        delete control;
    }
    for (k = 0; k < 5; k++) {
        SetColorFadeValue(&mOutlineFades[k], gOutlinePulseColors[k].mFirstColor, 31);
    }
}

CharacterMgr::~CharacterMgr() {
    gCharacterMgr = NULL;
    FreeBlock(mCharacters);
    FreeBlock(mIdCacheHandles);
    FreeBlock(mCharacterHandles);
    FreeBlock(mControls);
}

void AddActiveCharacter(CharacterMgr *mgr, Character *character) {
    character->mMgrPrev = NULL;
    if (mgr->mUsedHead == NULL) {
        character->mMgrNext = NULL;
    } else {
        character->mMgrNext = mgr->mUsedHead;
        mgr->mUsedHead->mMgrPrev = character;
    }
    mgr->mUsedHead = character;
}

void AddFreeCharacter(CharacterMgr *mgr, Character *character) {
    character->mMgrPrev = NULL;
    if (mgr->mFreeHead == NULL) {
        character->mMgrNext = NULL;
    } else {
        character->mMgrNext = mgr->mFreeHead;
        mgr->mFreeHead->mMgrPrev = character;
    }
    mgr->mFreeHead = character;
}

void UnlinkCharacter(CharacterMgr *mgr, Character *character) {
    if (mgr->mUsedHead == character) {
        mgr->mUsedHead = character->mMgrNext;
    }
    if (mgr->mFreeHead == character) {
        mgr->mFreeHead = character->mMgrNext;
    }
    if (character->mMgrPrev != NULL) {
        character->mMgrPrev->mMgrNext = character->mMgrNext;
    }
    if (character->mMgrNext != NULL) {
        character->mMgrNext->mMgrPrev = character->mMgrPrev;
    }
}

static inline BOOL IsCharacterNearView(Character *character, MapCamera *view) {
    Vec3 offset;
    Vec3 center;
    Vec3 *position;

    position = character->GetPosition();
    offset = *position;
    if (view->mEnabled == 0) {
        return FALSE;
    }
    offset.y = 0;
    const Vec3 &focus = GetCameraLookAt(view);
    center = focus;
    SubtractFromVec(&offset, center);
    if ((offset.x < 0 ? -offset.x : offset.x) < 0x1f400 && (offset.z < 0 ? -offset.z : offset.z) < 0x1f400) {
        return TRUE;
    }
    return FALSE;
}

void UpdateCharacters(CharacterMgr *mgr, MapCamera *views, s32 viewCount) {
    Character *updated;
    Character *checked;
    s32 i;
    BOOL near;

    gConditionTintPhase++;
    if (gConditionTintPhase > 0x9b) {
        gConditionTintPhase = 0;
    }
    UpdateOutlinePalettes(mgr);
    updated = mgr->mUsedHead;
    while (updated != NULL) {
        Character *next = updated->mMgrNext;
        if ((updated->mCharacterFlags & CHARACTER_FLAG_DELETE_REQUESTED) != 0) {
            delete updated;
        }
        updated = next;
    }
    checked = mgr->mUsedHead;
    while (checked != NULL) {
        Character *next = checked->mMgrNext;
        near = FALSE;
        for (i = 0; i < viewCount; i++) {
            if (views[i].mEnabled != 0) {
                if (IsCharacterNearView(checked, &views[i]) != FALSE) {
                    near = TRUE;
                    break;
                }
            }
        }
        if (near != FALSE) {
            checked->mCharacterFlags |= CHARACTER_FLAG_NEAR_VIEW;
        } else {
            checked->mCharacterFlags &= ~CHARACTER_FLAG_NEAR_VIEW;
        }
        checked = next;
    }
}

Character *TakeFreeCharacter(CharacterMgr *mgr) {
    Character *character;

    character = mgr->mFreeHead;
    if (character != NULL) {
        UnlinkCharacter(mgr, character);
        return character;
    }
    return NULL;
}

Control *FindFreeControl(CharacterMgr *mgr) {
    ControlSlot *controls;
    u32 i;
    Control *control;

    controls = mgr->mControls;
    for (i = 0; i < mgr->mCharacterCount; i++) {
        control = (Control *) (controls + i);
        if (control->IsInUse() == FALSE) {
            return control;
        }
    }
    return NULL;
}

// Returns the index of the character's handle, taking the first free one when it has none, or -1 when full.
s32 FindOrAddCharacterHandle(CharacterMgr *mgr, Character *character) {
    CharacterHandle *handle;
    u32 i;
    s32 freeIndex;
    Character *none;
    s32 zero;

    handle = mgr->mCharacterHandles;
    i = 0;
    freeIndex = -1;
    none = NULL;
    zero = 0;
    for (; i < mgr->mCharacterCount; i++, handle++) {
        if (IsCharacterHandleValid(handle) != FALSE) {
            Character *other;
            other = handle->GetCharacter();
            if (other == character) {
                return i;
            }
        } else if (freeIndex == ~zero) {
            freeIndex = i;
        }
    }
    if (freeIndex != -1) {
        SetCharacterHandle(mgr->mCharacterHandles + freeIndex, character);
        return freeIndex;
    }
    return -1;
}

Character *FindCharacter(CharacterMgr *mgr, u32 characterId) {
    CharacterHandle *handle;
    s32 i;
    Character *character;

    if (characterId == -1) {
        return NULL;
    }
    if (characterId >= 0x4000) {
        handle = mgr->mIdCacheHandles;
        for (i = 0; i < 8; i++) {
            if (IsCharacterHandleValid(handle) != FALSE && characterId == GetCharacterHandleSpawnCharacterId(handle)) {
                return handle->GetCharacter();
            }
        }
        for (character = mgr->mUsedHead; character != NULL; character = character->mMgrNext) {
            if (characterId == character->mSpawnCharacterId) {
                break;
            }
        }
        if (character != NULL) {
            SetCharacterHandle(mgr->mIdCacheHandles + mgr->mIdCacheIndex, character);
            mgr->mIdCacheIndex++;
            if (mgr->mIdCacheIndex >= 8) {
                mgr->mIdCacheIndex = 0;
            }
        }
        return character;
    }
    if (IsCharacterHandleValid(&mgr->mCharacterHandles[characterId]) != FALSE) {
        handle = &mgr->mCharacterHandles[characterId];
        return handle->GetCharacter();
    }
    return NULL;
}

s32 SpawnNpc(CharacterMgr *mgr, u32 characterId, Vec3 *position) {
    Map *map;
    PlayerMemberRecord params;
    u16 zeroes[6];
    u16 spawnId;
    Character *character;

    map = FindMapAtPosition(position);
    if (map != NULL) {
        spawnId = 0;
        if (characterId >= 0x4000) {
            spawnId = characterId;
            characterId = FindMapSpawnTypeId(map, characterId);
        }
        if (characterId != 0) {
            params.mPlayerKind = PLAYER_CHARACTER_NPC;
            params.mRideKind = PLAYER_RIDE_KIND_NONE;
            __clear(zeroes, 12);
            params.mStatusValues.mValues[0] = zeroes[0];
            params.mStatusValues.mValues[1] = zeroes[1];
            params.mStatusValues.mValues[2] = zeroes[2];
            params.mStatusValues.mValues[3] = zeroes[3];
            params.mStatusValues.mValues[4] = zeroes[4];
            params.mStatusValues.mValues[5] = zeroes[5];
            params.mPlayerIndex = -1;
            params.mIds.mPlayerIdOrDataIndex = characterId;
            params.mIds.mCharacterIndex = -1;
            params.mIds.mSpawnId = -1;
            params.mPosition.mVec = *position;
            params.mHeading = 0;
            character = new (TakeFreeCharacter(gCharacterMgr)) Player(&params, map);
            if (spawnId != 0) {
                character->mSpawnCharacterId = spawnId;
            }
            return FindOrAddCharacterHandle(mgr, character);
        }
    }
    return -1;
}

// Returns the handle index of a match, from the handles or else the characters, adding one if needed; or -1.
s32 FindNpc(CharacterMgr *mgr, u32 characterId) {
    CharacterHandle *handle;
    u32 i;
    Character *character;
    u32 j;
    Player *characters;

    // High ids name one spawned character; low ids are a character id, which several can share.
    if (characterId >= 0x4000) {
        u32 spawnId = (u16) characterId;
        handle = mgr->mCharacterHandles;
        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != FALSE && GetCharacterHandleKind(handle) == CHARACTER_KIND_NPC &&
                spawnId == GetCharacterHandleSpawnCharacterId(handle)) {
                return i;
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->CharacterHandleKey::mSerial != 0 && character->GetCharacterKind() == CHARACTER_KIND_NPC &&
                spawnId == character->mSpawnCharacterId) {
                return FindOrAddCharacterHandle(mgr, character);
            }
        }
    } else {
        handle = mgr->mCharacterHandles;
        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != FALSE && GetCharacterHandleKind(handle) == CHARACTER_KIND_NPC &&
                characterId == GetCharacterHandleTypeId(handle)) {
                return i;
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->CharacterHandleKey::mSerial != 0 && character->GetCharacterKind() == CHARACTER_KIND_NPC &&
                characterId == character->GetCharacterId()) {
                return FindOrAddCharacterHandle(mgr, character);
            }
        }
    }
    return -1;
}

// Returns the handle index of a match, from the handles or else the characters, adding one if needed; or -1.
s32 FindYakumono(CharacterMgr *mgr, u32 characterId) {
    CharacterHandle *handle;
    u32 i;
    Character *character;
    u32 j;
    Player *characters;

    // High ids name one spawned character; low ids are a character id, which several can share.
    if (characterId >= 0x4000) {
        u32 spawnId = (u16) characterId;
        handle = mgr->mCharacterHandles;
        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != FALSE && GetCharacterHandleKind(handle) == CHARACTER_KIND_YAKUMONO &&
                spawnId == GetCharacterHandleSpawnCharacterId(handle)) {
                return i;
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->CharacterHandleKey::mSerial != 0 &&
                character->GetCharacterKind() == CHARACTER_KIND_YAKUMONO && spawnId == character->mSpawnCharacterId) {
                return FindOrAddCharacterHandle(mgr, character);
            }
        }
    } else {
        handle = mgr->mCharacterHandles;
        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != FALSE && GetCharacterHandleKind(handle) == CHARACTER_KIND_YAKUMONO &&
                characterId == GetCharacterHandleTypeId(handle)) {
                return i;
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->CharacterHandleKey::mSerial != 0 &&
                character->GetCharacterKind() == CHARACTER_KIND_YAKUMONO &&
                characterId == character->GetCharacterId()) {
                return FindOrAddCharacterHandle(mgr, character);
            }
        }
    }
    return -1;
}

// Returns the handle index of the first matching Yakumono closer to the point than the radius, or -1.
s32 FindNearbyYakumono(CharacterMgr *mgr, u32 characterId, Vec3 *center, s32 radius) {
    if (characterId >= 0x4000) {
        u32 spawnId = (u16) characterId;
        // The radius is given in eighths of a map unit.
        s32 limit = radius << 9;
        CharacterHandle *handle = mgr->mCharacterHandles;
        u32 i;
        Player *characters;
        u32 j;
        Character *character;

        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != FALSE && GetCharacterHandleKind(handle) == CHARACTER_KIND_YAKUMONO &&
                spawnId == GetCharacterHandleSpawnCharacterId(handle)) {
                Vec3 offset;
                Vec3 origin;
                offset = *GetCharacterHandlePosition(handle);
                origin = *center;
                SubtractFromVec(&offset, origin);
                if (VEC_Mag(&offset) < limit) {
                    return i;
                }
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->CharacterHandleKey::mSerial != 0 &&
                character->GetCharacterKind() == CHARACTER_KIND_YAKUMONO && spawnId == character->mSpawnCharacterId) {
                Vec3 offset;
                Vec3 origin;
                offset = *character->GetPosition();
                origin = *center;
                SubtractFromVec(&offset, origin);
                if (VEC_Mag(&offset) < limit) {
                    return FindOrAddCharacterHandle(mgr, character);
                }
            }
        }
    } else {
        s32 limit = radius << 9;
        CharacterHandle *handle = mgr->mCharacterHandles;
        u32 i;
        Player *characters;
        u32 j;
        Character *character;

        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != FALSE && GetCharacterHandleKind(handle) == CHARACTER_KIND_YAKUMONO &&
                characterId == GetCharacterHandleTypeId(handle)) {
                Vec3 offset;
                Vec3 origin;
                offset = *GetCharacterHandlePosition(handle);
                origin = *center;
                SubtractFromVec(&offset, origin);
                if (VEC_Mag(&offset) < limit) {
                    return i;
                }
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->CharacterHandleKey::mSerial != 0 &&
                character->GetCharacterKind() == CHARACTER_KIND_YAKUMONO &&
                characterId == character->GetCharacterId()) {
                Vec3 offset;
                Vec3 origin;
                offset = *character->GetPosition();
                origin = *center;
                SubtractFromVec(&offset, origin);
                if (VEC_Mag(&offset) < limit) {
                    return FindOrAddCharacterHandle(mgr, character);
                }
            }
        }
    }
    return -1;
}

// Returns the handle index of a Pokemon with the id, giving it a handle if it has none yet, or -1.
s32 FindPokemonIndex(CharacterMgr *mgr, u32 characterId) {
    CharacterHandle *handle;
    u32 i;
    Player *characters;
    u32 j;
    u32 tag;
    Character *character;

    // High ids name one spawned character; low ids are a character id, which several can share.
    if (characterId >= 0x4000) {
        tag = (u16) characterId;
        handle = mgr->mCharacterHandles;
        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != FALSE) {
                if (GetCharacterHandleKind(handle) == CHARACTER_KIND_FIELD_POKEMON ||
                    GetCharacterHandleKind(handle) == CHARACTER_KIND_FOLLOWER) {
                    if (tag == GetCharacterHandleSpawnCharacterId(handle)) {
                        return i;
                    }
                }
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->CharacterHandleKey::mSerial != 0) {
                if (character->GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON ||
                    character->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
                    if (tag == character->mSpawnCharacterId) {
                        return FindOrAddCharacterHandle(mgr, character);
                    }
                }
            }
        }
    } else {
        handle = mgr->mCharacterHandles;
        for (i = 0; i < mgr->mCharacterCount; i++, handle++) {
            if (IsCharacterHandleValid(handle) != FALSE) {
                if (GetCharacterHandleKind(handle) == CHARACTER_KIND_FIELD_POKEMON ||
                    GetCharacterHandleKind(handle) == CHARACTER_KIND_FOLLOWER) {
                    if (characterId == GetCharacterHandleTypeId(handle)) {
                        return i;
                    }
                }
            }
        }
        characters = mgr->mCharacters;
        for (j = 0; j < mgr->mCharacterCount; j++) {
            character = &characters[j];
            if (character->CharacterHandleKey::mSerial != 0) {
                if (character->GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON ||
                    character->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
                    if (characterId == character->GetCharacterId()) {
                        return FindOrAddCharacterHandle(mgr, character);
                    }
                }
            }
        }
    }
    return -1;
}

s32 SpawnPokemonAtPoint(CharacterMgr *mgr, u32 characterId, Vec3 *point) {
    Map *map;
    PokemonSpawnParams init;
    u16 tag;
    Character *pokemon;

    map = FindMapAtPosition(point);
    if (map != NULL) {
        tag = 0;
        if (characterId >= 0x4000) {
            tag = characterId;
            characterId = FindMapSpawnTypeId(map, characterId);
        }
        if (characterId != 0) {
            init.mSpecies = characterId;
            init.mKind = POKEMON_KIND_FIELD;
            init.mPokemonFlags = 0;
            init.mPosition.mVec = *point;
            init.mHeading = 0;
            init.mUnk_1c = 0;
            init.mUnk_20 = 1;
            init.mSpawnMapId = 0;
            init.mSpawnId = -1;
            init.mPartyIndex = 1;
            init.mSourcePokemon = NULL;
            init.mUnk_2a = 0;
            pokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&init, map);
            if (tag != 0) {
                pokemon->mSpawnCharacterId = tag;
            }
            return FindOrAddCharacterHandle(mgr, pokemon);
        }
    }
    return -1;
}

s32 SpawnYakumonoAtPoint(CharacterMgr *mgr, u32 characterId, Vec3 *point) {
    Map *map;
    MapObjectSpawnParams init;
    u16 tag;
    Character *unused;
    Character *yakumono;

    map = FindMapAtPosition(point);
    if (map != NULL) {
        tag = 0;
        if (characterId >= 0x4000) {
            tag = characterId;
            characterId = FindMapSpawnTypeId(map, characterId);
        }
        if (characterId != 0) {
            init.mObjectId = characterId;
            init.mPosition.x = point->x;
            init.mPosition.y = point->y;
            init.mPosition.z = point->z;
            init.mSpawnMapId = 0;
            init.mSpawnId = -1;
            yakumono = new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&init, map);
            if (tag != 0) {
                yakumono->mSpawnCharacterId = tag;
            }
            return FindOrAddCharacterHandle(mgr, yakumono);
        }
    }
    return -1;
}

BOOL Map::ContainsPoint(const Vec3 *point) {
    Vec3 localPoint = *point;
    localPoint.x -= mOrigin.x;
    localPoint.z -= mOrigin.z;
    if (localPoint.x >= 0 && localPoint.x <= mSize.x && localPoint.z >= 0 && localPoint.z <= mSize.z) {
        return TRUE;
    }
    return FALSE;
}

s32 SpawnItemAtPoint(CharacterMgr *mgr, u32 characterId, Vec3 *point) {
    Map *map;
    MapObjectSpawnParams init;
    u16 tag;
    Character *item;

    map = FindMapAtPosition(point);
    if (map != NULL) {
        tag = 0;
        if (characterId >= 0x4000) {
            tag = characterId;
            characterId = FindMapSpawnTypeId(map, characterId);
        }
        if (characterId != 0) {
            init.mObjectId = characterId;
            init.mPosition.x = point->x;
            init.mPosition.y = point->y;
            init.mPosition.z = point->z;
            init.mSpawnMapId = 0;
            init.mSpawnId = -1;
            item = new (TakeFreeCharacter(gCharacterMgr)) Item(&init, map, NULL);
            if (tag != 0) {
                item->mSpawnCharacterId = tag;
            }
            return FindOrAddCharacterHandle(mgr, item);
        }
    }
    return -1;
}

void RemoveActionControl(CharacterMgr *mgr, Character *character) {
    if (character != NULL) {
        if (character->mControl != NULL) {
            character->mControl->~Control();
        }
        character->mControl = NULL;
    }
}

void RemoveAllActionControls(CharacterMgr *manager) {
    Character *character = manager->mUsedHead;
    while (character != NULL) {
        RemoveActionControl(manager, character);
        character = character->mMgrNext;
    }
}

void SetWaitControl(CharacterMgr *mgr, Character *character) {
    ControlWait *control;
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        control = new (gCharacterMgr) ControlWait;
        character->mControl = control;
        character->mCharacterFlags &= ~CHARACTER_FLAG_ALWAYS_UPDATE;
    }
}

void SetAllWaitControls(CharacterMgr *mgr, u32 flags) {
    Player *characters = mgr->mCharacters;
    u32 i = 0;
    s32 skipFollowers = flags & WAIT_CONTROLS_SKIP_FOLLOWERS;
    s32 skipControlled = flags & WAIT_CONTROLS_SKIP_CONTROLLED;
    Character *character;
    for (; i < mgr->mCharacterCount; i++) {
        character = &characters[i];
        if (character->CharacterHandleKey::mSerial != 0) {
            if (skipFollowers != 0) {
                if (character->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
                    continue;
                }
            }
            if (skipControlled != 0) {
                if (character->mControl != NULL) {
                    continue;
                }
            }
            SetWaitControl(mgr, character);
        }
    }
}

void SetTurnControl(CharacterMgr *mgr, Character *character, s32 heading, s32 turnPerFrame) {
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        character->mControl = new (gCharacterMgr) ControlTurn(heading, turnPerFrame);
    }
}

void SetKeepTurnedControl(CharacterMgr *mgr, Character *character, Character *target, s32 turnPerFrame) {
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        character->mControl = new (gCharacterMgr) ControlTurnChar(target, turnPerFrame, 0);
    }
}

void SetTurnToCharacterControl(CharacterMgr *mgr, Character *character, Character *target, s32 turnPerFrame) {
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        character->mControl = new (gCharacterMgr) ControlTurnChar(target, turnPerFrame, 1);
    }
}

void SetWalkControl(CharacterMgr *mgr, Character *character, Vec3 *goal) {
    ControlMove *control;
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        control = new (gCharacterMgr) ControlWalk(goal, CONTROL_WALK_ARRIVE_DISTANCE);
        character->mControl = control;
    }
}

void SetWalkPointsControl(CharacterMgr *mgr, Character *character, s32 firstPoint, s32 endPoint) {
    Control *control;
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        control = new (gCharacterMgr) ControlWalkPoints(firstPoint, endPoint, CONTROL_WALK_ARRIVE_DISTANCE);
        character->mControl = control;
    }
}

void SetRunControl(CharacterMgr *mgr, Character *character, Vec3 *goal) {
    ControlRun *control;
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        control = new (gCharacterMgr) ControlRun(goal, CONTROL_RUN_ARRIVE_DISTANCE, 0);
        character->mControl = control;
    }
}

void SetRunSpeedControl(CharacterMgr *mgr, Character *character, Vec3 *goal, s32 runSpeed) {
    ControlRun *control;
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        control = new (gCharacterMgr) ControlRun(goal, CONTROL_RUN_ARRIVE_DISTANCE, runSpeed);
        character->mControl = control;
    }
}

void SetRunPointsControl(CharacterMgr *mgr, Character *character, s32 firstPoint, s32 endPoint) {
    Control *control;
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        control = new (gCharacterMgr) ControlRunPoints(firstPoint, endPoint, 0x1000, CONTROL_RUN_ARRIVE_DISTANCE);
        character->mControl = control;
    }
}

void SetRunCurveControl(CharacterMgr *mgr, Character *character, s32 heading, s32 endHeading, s32 curveDelay) {
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        character->mControl = new (gCharacterMgr) ControlRunCurve(heading, endHeading, curveDelay);
    }
}

#pragma thumb off

void ClearVec3Words(Vec3 *words) {
    words->x = words->y = words->z = 0;
}

#pragma thumb on

inline void *ScriptControlRandomWalk::operator new(unsigned long size) {
    return FindFreeControl(gCharacterMgr);
}

inline ScriptControlRandomWalk::ScriptControlRandomWalk(Vec3 *targetPosition)
    : ControlWalk(targetPosition, CONTROL_WALK_ARRIVE_DISTANCE) {
    mHomePending = 1;
    mDone = 1;
}

inline ControlWalk::ControlWalk(Vec3 *targetPosition, s32 arriveDistance)
    : ControlMove(targetPosition, arriveDistance) {}

Control *CreateScriptControl(CharacterMgr *characterMgr, s32 scriptId) {
    ScriptControlRandomWalk *walk;
    Vec3 zero;
    if (scriptId == CHARACTER_SCRIPT_WAIT) {
        return new (gCharacterMgr) ScriptControlWait;
    } else if (scriptId == CHARACTER_SCRIPT_RANDOM_DIR) {
        return new (gCharacterMgr) ScriptControlRandomDir;
    } else if (scriptId == CHARACTER_SCRIPT_LOOK_PLAYER) {
        return new (gCharacterMgr) ScriptControlLookPlayer;
    } else if (scriptId == CHARACTER_SCRIPT_RANDOM_WALK) {
        walk = new ScriptControlRandomWalk((ClearVec3Words(&zero), &zero));
        return walk;
    }
    return NULL;
}

// Ids from 0x8000 pick a built-in control, lower ids start a script.
void SetCharacterScript(CharacterMgr *manager, Character *character, s32 scriptId) {
    RemoveCharacterScript(manager, character);
    if (scriptId < CHARACTER_SCRIPT_FIRST_BUILTIN) {
        if (gScriptMgr != NULL) {
            character->mScriptThread = StartScriptThread(gScriptMgr, scriptId, character, 0);
        }
    } else {
        character->mScriptControl = CreateScriptControl(manager, scriptId);
    }
}

void RemoveCharacterScript(CharacterMgr *manager, Character *character) {
    BOOL active = TRUE;
    ScriptThread *thread = character->mScriptThread;
    if (thread == NULL) {
        if (character->mScriptControl == NULL) {
            active = FALSE;
        }
    }
    if (active != 0) {
        if (thread != NULL) {
            if (gScriptMgr != NULL) {
                StopScriptThread(gScriptMgr, thread);
            }
            character->mScriptThread = NULL;
        }
        if (character->mScriptControl != NULL) {
            if (character->mScriptControl != NULL) {
                character->mScriptControl->~Control();
            }
            character->mScriptControl = NULL;
        }
    }
}

void SetAllCharacterGreenOutlines(CharacterMgr *mgr, s32 marked) {
    Character *character = mgr->mUsedHead;
    while (character != NULL) {
        if (marked != 0) {
            character->mCharacterFlags &= ~CHARACTER_FLAGS_OUTLINES;
            character->mCharacterFlags |= CHARACTER_FLAG_GREEN_OUTLINE;
        } else {
            character->mCharacterFlags &= ~CHARACTER_FLAG_GREEN_OUTLINE;
        }
        character = character->mMgrNext;
    }
}

void ClearAllCharacterOutlines(CharacterMgr *mgr) {
    Character *character = mgr->mUsedHead;
    while (character != NULL) {
        character->mCharacterFlags &= ~CHARACTER_FLAG_KIND_OUTLINE;
        character->mCharacterFlags &= ~CHARACTER_FLAG_CYAN_OUTLINE;
        character->mCharacterFlags &= ~CHARACTER_FLAG_ORANGE_OUTLINE;
        character->mCharacterFlags &= ~CHARACTER_FLAG_GREEN_OUTLINE;
        character = character->mMgrNext;
    }
}

void UpdateOutlinePalettes(CharacterMgr *mgr) {
    s32 i;
    u16 *dest;
    s32 j;
    u16 oldColor;
    u16 newColor;
    mgr->mOutlineOffset = 0x600;
    for (i = 0; i < 5; i++) {
        if (mgr->mOutlineFades[i].mFadeTimer == 0) {
            if (gOutlinePulseColors[i].mFirstColor == mgr->mOutlineFades[i].mEndColor) {
                StartColorFade(&mgr->mOutlineFades[i], gOutlinePulseColors[i].mSecondColor, 30,
                               gOutlinePulseColors[i].mFadeFrameCount);
            } else {
                StartColorFade(&mgr->mOutlineFades[i], gOutlinePulseColors[i].mFirstColor, 30,
                               gOutlinePulseColors[i].mFadeFrameCount);
            }
        }
    }
    for (i = 0; i < 5; i++) {
        oldColor = mgr->mOutlineFades[i].mColor;
        AdvanceColorFade(&mgr->mOutlineFades[i]);
        newColor = mgr->mOutlineFades[i].mColor;
        if (GetVramPaletteOffset(&mgr->mOutlinePaletteVram[i]) == 0) {
            AllocTextureVram(&mgr->mOutlinePaletteVram[i], 0, 128);
        }
        if (GetVramPaletteOffset(&mgr->mOutlinePaletteVram[i]) != 0 && oldColor != newColor) {
            dest = mgr->mOutlinePaletteColors[i];
            for (j = 0; j < 64; j++) {
                *dest++ = newColor;
            }
            DC_FlushRange(mgr->mOutlinePaletteColors[i], 128);
            UploadVramPalette(&mgr->mOutlinePaletteVram[i], mgr->mOutlinePaletteColors[i], 128);
        }
    }
}
