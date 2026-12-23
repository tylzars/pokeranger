#pragma once

#include "types.h"
#include "Save/save_store.h"

struct InputState;
struct GameData;

extern "C" void DC_FlushRange(const void *startAddr, u32 nBytes);
s32 GetCyanOutlineKeyMask(InputState *state);
u32 GetBit3KeyMask(InputState *a);
s32 GetRightKeyMask(InputState *a);
s32 GetLeftKeyMask(InputState *a);
s32 GetDownKeyMask(InputState *a);
s32 GetUpKeyMask(InputState *a);
s32 GetTouchOrKeyMask(InputState *a);
u32 GetTouchSubstituteKeyMask(InputState *a);

#define SAVE_REQUEST_COUNT 3
typedef struct SaveRequest {
    /* 00 */ s32 mKind;
    /* 04 */ u32 mSize;
    /* 08 */ void *mData;
    /* 0c */ char mName[0x1c];
} SaveRequest;

// Results of the save file reads, writes and requests
#define SAVE_FILE_NUMBER_COMMON 0
#define SAVE_FILE_NUMBER_RESUME 1
#define SAVE_FILE_NUMBER_END 2
#define SAVE_FILE_RESULT_OK 0
#define SAVE_FILE_RESULT_NEEDS_FORMAT 1
#define SAVE_FILE_RESULT_NO_DATA 2
#define SAVE_FILE_RESULT_FAILED 3
#define SAVE_FILE_RESULT_UNREADABLE 4
#define SAVE_FILE_RESULT_BAD_DATA 5
#define SAVE_FILE_RESULT_PENDING 6
#define SAVE_FILE_RESULT_NONE 7
typedef struct SaveFileMgr {
    SaveFileMgr();
    ~SaveFileMgr();

    s32 QueueSaveIfBusy(void *data, u32 size, const char *name, s32 kind);
    s32 WriteExistingSaveFile(void *data, u32 size, const char *name, u8 holdTail);
    s32 OpenSaveForWrite();
    SaveRequest *FindSaveRequest();
    BOOL AddSaveRequest(void *data, u32 size, const char *name, s32 kind);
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
