#pragma once

#include "types.h"
#include "Sprite/anim_channel_reset.h"
#include "Graphics/shadow_quad_draw.h"

struct Yakumono;
struct YakumonoReaction;

BOOL OverrideYakumonoCells(Yakumono *yakumono);
BOOL IsYakumonoAnimFinished(Yakumono *yakumono);
void StartYakumonoAnim(Yakumono *yakumono, s32 animId);
BOOL TryStartYakumonoAnim(Yakumono *yakumono, s32 channel, s32 animId);
BOOL TryStartYakumonoCommands(Yakumono *yakumono, s32 channel, AnimChannelCommand *commands);
void SetYakumonoAction(Yakumono *yakumono, s32 actionId);
void SetYakumonoSecondAnimPaused(Yakumono *yakumono, BOOL paused);
BOOL IsYakumonoSecondAnimDone(Yakumono *yakumono);
void SetupYakumonoSecondBillboard(Yakumono *yakumono, s32 descIndex);
BOOL SetYakumonoObjDesc(Yakumono *yakumono, s32 descIndex);
void StartYakumonoReactionByIndex(Yakumono *yakumono, s32 reactionIndex, s32 playerIndex);
void StartYakumonoReaction(Yakumono *yakumono, YakumonoReaction *reaction, s32 playerIndex);
Vec3 GetYakumonoReactionOffset(Yakumono *yakumono);
YakumonoReaction *AddAndFindYakumonoReaction(Yakumono *yakumono, s32 listId, s32 amount);

typedef struct YakumonoRequiredAmount {
    /* 00 */ u8 mId;
    /* 01 */ u8 mAmount;
} YakumonoRequiredAmount;

typedef struct YakumonoRequirement {
    /* 00 */ s32 mAccumulates;
    /* 04 */ YakumonoRequiredAmount mRequiredAmounts[4];
} YakumonoRequirement;
