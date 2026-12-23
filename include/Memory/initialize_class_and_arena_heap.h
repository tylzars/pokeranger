#pragma once

#include "types.h"
#include "Save/save_store.h"
#include "Character/character_mgr.h"
#include "Runtime/hsn_templates.h"
#include "Camera/camera.h"
#include "code_020c6950.h"

#pragma push
#pragma thumb off

struct InitializeParams;

struct ArenaHeap {
    /* 00 */ void *mBlock;
    /* 04 */ s32 mHeap;
    /* 08 */ OSArenaId mArenaId;
};

namespace HSN {
class Initialize;
}
extern HSN::Initialize *gInitialize;
// points at Initialize.mUnk_20 while the Initialize object lives; nothing reads it
extern s32 *data_020f186c;
extern ArenaHeap *gArenaHeaps;

namespace HSN {

template <> class Singleton<Initialize> {
public:
    Singleton() {
        gInitialize = (Initialize *) this;
    }
    ~Singleton() {
        gInitialize = NULL;
    }
};

class Initialize : public Singleton<Initialize> {
public:
    Initialize();
    Initialize(InitializeParams *params);
    static void operator delete(void *block) {
        ::operator delete(block);
    }
    virtual ~Initialize() {
        data_020f186c = NULL;
        ClearExceptionHandlerPointer(&mExceptionHandler);
        gArenaHeaps = NULL;
    }
    virtual void CreateTextureVramMgr() {}
    void InitDevices();

    /* 04 */ ArenaHeap mArenaHeaps[2];
    /* 1c */ s32 mExceptionHandler;
    /* 20 */ s32 mUnk_20;
    /* 24 */ CardBackup mCardBackup;
    /* 34 */ s32 mLockId;
};

} // namespace HSN

#pragma pop
