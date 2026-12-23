#pragma once

#include "Input/touch_and_keys.h"
#include "types.h"
#include "Runtime/hsn_templates.h"
#include "sound_archive_open_and_lookup.h"
#include "Menu/menu_screens.h"
#include "Mode/mode_mgr_classes.h"
#include "Graphics/vblank_interrupt.h"

class TextureVramMgr;
struct StreamSound;

typedef struct SoundMgr {
    SoundMgr(void *heapStart, u32 heapSize, ...);
    ~SoundMgr();

    /* 00 */ NNSSndArc mSoundArchive;
    /* 8c */ NNSSndHeap *mSoundHeap;
    /* 90 */ s32 mSeqHandleIndex;
    /* 94 */ NNSSndSeqPlayer *mSeqHandles[2];
    /* 9c */ void *mSoundHeapStart;
    /* a0 */ u32 mSoundHeapSize;
    /* a4 */ s32 mSeqVolume;
} SoundMgr;

struct Game {
    Game();
    ~Game();

    /* 00000 */ SoundMgr *mSound;
    /* 00004 */ HSN::Controller mController;
    /* 0000c */ InputMgr mInputMgr;
    /* 000cc */ ModeMgr mModeMgr;
    /* 146d8 */ StreamSound *mStreamSound;
    /* 146dc */ void (*mResetCallback)();
    /* 146e0 */ void *mUnk_146e0;
    /* 146e4 */ u32 mSwapBuffersBit0;
    /* 146e8 */ u32 mSwapBuffersBit1;
};

extern "C" void StopDmaSendPxiThenWaitForReset(u32 resetParameter);
extern "C" void VBlankIntrWait();

extern TextureVramMgr *gTextureVramMgr;
extern SoundMgr *gSound;

extern HSN::MainLoop<Game> *gMainLoop;
