#pragma once

#include "types.h"
#include "Sprite/billboard_anim_restart.h"

// bytes of a cached file name
#define EFFECT_FILE_NAME_LENGTH 0x20
#define EFFECT_FILE_ENTRY_SIZE 0x28
struct EffectFileEntry {
    /* 00 */ s8 mName[EFFECT_FILE_NAME_LENGTH];
    /* 20 */ ObjDescEntry *mData;
    /* 24 */ EffectFileEntry *mNext;
};

// Files already read into one buffer, kept in a list and looked up by name.
struct EffectFileCache {
    /* 00 */ EffectFileEntry *mBuffer;
    /* 04 */ u32 mBufferSize;
    /* 08 */ u32 mUsedSize;
};

EffectFileEntry *GetLastEffectFile(EffectFileCache *cache);
EffectFileEntry *FindEffectFile(EffectFileCache *cache, const char *name);
EffectFileEntry *TakeEffectFileEntry(EffectFileCache *cache);
u8 *TakeEffectFileBytes(EffectFileCache *cache, u32 byteCount);
void ClearEffectFileEntry(EffectFileCache *cache, EffectFileEntry *entry);
ObjDescEntry *FindOrLoadEffectFile(EffectFileCache *cache, const char *name);
void ResetEffectFileCache(EffectFileCache *cache);
EffectFileCache *InitEffectFileCache(EffectFileCache *cache, EffectFileEntry *buffer, u32 size);
