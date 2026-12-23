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
    if (MapAccess::mAccessMap) {
        StopAllEffectsByOwner(&(MapAccess::mAccessMap)->mEffectMgr, this);
    }
    RemoveActionControl(gCharacterMgr, this);
    RemoveCharacterScript(gCharacterMgr, this);
    UnlinkCharacter(gCharacterMgr, this);
    AddFreeCharacter(gCharacterMgr, this);
    ReleaseDataFileRef((CachedDataFileRef *) &mDataFileRef);
}
