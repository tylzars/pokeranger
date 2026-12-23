#pragma once

#include "types.h"
#include "Sprite/billboard_anim_restart.h"

struct CachedDataFileRef;
struct PolygonEffectMgr;

s32 GetMainBgMode();
void GetSubBg3Offset(u32 *outX, u32 *outY);
void GetSubBg2Offset(u32 *outX, u32 *outY);
void GetSubBg1Offset(u32 *outX, u32 *outY);
void GetSubBg0Offset(u32 *outX, u32 *outY);
void GetMainBg3Offset(u32 *outX, u32 *outY);
void GetMainBg2Offset(u32 *outX, u32 *outY);
void GetMainBg1Offset(u32 *outX, u32 *outY);
void GetMainBg0Offset(u32 *outX, u32 *outY);

class EffectBase : public Billboard {
public:
    EffectBase();
    EffectBase(u32 size, s32 flags);
    EffectBase(char *path);
    virtual ~EffectBase();

    /* 2b0 */ CachedDataFileRef *mDataFileRef;
    /* 2b4 */ s8 mPolygonId;
    /* 2b5 */ u8 mAlpha;
};

void InitEffectBase(EffectBase *effect);
u8 GetEffectBaseAlpha(EffectBase *effect);
s8 GetEffectBasePolygonId(EffectBase *effect);
void SetEffectBaseAlpha(EffectBase *effect, s32 alpha);
void SetEffectBasePolygonId(EffectBase *effect, s32 polygonId);
void DrawEffectBase(EffectBase *effect);
void AdvanceEffectBase(EffectBase *effect);
ObjDescEntry *GetEffectBaseEntry(EffectBase *effect, s32 index);
ObjDescEntry *FindEffectBaseEntry(EffectBase *effect, char *name);
void LoadEffectBaseFile(EffectBase *effect, char *path);
