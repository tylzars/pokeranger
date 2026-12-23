#pragma once

#include "types.h"
#include "Sound/fgm_handle_class.h"

struct CharacterMgr;

class MapFgmList;
class MapFgmHandle;

void RemoveMapFgmHandleFromList(MapFgmHandle *handle);

class MapFgmHandle : public HSN::FgmHandle {
public:
    MapFgmHandle() {
        mList = NULL;
        mPrevHandle = NULL;
        mNextHandle = NULL;
        mVolume = 0x7f;
    }
    virtual ~MapFgmHandle() {
        RemoveMapFgmHandleFromList(this);
    }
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
