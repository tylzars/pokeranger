#pragma once

#include "types.h"
#include "main/code_020b2c1c.h"

struct Unk02001af4;
struct Unk020f18ac;

// Declared here until the code that defines them is added.
extern "C" void DC_FlushRange(const void *a, u32 b);
s32 func_02001afc(Unk02001af4 *a);
u32 GetBit3KeyMask(Unk02001af4 *a);
s32 func_02001b1c(Unk02001af4 *a);
s32 func_02001b34(Unk02001af4 *a);
s32 func_02001b50(Unk02001af4 *a);
s32 func_02001b68(Unk02001af4 *a);
s32 func_02001b84(Unk02001af4 *a);
u32 func_02001ba4(Unk02001af4 *a);

#define SAVE_REQUEST_COUNT 3
typedef struct SaveRequest {
    /* 00 */ s32 mKind;
    /* 04 */ u32 mSize;
    /* 08 */ void *mData;
    /* 0c */ char mName[0x1c];
} SaveRequest;

typedef struct Unk020f187c {
    Unk020f187c();
    ~Unk020f187c();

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
} Unk020f187c;

u32 func_02001d0c(Unk020f187c *manager);
s32 func_02001d70(Unk020f187c *manager);
s32 func_02001d80(Unk020f187c *manager, void *data, u32 size, const char *name);
s32 func_02001dd8(Unk020f187c *manager, void *data, u32 size, s32 fileNumber, u8 holdTail);
s32 func_02001f54(Unk020f187c *manager, void *buffer, u32 fileNumber);
s32 func_02001f94(Unk020f187c *manager, void *buffer, u32 size, u32 fileNumber);
s32 GetSaveFileSize(Unk020f187c *manager, const char *name);
s32 EraseSaveFile(Unk020f187c *manager, const char *name);
s32 ReadSaveFileByName(Unk020f187c *manager, void *buffer, u32 size, const char *name);
const char *GetSaveFileName(u32 fileNumber);

extern Unk020f18ac *data_020f18ac;
