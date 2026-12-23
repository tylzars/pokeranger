#include "Save/save_file_mgr.h"

#define SAVE_OPEN_CLOSED 0
#define SAVE_OPEN_NEEDS_FORMAT 1
#define SAVE_OPEN_READY 2
#define SAVE_REQUEST_NONE 4
#define SAVE_REQUEST_NAMED 3

#pragma thumb on

SaveFileMgr *gSaveFileMgr;

static char gWrenTsdName[] = "wren.tsd";
static char gHazelTsdName[] = "hazel.tsd";
static char gSiskinTsdName[] = "siskin.tsd";

const char *GetSaveFileName(u32 fileNumber) {
    switch (fileNumber) {
        case SAVE_FILE_NUMBER_COMMON:
            return gSiskinTsdName;
        case SAVE_FILE_NUMBER_RESUME:
            return gWrenTsdName;
        case SAVE_FILE_NUMBER_END:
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
    if (status == SAVE_FILE_RESULT_BAD_DATA) {
        manager->mOpenState = SAVE_OPEN_NEEDS_FORMAT;
    }
    if (status == SAVE_FILE_RESULT_OK) {
        InitSaveFileRefByName(&file, name);
        if (IsSaveFileFound(&file) != FALSE) {
            if (GetSaveFileRefSize(&file) > size) {
                return SAVE_FILE_RESULT_NO_DATA;
            }
            switch (ReadSaveFileRef(&file, buffer)) {
                case SAVE_RESULT_OK:
                    DC_FlushRange(buffer, size);
                    return SAVE_FILE_RESULT_OK;
                case SAVE_RESULT_EMPTY_COPY:
                    return SAVE_FILE_RESULT_NO_DATA;
                default:
                    return SAVE_FILE_RESULT_BAD_DATA;
            }
        } else {
            return SAVE_FILE_RESULT_NO_DATA;
        }
    }
    return status;
}

s32 EraseSaveFile(SaveFileMgr *manager, const char *name) {
    SaveFileRef file;
    InitSaveFileRefByName(&file, name);
    if (IsSaveFileFound(&file) != FALSE) {
        if (EraseSaveFileRef(&file) != FALSE) {
            return SAVE_FILE_RESULT_OK;
        }
        return SAVE_FILE_RESULT_FAILED;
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
    if (status == SAVE_FILE_RESULT_BAD_DATA) {
        mOpenState = SAVE_OPEN_NEEDS_FORMAT;
    }
    return status;
}

s32 WriteSaveFileTail(SaveFileMgr *manager, void *buffer, u32 fileNumber) {
    SaveFileRef file;
    InitSaveFileRefByName(&file, GetSaveFileName(fileNumber));
    if (WriteSaveFileRefTail(&file, buffer) != FALSE) {
        return SAVE_FILE_RESULT_OK;
    }
    return SAVE_FILE_RESULT_FAILED;
}

s32 SaveFileMgr::WriteExistingSaveFile(void *data, u32 size, const char *name, u8 holdTail) {
    SaveFileRef file;
    s32 status = OpenSaveForWrite();
    if (status == SAVE_FILE_RESULT_OK || status == SAVE_FILE_RESULT_NEEDS_FORMAT ||
        status == SAVE_FILE_RESULT_BAD_DATA) {
        status = FormatSaveStoreIfNeeded();
        if (status == SAVE_FILE_RESULT_OK) {
            InitSaveFileRefByName(&file, name);
            DC_FlushRange(data, size);
            if (IsSaveFileFound(&file) != FALSE) {
                if (IsSaveFileReadable(&file) == FALSE) {
                    return SAVE_FILE_RESULT_UNREADABLE;
                }
                if (holdTail == 0) {
                    if (WriteSaveFileRef(&file, data, 1) != FALSE) {
                        return SAVE_FILE_RESULT_OK;
                    }
                    return SAVE_FILE_RESULT_FAILED;
                } else {
                    if (WriteSaveFileRefExceptTail(&file, data) != FALSE) {
                        return SAVE_FILE_RESULT_OK;
                    }
                    return SAVE_FILE_RESULT_FAILED;
                }
            } else {
                return SAVE_FILE_RESULT_NO_DATA;
            }
        }
    }
    return status;
}

s32 SaveFileMgr::QueueSaveIfBusy(void *data, u32 size, const char *name, s32 kind) {
    s32 busy = GetSaveStoreStatus(&mStore);
    if (busy == SAVE_RESULT_BUSY) {
        if (AddSaveRequest(data, size, name, kind) != FALSE) {
            return SAVE_FILE_RESULT_PENDING;
        }
        return SAVE_FILE_RESULT_FAILED;
    } else if (busy == SAVE_RESULT_OK) {
        return SAVE_FILE_RESULT_OK;
    }
    return SAVE_FILE_RESULT_FAILED;
}

s32 WriteSaveFile(SaveFileMgr *manager, void *data, u32 size, s32 fileNumber, u8 holdTail) {
    u32 created;
    SaveFileRef file;
    s32 status = manager->QueueSaveIfBusy(data, size, NULL, fileNumber);
    if (status != SAVE_FILE_RESULT_OK) {
        return status;
    }
    status = manager->WriteExistingSaveFile(data, size, GetSaveFileName(fileNumber), holdTail);
    if (status != SAVE_FILE_RESULT_NO_DATA) {
        return status;
    }
    InitSaveFileRef(&file);
    switch (fileNumber) {
        case SAVE_FILE_NUMBER_COMMON:
            created = CreateSaveFileRef(&file, gSiskinTsdName, data, size, 2, 0, 1);
            break;
        case SAVE_FILE_NUMBER_RESUME:
            created = CreateSaveFileRef(&file, gWrenTsdName, data, size, 2, 0, 1);
            break;
        case SAVE_FILE_NUMBER_END:
            created = CreateSaveFileRef(&file, gHazelTsdName, data, size, 2, 0, 1);
            break;
    }
    if (created != 0) {
        return SAVE_FILE_RESULT_OK;
    }
    return SAVE_FILE_RESULT_FAILED;
}

s32 WriteSaveFileByName(SaveFileMgr *manager, void *data, u32 size, const char *name) {
    s32 status = manager->QueueSaveIfBusy(data, size, name, SAVE_REQUEST_NAMED);
    if (status != SAVE_FILE_RESULT_OK) {
        return status;
    }
    status = manager->WriteExistingSaveFile(data, size, name, FALSE);
    if (status != SAVE_FILE_RESULT_NO_DATA) {
        return status;
    }
    SaveFileRef file;
    InitSaveFileRef(&file);
    if (CreateSaveFileRef(&file, name, data, size, 1, 0, 1) != FALSE) {
        return SAVE_FILE_RESULT_OK;
    }
    return SAVE_FILE_RESULT_FAILED;
}

s32 EraseHazelSaveFile(SaveFileMgr *manager) {
    return EraseSaveFile(manager, gHazelTsdName);
}

// Starts the next queued write once the card is idle; 6 while writes remain.
u32 AdvanceSaveRequests(SaveFileMgr *manager) {
    switch (GetSaveStoreStatus(&manager->mStore)) {
        case SAVE_RESULT_OK: {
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
                return SAVE_FILE_RESULT_PENDING;
            }
            return SAVE_FILE_RESULT_OK;
        }
        case SAVE_RESULT_BUSY:
            return SAVE_FILE_RESULT_PENDING;
        default:
            return SAVE_FILE_RESULT_FAILED;
    }
}

// Marks the store ready even when formatting fails, and returns 3 then, 0 otherwise.
s32 SaveFileMgr::FormatSaveStoreIfNeeded() {
    if (mOpenState == SAVE_OPEN_NEEDS_FORMAT) {
        switch (FormatSaveStore(&mStore)) {
            case SAVE_RESULT_OK:
                mOpenState = SAVE_OPEN_READY;
                return SAVE_FILE_RESULT_OK;
            case SAVE_RESULT_BUSY:
            case SAVE_RESULT_WRONG_MAGIC:
            case SAVE_RESULT_EMPTY_COPY:
            case SAVE_RESULT_READ_FAILED:
            case SAVE_RESULT_WRITE_FAILED:
            case SAVE_RESULT_BAD_DATA:
            case SAVE_RESULT_CLOCK_FAILED:
            case SAVE_RESULT_NO_DIRECTORY:
            default:
                mOpenState = SAVE_OPEN_READY;
                return SAVE_FILE_RESULT_FAILED;
        }
    }
    return SAVE_FILE_RESULT_OK;
}

// Returns 0 ready, 1 needs formatting, 4 or 5 mount failed; only a failed mount is tried again.
s32 SaveFileMgr::OpenSaveStore() {
    u32 state;
    if (mOpenState == SAVE_OPEN_CLOSED) {
        SaveStoreParams params = {"PKR-059", "a00", 0x1202, 10};
        switch (MountSaveStore(&mStore, &params)) {
            case SAVE_RESULT_OK:
                mOpenState = SAVE_OPEN_READY;
                return SAVE_FILE_RESULT_OK;

            case SAVE_RESULT_WRONG_MAGIC:
                mOpenState = SAVE_OPEN_NEEDS_FORMAT;
                return SAVE_FILE_RESULT_NEEDS_FORMAT;

            case SAVE_RESULT_BAD_DATA:
                return SAVE_FILE_RESULT_BAD_DATA;

            case SAVE_RESULT_READ_FAILED:
                return SAVE_FILE_RESULT_UNREADABLE;

            default:
                return SAVE_FILE_RESULT_BAD_DATA;
        }
    }
    state = mOpenState;
    switch (state) {
        case SAVE_OPEN_READY:
            return SAVE_FILE_RESULT_OK;

        default:
            return SAVE_FILE_RESULT_NEEDS_FORMAT;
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
                mStore.CopyPaddedString(request->mName, name, 28);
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

#pragma thumb off
