#pragma once

#include "types.h"
#include "Effect/effect_file_cache.h"

class EffectFileStore {
public:
    EffectFileStore(s32 size);
    ~EffectFileStore();

    /* 00 */ EffectFileEntry *mBuffer;
    /* 04 */ EffectFileCache *mCache;
};
