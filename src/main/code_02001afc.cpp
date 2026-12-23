#include "main/code_02001afc.h"
#include "main/code_020b2c1c.h"
#include "main/code_020346f0.h"
#include "main/code_0206fd84.h"
#include "main/code_020b3b5c.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02001418.h"
#include "main/code_02001650.h"

#pragma thumb on

#define SAVE_OPEN_CLOSED 0
#define SAVE_OPEN_NEEDS_FORMAT 1
#define SAVE_OPEN_READY 2
#define SAVE_REQUEST_NONE 4
#define SAVE_REQUEST_NAMED 3

SaveFileMgr *gSaveFileMgr;

static char gWrenTsdName[] = "wren.tsd";
static char gHazelTsdName[] = "hazel.tsd";
static char gSiskinTsdName[] = "siskin.tsd";

const char *GetSaveFileName(u32 fileNumber) {
    switch (fileNumber) {
        case 0:
            return gSiskinTsdName;
        case 1:
            return gWrenTsdName;
        case 2:
            return gHazelTsdName;
        default:
            return NULL;
    }
}

SaveFileMgr::SaveFileMgr() : mOpenState(SAVE_OPEN_CLOSED) {
    gSaveFileMgr = this;
    ClearSaveRequests();
}

SaveFileMgr::~SaveFileMgr() {
    gSaveFileMgr = NULL;
}

s32 ReadSaveFileByName(SaveFileMgr *manager, void *buffer, u32 size, const char *name) {
    SaveFileRef file;
    s32 status = manager->OpenSaveStore();
    if (status == 5) {
        manager->mOpenState = SAVE_OPEN_NEEDS_FORMAT;
    }
    if (status == 0) {
        InitSaveFileRefByName(&file, name);
        if (IsSaveFileFound(&file) != FALSE) {
            if (GetSaveFileRefSize(&file) > size) {
                return 2;
            }
            switch (ReadSaveFileRef(&file, buffer)) {
                case 0:
                    DC_FlushRange(buffer, size);
                    return 0;
                case 3:
                    return 2;
                default:
                    return 5;
            }
        } else {
            return 2;
        }
    }
    return status;
}

s32 EraseSaveFile(SaveFileMgr *manager, const char *name) {
    SaveFileRef file;
    InitSaveFileRefByName(&file, name);
    if (IsSaveFileFound(&file) != FALSE) {
        if (EraseSaveFileRef(&file) != FALSE) {
            return 0;
        }
        return 3;
    }
    return 1;
}

s32 GetSaveFileSize(SaveFileMgr *manager, const char *name) {
    SaveFileRef file;
    InitSaveFileRefByName(&file, name);
    if (IsSaveFileFound(&file) != FALSE) {
        return GetSaveFileRefSize(&file);
    }
    return 0;
}

s32 ReadSaveFile(SaveFileMgr *manager, void *buffer, u32 size, u32 fileNumber) {
    return ReadSaveFileByName(manager, buffer, size, GetSaveFileName(fileNumber));
}

s32 SaveFileMgr::OpenSaveForWrite() {
    s32 status = OpenSaveStore();
    if (status == 5) {
        mOpenState = SAVE_OPEN_NEEDS_FORMAT;
    }
    return status;
}

s32 WriteSaveFileTail(SaveFileMgr *manager, void *buffer, u32 fileNumber) {
    SaveFileRef file;
    InitSaveFileRefByName(&file, GetSaveFileName(fileNumber));
    if (WriteSaveFileRefTail(&file, buffer) != FALSE) {
        return 0;
    }
    return 3;
}

s32 SaveFileMgr::WriteExistingSaveFile(void *data, u32 size, const char *name, u8 holdTail) {
    SaveFileRef file;
    s32 status = OpenSaveForWrite();
    if (status == 0 || status == 1 || status == 5) {
        status = FormatSaveStoreIfNeeded();
        if (status == 0) {
            InitSaveFileRefByName(&file, name);
            DC_FlushRange(data, size);
            if (IsSaveFileFound(&file) != FALSE) {
                if (IsSaveFileReadable(&file) == FALSE) {
                    return 4;
                }
                if (holdTail == 0) {
                    if (WriteSaveFileRef(&file, data, 1) != FALSE) {
                        return 0;
                    }
                    return 3;
                } else {
                    if (WriteSaveFileRefExceptTail(&file, data) != FALSE) {
                        return 0;
                    }
                    return 3;
                }
            } else {
                return 2;
            }
        }
    }
    return status;
}

s32 SaveFileMgr::QueueSaveIfBusy(void *data, u32 size, const char *name, s32 kind) {
    s32 busy = GetSaveStoreStatus(&mStore);
    if (busy == 1) {
        if (AddSaveRequest(data, size, name, kind) != FALSE) {
            return 6;
        }
        return 3;
    } else if (busy == 0) {
        return 0;
    }
    return 3;
}

s32 WriteSaveFile(SaveFileMgr *manager, void *data, u32 size, s32 fileNumber, u8 holdTail) {
    u32 created;
    SaveFileRef file;
    s32 status = manager->QueueSaveIfBusy(data, size, NULL, fileNumber);
    if (status != 0) {
        return status;
    }
    status = manager->WriteExistingSaveFile(data, size, GetSaveFileName(fileNumber), holdTail);
    if (status != 2) {
        return status;
    }
    InitSaveFileRef(&file);
    switch (fileNumber) {
        case 0:
            created = CreateSaveFileRef(&file, gSiskinTsdName, data, size, 2, 0, 1);
            break;
        case 1:
            created = CreateSaveFileRef(&file, gWrenTsdName, data, size, 2, 0, 1);
            break;
        case 2:
            created = CreateSaveFileRef(&file, gHazelTsdName, data, size, 2, 0, 1);
            break;
    }
    if (created != 0) {
        return 0;
    }
    return 3;
}

