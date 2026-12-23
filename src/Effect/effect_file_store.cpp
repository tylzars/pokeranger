#include "Effect/effect_file_store.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "Message/text_printer.h"

#pragma thumb on

EffectFileStore::EffectFileStore(s32 size) {
    EffectFileCache *cache;
    mBuffer = (EffectFileEntry *) AllocBlock(size & ~3);
    cache = (EffectFileCache *) ::operator new(12);
    if (cache != NULL) {
        cache = InitEffectFileCache(cache, mBuffer, size);
    }
    mCache = cache;
}

EffectFileStore::~EffectFileStore() {
    ::operator delete(mCache);
    FreeBlock(mBuffer);
}
