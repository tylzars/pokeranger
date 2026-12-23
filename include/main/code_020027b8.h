#pragma once

#include "types.h"
#include "main/code_020b7ac8.h"

struct CharacterMgr;

class MapFgmList;

class MapFgmHandle : public HSN::FgmHandle {
public:
    MapFgmHandle();
    virtual ~MapFgmHandle();
    virtual s32 Play(s32 a);
    virtual s32 Replay(s32 a);
    virtual void SetVolume(s32 a);

    /* 10 */ MapFgmList *mList;
    /* 14 */ MapFgmHandle *mPrevHandle;
    /* 18 */ MapFgmHandle *mNextHandle;
    /* 1c */ s32 mVolume;
};

class Control;

Control *CreateScriptControl(CharacterMgr *characterMgr, s32 scriptId);

typedef Vec3 Unk020067acB;
