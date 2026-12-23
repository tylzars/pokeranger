#include "Yakumono/yakumono_commands.h"
#include "Effect/effect_alive_test.h"
#include "Effect/effect_scale_alpha_and_flags.h"
#include "Effect/effect_handle.h"
#include "Effect/effect_uniform_scale.h"
#include "Effect/effect_spawn.h"
#include "Sprite/anim_channel_reset.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "Yakumono/yakumono_setup.h"
#include "Yakumono/yakumono_reactions.h"
#include "Yakumono/yakumono_spawns_and_extras.h"
#include "Math/random_below.h"
#include "Map/map_base_and_mgr_parts.h"
#include "Character/character_mgr.h"
#include "Graphics/color_fade_class.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Map/map.h"
#include "Player/player_states_and_movement.h"

#pragma thumb on

// Puts offsets, fades, effects and both command channels back to their start values
void ResetYakumonoCommands(YakumonoCommandRunner *commands) {
    commands->mHidden = 0;
    commands->mOffsetZ = 0;
    commands->mOffsetY = commands->mOffsetZ;
    commands->mOffsetX = commands->mOffsetY;
    StartColorFade(&commands->mMultiplyColorFade, 0x7fff, 31, 0);
    StartColorFade(&commands->mAddColorFade, 0, 31, 0);
    commands->mAlphaLevel = 30;
    commands->mEffectScale = 0x1000;
    commands->mClipHeight = 0;
    for (s32 i = 0; i < 3; i++) {
        YakumonoEffect *effect = &commands->mEffects[i];
        if (IsEffectAlive(effect)) {
            StopEffect(effect);
        }
        commands->mEffects[i].mEffectId = 0;
    }
    commands->mCarriedCommands = NULL;
    commands->mAlphaFrames = -1;
    commands->mShrinkFrames = -1;
    commands->mClipFrames = -1;
    commands->mEffectOffsetY = 0;
    commands->mEffectOffsetX = commands->mEffectOffsetY;
    commands->mEffectIndex = -1;
    for (s32 i = 0; i < 2; i++) {
        ResetAnimChannel(commands->mChannels, i);
    }
}

// Spawns an effect in the next of three slots, stopping the one it replaces
void SpawnYakumonoEffect(YakumonoCommandRunner *commands, Yakumono *yakumono, u32 effectId) {
    Vec3 position = *yakumono->GetPosition();
    Vec3 offset = GetYakumonoReactionOffset(yakumono);
    EffectHandle handle;
    position.z -= 0x200;
    position.y -= 0x200;
    position.x += commands->mEffectOffsetX << 9;
    position.y += commands->mEffectOffsetY << 9;
    offset.x += commands->mEffectOffsetX << 9;
    offset.y += commands->mEffectOffsetY << 9;
    if (yakumono->MapAccess::mAccessMap != 0) {
        SetEffectHandle(&handle, SpawnEffect(&yakumono->MapAccess::mAccessMap->mEffectMgr, effectId, yakumono,
                                             &position, 0, &offset, 0xffff, HIT_AREA_TARGET_PLAYER, 0, 6));
        if (IsEffectAlive(&handle)) {
            commands->mEffectIndex = commands->mEffectIndex + 1;
            if (commands->mEffectIndex == 3) {
                commands->mEffectIndex = 0;
            }
            if (IsEffectAlive(&commands->mEffects[commands->mEffectIndex])) {
                StopEffect(&commands->mEffects[commands->mEffectIndex]);
            }
            YakumonoEffect *slot = &commands->mEffects[commands->mEffectIndex];
            slot->mEmitter = handle.mEmitter;
            slot->mSerial = handle.mSerial;
            commands->mEffects[commands->mEffectIndex].mEffectId = effectId;
        }
    }
}

void SetYakumonoEffectScale(YakumonoCommandRunner *commands, YakumonoEffect *effect) {
    if (IsEffectAlive(effect)) {
        SetEffectUniformScale(effect, commands->mEffectScale);
    }
}

void StopYakumonoEffects(YakumonoCommandRunner *commands, s32 effectId) {
    s32 z = 0;
    for (s32 i = 0; i < 3; i++) {
        if (effectId == commands->mEffects[i].mEffectId) {
            if (IsEffectAlive(&commands->mEffects[i])) {
                StopEffect(&commands->mEffects[i]);
            }
            commands->mEffects[i].mEffectId = z;
        }
    }
}

