#include "main/code_0200568c.h"
#include "main/code_02040018.h"
#include "main/code_02002398.h"
#include "main/code_02002708.h"
#include "main/code_02006e80.h"
#include "main/code_02002e6c.h"
#include "main/code_02064440.h"
#include "main/code_0206be10.h"
#include "main/code_020b62ac.h"
#include "main/code_02005c60.h"
#include "main/code_02047210.h"

#pragma thumb on

inline CharacterHandleKey::~CharacterHandleKey() {
    mSerial = 0;
}

inline TPTargetCharacter::~TPTargetCharacter() {}

inline Billboard::~Billboard() {
    DestructTextureVram(&mPaletteBlend);
    DestructTextureVram(&mTexture);
}

Character::~Character() {
    if (MapAccess::mUnk_00) {
        StopAllEffectsByOwner(&(MapAccess::mUnk_00)->mEffectMgr, (s32) this);
    }
    RemoveActionControl(gCharacterMgr, (Unk02003260A *) this);
    RemoveCharacterScript(gCharacterMgr, (Unk02003260A *) this);
    UnlinkCharacter(gCharacterMgr, (Unk02003260A *) this);
    AddFreeCharacter(gCharacterMgr, (Unk02003260A *) this);
    ReleaseDataFileRef((CachedDataFileRef *) &mUnk_45c);
}
