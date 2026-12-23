#pragma once

#include "types.h"
#include "Yakumono/yakumono_state_update.h"

void SetYakumonoEffectsHidden(YakumonoCommandRunner *commands, BOOL hidden);
void StartYakumonoCommands(YakumonoCommandRunner *commands, s32 channel, AnimChannelCommand *script,
                           Yakumono *yakumono);
void AdvanceYakumonoCommands(YakumonoCommandRunner *commands, Yakumono *yakumono, BOOL isControlled);
void ExecYakumonoCommands(YakumonoCommandRunner *commands, AnimChannel *channel, Yakumono *yakumono);
void StopYakumonoEffects(YakumonoCommandRunner *commands, s32 effectId);
void SetYakumonoEffectScale(YakumonoCommandRunner *commands, YakumonoEffect *effect);
void SpawnYakumonoEffect(YakumonoCommandRunner *commands, Yakumono *yakumono, u32 effectId);
void ResetYakumonoCommands(YakumonoCommandRunner *commands);
