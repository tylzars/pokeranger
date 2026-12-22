#include "main/code_0206f064.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_02096248.h"

#pragma thumb on

Unk0206f078::Unk0206f078(s32 size) {
    EffectFileCache *cache;
    mUnk_00 = (EffectFileEntry *) func_020b20e8(size & ~3);
    cache = (EffectFileCache *) ::operator new(12);
    if (cache != NULL) {
        cache = InitEffectFileCache(cache, mUnk_00, size);
    }
    mUnk_04 = cache;
}

Unk0206f078::~Unk0206f078() {
    ::operator delete(mUnk_04);
    func_020b20b0(mUnk_00);
}
