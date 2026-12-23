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

Game::Game() : mUnk_04(), mInputMgr(), mModeMgr() {
    mResetCallback = NULL;
    u32 b = (u32) AllocBlock(0x6df60);
    b = b + (0x40 - (b & 0x3f));
    Unk020f500c *c = (Unk020f500c *) ::operator new(0xa8);
    if (c != NULL) {
        c = InitSound(c, (void *) b, 0x6df40);
    }
    mSound = c;
    LoadSoundArchive(mSound, (const u8 *) "tycho.sad");
    StreamSound *d = (StreamSound *) ::operator new(0x18);
    if (d != NULL) {
        d = InitStreamSound(d);
    }
    mUnk_146d8 = d;
    gModeMgr->mSoundLoad.ResetSoundGroups();
    CreateModeFactories(gModeMgr);
    mUnk_146e4 = 1;
    mUnk_146e8 = 0;
}
