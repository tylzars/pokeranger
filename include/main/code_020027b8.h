#pragma once

#include "types.h"
#include "main/code_020b7ac8.h"

struct CharacterMgr;

class MapFgmList;

class MapFgmHandle : public HSN::FgmHandle {
public:
    MapFgmHandle();
    virtual ~MapFgmHandle();
    virtual BOOL Play(s32 soundId);
    virtual BOOL Replay(s32 soundId);
    virtual void SetVolume(s32 volume);

    /* 10 */ MapFgmList *mList;
    /* 14 */ MapFgmHandle *mPrevHandle;
    /* 18 */ MapFgmHandle *mNextHandle;
    /* 1c */ s32 mVolume;
};

class Control;

Control *CreateScriptControl(CharacterMgr *characterMgr, s32 scriptId);