s32 WriteSaveFileByName(SaveFileMgr *manager, void *data, u32 size, const char *name) {
    s32 status = manager->QueueSaveIfBusy(data, size, name, SAVE_REQUEST_NAMED);
    if (status != 0) {
        return status;
    }
    status = manager->WriteExistingSaveFile(data, size, name, FALSE);
    if (status != 2) {
        return status;
    }
    SaveFileRef file;
    InitSaveFileRef(&file);
    if (CreateSaveFileRef(&file, name, data, size, 1, 0, 1) != FALSE) {
        return 0;
    }
    return 3;
}

s32 EraseHazelSaveFile(SaveFileMgr *manager) {
    return EraseSaveFile(manager, gHazelTsdName);
}

// Starts the next queued write once the card is idle; 6 while writes remain.
u32 AdvanceSaveRequests(SaveFileMgr *manager) {
    switch (GetSaveStoreStatus(&manager->mStore)) {
        case 0: {
            SaveRequest *request = manager->FindSaveRequest();
            if (request != NULL) {
                switch (request->mKind) {
                    case SAVE_REQUEST_NAMED:
                        WriteSaveFileByName(manager, request->mData, request->mSize, request->mName);
                        break;
                    default:
                        WriteSaveFile(manager, request->mData, request->mSize, *(u32 *) request, FALSE);
                        break;
                }
                request->mKind = SAVE_REQUEST_NONE;
                request->mName[0] = 0;
                return 6;
            }
            return 0;
        }
        case 1:
            return 6;
        default:
            return 3;
    }
}

s32 SaveFileMgr::FormatSaveStoreIfNeeded() {
    if (mOpenState == SAVE_OPEN_NEEDS_FORMAT) {
        switch (FormatSaveStore(&mStore)) {
            case 0:
                mOpenState = SAVE_OPEN_READY;
                return 0;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            default:
                mOpenState = SAVE_OPEN_READY;
                return 3;
        }
    }
    return 0;
}

s32 SaveFileMgr::OpenSaveStore() {
    u32 state;
    if (mOpenState == SAVE_OPEN_CLOSED) {
        SaveStoreParams params = {"PKR-059", "a00", 0x1202, 10};
        switch (MountSaveStore(&mStore, &params)) {
            case 0:
                mOpenState = SAVE_OPEN_READY;
                return 0;

            case 2:
                mOpenState = SAVE_OPEN_NEEDS_FORMAT;
                return 1;

            case 6:
                return 5;

            case 4:
                return 4;

            default:
                return 5;
        }
    }
    state = mOpenState;
    switch (state) {
        case SAVE_OPEN_READY:
            return 0;

        default:
            return 1;
    }
}

void SaveFileMgr::ClearSaveRequests() {
    s32 i;
    for (i = 0; i < SAVE_REQUEST_COUNT; i++) {
        mRequests[i].mKind = SAVE_REQUEST_NONE;
        mRequests[i].mName[0] = 0;
    }
}

BOOL SaveFileMgr::AddSaveRequest(void *data, u32 size, const char *name, s32 kind) {
    s32 i;
    for (i = 0; i < SAVE_REQUEST_COUNT; i++) {
        SaveRequest *request = &mRequests[i];
        if (request->mName[0] == 0) {
            request->mKind = kind;
            request->mSize = size;
            request->mData = data;
            if (name != NULL) {
                CopyPaddedString(&mStore, request->mName, name, 28);
            }
            return TRUE;
        }
    }
    return FALSE;
}

SaveRequest *SaveFileMgr::FindSaveRequest() {
    s32 i;
    for (i = 0; i < SAVE_REQUEST_COUNT; i++) {
        SaveRequest *request = &mRequests[i];
        if (request->mKind != SAVE_REQUEST_NONE || request->mName[0] != 0) {
            return request;
        }
    }
    return NULL;
}

u32 GetTouchSubstituteKeyMask(Unk02001af4 *a) {
    if (gGameData->mKeyLayout == 1) {
        return KEY_A;
    }
    return 0;
}

s32 GetTouchOrKeyMask(Unk02001af4 *a) {
    if (gGameData->mKeyLayout == 1) {
        return (KEY_A | KEY_TOUCH);
    }
    return KEY_TOUCH;
}

s32 GetUpKeyMask(Unk02001af4 *a) {
    if (gGameData->mKeyLayout == 1) {
        return KEY_UP;
    }
    return KEY_X;
}

s32 GetDownKeyMask(Unk02001af4 *a) {
    if (gGameData->mKeyLayout == 1) {
        return KEY_DOWN;
    }
    return KEY_B;
}

s32 GetLeftKeyMask(Unk02001af4 *a) {
    if (gGameData->mKeyLayout == 1) {
        return KEY_LEFT;
    }
    return KEY_Y;
}

s32 GetRightKeyMask(Unk02001af4 *a) {
    if (gGameData->mKeyLayout == 1) {
        return KEY_RIGHT;
    }
    return KEY_A;
}

u32 GetBit3KeyMask(Unk02001af4 *a) {
    return KEY_START;
}

s32 GetCyanOutlineKeyMask(Unk02001af4 *a) {
    if (gGameData->mKeyLayout == 1) {
        return (KEY_X | KEY_Y);
    }
    return (KEY_RIGHT | KEY_UP);
}

#pragma thumb off