// Counts the wait down and runs commands until one sets a new wait
void ExecYakumonoCommands(YakumonoCommandRunner *commands, AnimChannel *channel, Yakumono *yakumono) {
    if (channel->mCommand == 0) {
        return;
    }
    s32 wait = channel->mWaitTimer;
    if (wait <= 0) {
        return;
    }
    if (wait == -1) {
        return;
    }
    channel->mWaitTimer = wait - 1;
    while (channel->mWaitTimer == 0) {
        switch (channel->mCommand->mOp) {
            case 0:
                break;
            case YAKUMONO_OP_WAIT:
                channel->mWaitTimer = channel->mCommand->mArg1;
                break;
            case YAKUMONO_OP_STOP:
                channel->mWaitTimer = -1;
                channel->mCommand--;
                break;
            case YAKUMONO_OP_STOP_AND_CARRY:
                commands->mCarriedCommands = channel->mCommand + 1;
                channel->mWaitTimer = -1;
                channel->mCommand--;
                break;
            case YAKUMONO_OP_LOOP_START:
                channel->mLoopCount = 0;
                channel->mLoopLimit = channel->mCommand->mArg1;
                break;
            case YAKUMONO_OP_LOOP_END:
                if (channel->mLoopLimit != -1) {
                    channel->mLoopCount = channel->mLoopCount + 1;
                    if (channel->mLoopCount >= channel->mLoopLimit) {
                        break;
                    }
                }
                while (channel->mCommand->mOp != YAKUMONO_OP_LOOP_START) {
                    channel->mCommand--;
                }
                break;
            case YAKUMONO_OP_OFFSET:
                commands->mOffsetX = channel->mCommand->mArg1;
                commands->mOffsetY = channel->mCommand->mArg2;
                break;
            case YAKUMONO_OP_RANDOM_OFFSET_X:
                commands->mOffsetX =
                    channel->mCommand->mArg1 +
                    RandomBelow(&gMapMgr->mRandom, channel->mCommand->mArg2 - channel->mCommand->mArg1 + 1);
                break;
            case YAKUMONO_OP_RANDOM_OFFSET_Y:
                commands->mOffsetY =
                    channel->mCommand->mArg1 +
                    RandomBelow(&gMapMgr->mRandom, channel->mCommand->mArg2 - channel->mCommand->mArg1 + 1);
                break;
            case YAKUMONO_OP_ADD_OFFSET:
                commands->mOffsetX = commands->mOffsetX + channel->mCommand->mArg1;
                commands->mOffsetY = commands->mOffsetY + channel->mCommand->mArg2;
                break;
            case YAKUMONO_OP_MOVE_Z: {
                Vec3 position = *GetYakumonoMovePosition(yakumono);
                position.z += channel->mCommand->mArg1 << 9;
                SetYakumonoMovePosition(yakumono, &position);
                break;
            }
            case YAKUMONO_OP_TURN:
                yakumono->mAngle = yakumono->mAngle - (channel->mCommand->mArg1 << 16) / 360;
                break;
            case YAKUMONO_OP_CLIP:
                commands->mClipStart = commands->mClipHeight;
                commands->mClipEnd = channel->mCommand->mArg2;
                commands->mClipFrames = 0;
                commands->mClipFrameCount = channel->mCommand->mArg1;
                break;
            case YAKUMONO_OP_ADD_COLOR_FADE:
                StartColorFade(&commands->mAddColorFade, 0x7fff, 31, channel->mCommand->mArg1);
                break;
            case YAKUMONO_OP_DARKEN:
                StartColorFade(&commands->mMultiplyColorFade, 0, 31, channel->mCommand->mArg1);
                break;
            case YAKUMONO_OP_RESTORE_COLOR:
                StartColorFade(&commands->mMultiplyColorFade, 0x7fff, 31, channel->mCommand->mArg1);
                StartColorFade(&commands->mAddColorFade, 0, 31, channel->mCommand->mArg1);
                break;
            case YAKUMONO_OP_ALPHA:
                commands->mAlphaStart = commands->mAlphaLevel;
                commands->mAlphaEnd = channel->mCommand->mArg2;
                commands->mAlphaFrames = 0;
                commands->mAlphaFrameCount = channel->mCommand->mArg1;
                break;
            case YAKUMONO_OP_EFFECT_OFFSET:
                commands->mEffectOffsetX = channel->mCommand->mArg1;
                commands->mEffectOffsetY = channel->mCommand->mArg2;
                break;
            case YAKUMONO_OP_RANDOM_EFFECT_OFFSET_X:
                commands->mEffectOffsetX =
                    channel->mCommand->mArg1 +
                    RandomBelow(&gMapMgr->mRandom, channel->mCommand->mArg2 - channel->mCommand->mArg1 + 1);
                break;
            case YAKUMONO_OP_RANDOM_EFFECT_OFFSET_Y:
                commands->mEffectOffsetY =
                    channel->mCommand->mArg1 +
                    RandomBelow(&gMapMgr->mRandom, channel->mCommand->mArg2 - channel->mCommand->mArg1 + 1);
                break;
            case YAKUMONO_OP_SPAWN_EFFECT:
                SpawnYakumonoEffect(commands, yakumono, channel->mCommand->mArg1);
                break;
            case YAKUMONO_OP_SHRINK_EFFECTS:
                commands->mShrinkFrames = 0;
                commands->mShrinkFrameCount = channel->mCommand->mArg1;
                break;
            case YAKUMONO_OP_STOP_EFFECTS:
                StopYakumonoEffects(commands, channel->mCommand->mArg1);
                break;
            case YAKUMONO_OP_ACTION:
                SetYakumonoAction(yakumono, channel->mCommand->mArg1);
                break;
            case YAKUMONO_OP_PAUSE_ANIM:
                SetCharacterAnimPaused(yakumono, TRUE);
                break;
            case YAKUMONO_OP_RESUME_ANIM:
                SetCharacterAnimPaused(yakumono, FALSE);
                break;
            case YAKUMONO_OP_SOUND:
                if (channel->mCommand->mArg1 == 0) {
                    StopYakumonoSound(yakumono, channel->mCommand->mArg2);
                } else {
                    PlayYakumonoSound(yakumono, channel->mCommand->mArg1);
                }
                break;
            case 27:
                break;
        }
        channel->mCommand++;
    }
}

