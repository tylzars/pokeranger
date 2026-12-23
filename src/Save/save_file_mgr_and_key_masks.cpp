#include "Save/save_file_mgr_and_key_masks.h"
#include "Save/save_store.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Menu/menu_screens.h"
#include "Save/save_file_refs.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Mode/game.h"
#include "Input/input_mgr_and_random_player_id.h"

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
                case 0:
                    DC_FlushRange(buffer, size);
                    return SAVE_FILE_RESULT_OK;
                case 3:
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
    if (busy == 1) {
        if (AddSaveRequest(data, size, name, kind) != FALSE) {
            return SAVE_FILE_RESULT_PENDING;
        }
        return SAVE_FILE_RESULT_FAILED;
    } else if (busy == 0) {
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
                return SAVE_FILE_RESULT_PENDING;
            }
            return SAVE_FILE_RESULT_OK;
        }
        case 1:
            return SAVE_FILE_RESULT_PENDING;
        default:
            return SAVE_FILE_RESULT_FAILED;
    }
}

// Marks the store ready even when formatting fails, and returns 3 then, 0 otherwise.
s32 SaveFileMgr::FormatSaveStoreIfNeeded() {
    if (mOpenState == SAVE_OPEN_NEEDS_FORMAT) {
        switch (FormatSaveStore(&mStore)) {
            case 0:
                mOpenState = SAVE_OPEN_READY;
                return SAVE_FILE_RESULT_OK;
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
            case 0:
                mOpenState = SAVE_OPEN_READY;
                return SAVE_FILE_RESULT_OK;

            case 2:
                mOpenState = SAVE_OPEN_NEEDS_FORMAT;
                return SAVE_FILE_RESULT_NEEDS_FORMAT;

            case 6:
                return SAVE_FILE_RESULT_BAD_DATA;

            case 4:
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

u32 GetTouchSubstituteKeyMask(InputState *a) {
    if (gGameData->mKeyLayout == 1) {
        return KEY_A;
    }
    return 0;
}

s32 GetTouchOrKeyMask(InputState *a) {
    if (gGameData->mKeyLayout == 1) {
        return (KEY_A | KEY_TOUCH);
    }
    return KEY_TOUCH;
}

s32 GetUpKeyMask(InputState *a) {
    if (gGameData->mKeyLayout == 1) {
        return KEY_UP;
    }
    return KEY_X;
}

s32 GetDownKeyMask(InputState *a) {
    if (gGameData->mKeyLayout == 1) {
        return KEY_DOWN;
    }
    return KEY_B;
}

s32 GetLeftKeyMask(InputState *a) {
    if (gGameData->mKeyLayout == 1) {
        return KEY_LEFT;
    }
    return KEY_Y;
}

s32 GetRightKeyMask(InputState *a) {
    if (gGameData->mKeyLayout == 1) {
        return KEY_RIGHT;
    }
    return KEY_A;
}

u32 GetBit3KeyMask(InputState *a) {
    return KEY_START;
}

s32 GetCyanOutlineKeyMask(InputState *state) {
    if (gGameData->mKeyLayout == 1) {
        return (KEY_X | KEY_Y);
    }
    return (KEY_RIGHT | KEY_UP);
}

#pragma thumb off
