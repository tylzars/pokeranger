#include "main/code_020015a4.h"
#include "main/code_02001184.h"
#include "main/code_02001650.h"
#include "main/code_02006e80.h"
#include "main/code_020b20e8.h"
#include "main/code_020b7ce0.h"
#include "main/code_020a604c.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f150.h"
#include "main/code_020346f0.h"

#pragma thumb on

Game::Game() : mController(), mInputMgr(), mModeMgr() {
    mResetCallback = NULL;
    u32 heapStart = (u32) AllocBlock(0x6df60);
    heapStart = heapStart + (0x40 - (heapStart & 0x3f));
    mSound = new SoundMgr((void *) heapStart, 0x6df40);
    LoadSoundArchive(mSound, (const u8 *) "tycho.sad");
    mStreamSound = new StreamSound;
    gModeMgr->ResetSoundGroups();
    CreateModeFactories(gModeMgr);
    mSwapBuffersBit0 = 1;
    mSwapBuffersBit1 = 0;
}