// One step of the command channels, colour fades and value ramps
void AdvanceYakumonoCommands(YakumonoCommandRunner *commands, Yakumono *yakumono, BOOL isControlled) {
    ExecYakumonoCommands(commands, &commands->mChannels[0], yakumono);
    if (isControlled == 0) {
        ExecYakumonoCommands(commands, &commands->mChannels[1], yakumono);
    }
    AdvanceColorFade(&commands->mMultiplyColorFade);
    AdvanceColorFade(&commands->mAddColorFade);
    s32 value = commands->mAlphaFrames;
    if (value > -1) {
        if (value == commands->mAlphaFrameCount) {
            commands->mAlphaLevel = commands->mAlphaEnd;
            commands->mAlphaFrames = -1;
        } else {
            commands->mAlphaFrames = value + 1;
            value = commands->mAlphaStart;
            commands->mAlphaLevel =
                value +
                ((commands->mAlphaFrames * 10000 / commands->mAlphaFrameCount) * (commands->mAlphaEnd - value)) / 10000;
        }
        if (commands->mAlphaLevel > 30) {
            commands->mAlphaLevel = 30;
        }
    }
    value = commands->mClipFrames;
    if (value > -1) {
        if (value == commands->mClipFrameCount) {
            commands->mClipHeight = commands->mClipEnd;
            commands->mClipFrames = -1;
        } else {
            commands->mClipFrames = value + 1;
            value = commands->mClipStart;
            commands->mClipHeight =
                value +
                ((commands->mClipFrames * 10000 / commands->mClipFrameCount) * (commands->mClipEnd - value)) / 10000;
        }
        if (commands->mClipHeight < 0) {
            commands->mClipHeight = 0;
        }
    }
    s32 scaleFrames = commands->mShrinkFrames;
    value = 0;
    if (scaleFrames > -1) {
        if (scaleFrames == commands->mShrinkFrameCount) {
            commands->mEffectScale = value;
            commands->mShrinkFrames = -1;
        } else {
            commands->mShrinkFrames = scaleFrames + 1;
            commands->mEffectScale = 0x1000 - (commands->mShrinkFrameCount << 12) / commands->mShrinkFrames;
        }
        if (commands->mEffectScale < 0) {
            commands->mEffectScale = 0;
        } else if (commands->mEffectScale > 0x1000) {
            commands->mEffectScale = 0x1000;
        }
    }
    for (value = 0; value < 3; value++) {
        SetYakumonoEffectScale(commands, &commands->mEffects[value]);
    }
}

void StartYakumonoCommands(YakumonoCommandRunner *commands, s32 channel, AnimChannelCommand *script,
                           Yakumono *yakumono) {
    ResetAnimChannel(commands->mChannels, channel);
    commands->mChannels[channel].mCommand = script;
    ExecYakumonoCommands(commands, &commands->mChannels[channel], yakumono);
}

void SetYakumonoEffectsHidden(YakumonoCommandRunner *commands, BOOL hidden) {
    if (commands->mHidden != hidden) {
        commands->mHidden = hidden;
        if (commands->mHidden != 0) {
            for (s32 i = 0; i < 3; i++) {
                YakumonoEffect *effect = &commands->mEffects[i];
                if (IsEffectAlive(effect)) {
                    SetEffectHidden(effect, TRUE);
                }
            }
        } else {
            for (s32 i = 0; i < 3; i++) {
                YakumonoEffect *effect = &commands->mEffects[i];
                if (IsEffectAlive(effect)) {
                    SetEffectHidden(effect, FALSE);
                }
            }
        }
    }
}
