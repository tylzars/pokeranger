#pragma once

#include "types.h"
#include "Effect/effect_color_anim_list_links.h"
#include "File/data_file_entry_get.h"

struct EffectColorAnimPool {
    /* 00 */ EffectColorAnim *mAnims;
    /* 04 */ EffectColorAnimList mUsedList;
    /* 08 */ EffectColorAnimList mFreeList;
    /* 0c */ DataFile *mScriptTable;
    /* 10 */ void *mScriptFile;
};

void StopEffectColorAnim(EffectColorAnimPool *pool, EffectColorAnim *anim);

void ResetEffectColorAnim(EffectColorAnim *anim);
u8 BlendColorChannel(s32 ratio, s32 target, s32 start);
BOOL AdvanceEffectColorAnim(EffectColorAnim *anim);
EffectColorAnim *StartEffectColorAnim(EffectColorAnimPool *pool, s32 scriptId);

struct EffectColorAnimMgr : public EffectColorAnimPool {
    EffectColorAnimMgr();
    ~EffectColorAnimMgr();
};
