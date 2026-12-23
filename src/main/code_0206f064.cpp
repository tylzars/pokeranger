#include "main/code_0206f064.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_02096248.h"

#pragma thumb on

EffectFileStore::EffectFileStore(s32 size) {
    EffectFileCache *cache;
    mBuffer = (EffectFileEntry *) func_020b20e8(size & ~3);
    cache = (EffectFileCache *) ::operator new(12);
    if (cache != NULL) {
        cache = InitEffectFileCache(cache, mBuffer, size);
    }
    mCache = cache;
}

EffectFileStore::~EffectFileStore() {
    ::operator delete(mCache);
    func_020b20b0(mBuffer);
}
