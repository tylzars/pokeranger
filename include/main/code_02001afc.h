#pragma once

#include "types.h"
#include "main/code_020b2c1c.h"

struct Unk02001af4;
struct GameData;

extern "C" void DC_FlushRange(const void *a, u32 b);
s32 GetCyanOutlineKeyMask(Unk02001af4 *a);
u32 GetBit3KeyMask(Unk02001af4 *a);
s32 GetRightKeyMask(Unk02001af4 *a);
s32 GetLeftKeyMask(Unk02001af4 *a);
s32 GetDownKeyMask(Unk02001af4 *a);
s32 GetUpKeyMask(Unk02001af4 *a);
s32 GetTouchOrKeyMask(Unk02001af4 *a);
u32 GetTouchSubstituteKeyMask(Unk02001af4 *a);

#define SAVE_REQUEST_COUNT 3
typedef struct SaveRequest {
    /* 00 */ s32 mKind;
    /* 04 */ u32 mSize;
    /* 08 */ void *mData;
    /* 0c */ char mName[0x1c];
} SaveRequest;

typedef struct SaveFileMgr {
    SaveFileMgr();
    ~SaveFileMgr();

    s32 QueueSaveIfBusy(void *b, u32 c, const char *d, s32 e);
    s32 WriteExistingSaveFile(void *b, u32 c, const char *d, u8 e);
    s32 OpenSaveForWrite();
    SaveRequest *FindSaveRequest();
    BOOL AddSaveRequest(void *b, u32 c, const char *d, s32 e);
    void ClearSaveRequests();
    s32 OpenSaveStore();
    s32 FormatSaveStoreIfNeeded();

    /* 00 */ SaveRequest mRequests[SAVE_REQUEST_COUNT];
    /* 78 */ s32 mOpenState;
    /* 7c */ SaveStore mStore;
} SaveFileMgr;

u32 AdvanceSaveRequests(SaveFileMgr *manager);
s32 EraseHazelSaveFile(SaveFileMgr *manager);
s32 WriteSaveFileByName(SaveFileMgr *manager, void *data, u32 size, const char *name);
s32 WriteSaveFile(SaveFileMgr *manager, void *data, u32 size, s32 fileNumber, u8 holdTail);
s32 WriteSaveFileTail(SaveFileMgr *manager, void *buffer, u32 fileNumber);
s32 ReadSaveFile(SaveFileMgr *manager, void *buffer, u32 size, u32 fileNumber);
s32 GetSaveFileSize(SaveFileMgr *manager, const char *name);
s32 EraseSaveFile(SaveFileMgr *manager, const char *name);
s32 ReadSaveFileByName(SaveFileMgr *manager, void *buffer, u32 size, const char *name);
const char *GetSaveFileName(u32 fileNumber);

extern GameData *gGameData;
