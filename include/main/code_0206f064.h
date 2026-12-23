#pragma once

#include "types.h"
#include "main/code_02064824.h"

class EffectFileStore {
public:
    EffectFileStore(s32 a);
    ~EffectFileStore();

    /* 00 */ EffectFileEntry *mBuffer;
    /* 04 */ EffectFileCache *mCache;
};
