#include "Wireless/wireless_link_and_beacon.h"
#include "Wireless/wireless_state.h"
#include "Wireless/wireless_error_and_state_nops.h"
#include "wireless_library_init_and_messaging.h"
#include "wireless_link_level_and_channels.h"
#include "terminate_by_endless_halt.h"
#include "Wireless/beacon_buffer_invalidate.h"
#include "cache_flush_and_invalidate.h"
#include "Wireless/packet_build_and_check.h"
#include "interrupt_and_copy_declarations.h"
#include "Wireless/packet_header_size.h"
#include "reset_request_and_mac_address.h"
#include "cpu_copy_fill.h"
#include "wireless_function_declarations.h"
#include "wireless_state_connection_and_data_requests.h"
#include "Commu/commu_mode.h"

static void (*gBeaconDebugPrint)(const char *, ...);
static BeaconDownload *gBeaconDownload;

static const char *gBeaconStateNames[10] = {"mywh_SYSSTATE_STOP",         "mywh_SYSSTATE_IDLE",
                                            "mywh_SYSSTATE_SCANNING",     "mywh_SYSSTATE_BUSY",
                                            "mywh_SYSSTATE_CONNECTED",    "mywh_SYSSTATE_DATASHARING",
                                            "mywh_SYSSTATE_KEYSHARING",   "mywh_SYSSTATE_MEASURECHANNEL",
                                            "mywh_SYSSTATE_CONNECT_FAIL", "mywh_SYSSTATE_ERROR"};

enum BeaconTagWord {};

void SetBeaconState(u32 state) {
    if (gBeaconDebugPrint != NULL) {
        gBeaconDebugPrint("%s -> ", gBeaconStateNames[gBeaconDownload->mState]);
    }
    gBeaconDownload->mState = state;
    if (gBeaconDebugPrint != NULL) {
        gBeaconDebugPrint("%s\n", gBeaconStateNames[gBeaconDownload->mState]);
    }
}

void SetBeaconError(s32 errorCode) {
    if (gBeaconDownload->mState - BEACON_STATE_ERROR > 1) {
        gBeaconDownload->mErrorCode = errorCode;
    }
}

BOOL StartBeaconSearch() {
    if (gBeaconDownload->mState == BEACON_STATE_CONNECTED) {
        OS_Terminate();
    }
    SetBeaconState(BEACON_STATE_SCANNING);
    gBeaconDownload->mScanBssidHalves[2] = 0xffff;
    gBeaconDownload->mScanBssidHalves[1] = 0xffff;
    gBeaconDownload->mScanBssidHalves[0] = 0xffff;
    if (!StartBeaconScan()) {
        SetBeaconState(BEACON_STATE_ERROR);
        if (gBeaconDownload->mEventCallback != NULL) {
            gBeaconDownload->mEventCallback(BEACON_EVENT_ERROR);
        }
        return FALSE;
    }
    gBeaconDownload->mReceiveState = BEACON_RECEIVE_SEARCHING;
    if (gBeaconDownload->mEventCallback != NULL) {
        gBeaconDownload->mEventCallback(BEACON_EVENT_SEARCHING);
    }
    return TRUE;
}

// Starts a scan on one channel for a delivery, stepping through the allowed channels.
BOOL StartBeaconScan() {
    if (gBeaconDownload->mState != BEACON_STATE_SCANNING) {
        OS_Terminate();
    }
    u16 allowed = WM_GetAllowedChannel();
    s32 i;
    if (allowed == 0x8000) {
        SetBeaconError(3);
        return FALSE;
    }
    if (allowed == 0) {
        SetBeaconError(22);
        return FALSE;
    }
    u16 *cursor = &gBeaconDownload->mChannelCursor;
    s32 channel = *cursor;
    // A cursor above the channel numbers means no host yet: move on to the next allowed channel.
    if ((u32) channel >= 16) {
        channel -= 16;
        for (i = 0; i < 13; i++) {
            channel = (channel + 1) % 13;
            if (allowed & 1 << channel) {
                break;
            }
        }

        gBeaconDownload->mChannelCursor = channel + 16;
        gBeaconDownload->mScanChannel = channel + 1;
    } else {
        gBeaconDownload->mScanChannel = channel;
    }
    gBeaconDownload->mScanPeriod = 220;
    gBeaconDownload->mScanBuffer = gBeaconDownload->mBeaconBuffer;
    if (gBeaconDownload->mReceiveState == BEACON_RECEIVE_PARENT_CHOSEN) {
        s32 j;
        for (j = 0; j < 6; j++) {
            gBeaconDownload->mScanBssid[j] = gBeaconDownload->mParentMacAddress[j];
        }
    }
    s32 result = StartScan(ReceiveBeaconScanReply, &gBeaconDownload->mScanBuffer);
    if (result != 2) {
        SetBeaconError(result);
        return FALSE;
    }
    return TRUE;
}

// Handles one scan result: takes up a host with the right id and stores the chunk it sends.
void ReceiveBeaconScanReply(WirelessMessage *message) {
    if (message->mResultCode != 0) {
        SetBeaconError(message->mResultCode);
        SetBeaconState(BEACON_STATE_ERROR);
        if (gBeaconDownload->mEventCallback != NULL) {
            gBeaconDownload->mEventCallback(BEACON_EVENT_ERROR);
        }
        return;
    }
    if (gBeaconDownload->mState != BEACON_STATE_SCANNING) {
        if (!StopBeaconScan()) {
            SetBeaconState(BEACON_STATE_ERROR);
            if (gBeaconDownload->mEventCallback != NULL) {
                gBeaconDownload->mEventCallback(BEACON_EVENT_ERROR);
            }
        }
        return;
    }
    switch (message->mReplyState) {
        case 3:
            return;
        case 4:
            break;
        case 5:
            DC_InvalidateRange(gBeaconDownload->mBeaconBuffer, 0xc0);
            if (message->mGameInfoLength < 8 || message->mGameInfo.mGgid != BEACON_GGID) {
                if (gBeaconDebugPrint != NULL) {
                    gBeaconDebugPrint("not my parent ggid (%d != %d)\n", message->mGameInfo.mGgid, BEACON_GGID);
                }
            } else {
                gBeaconDownload->mLinkLevel = message->mAid;
                if (gBeaconDownload->mReceiveState == BEACON_RECEIVE_SEARCHING) {
                    s32 i;
                    ResetBeaconDownload(&message->mGameInfo.mUserGameInfo);
                    for (i = 0; i < 6; i++) {
                        gBeaconDownload->mParentMacAddress[i] = message->mMacAddress[i];
                    }
                    // From now on the scan stays on the channel of this host.
                    gBeaconDownload->mChannelCursor -= 15;
                    if (gBeaconDownload->mEventCallback != NULL) {
                        gBeaconDownload->mEventCallback(BEACON_EVENT_PARENT_FOUND);
                    }
                }
                if (StoreBeaconChunk(&message->mGameInfo.mUserGameInfo)) {
                    gBeaconDownload->mReceiveState = BEACON_RECEIVE_COMPLETE;
                    StopBeaconDownload();
                    return;
                }
            }
            break;
    }
    if (!StartBeaconScan()) {
        SetBeaconState(BEACON_STATE_ERROR);
        if (gBeaconDownload->mEventCallback != NULL) {
            gBeaconDownload->mEventCallback(BEACON_EVENT_ERROR);
        }
    }
}

BOOL StopBeaconScan() {
    s32 result = WM_EndScan(ReceiveBeaconScanEndReply);
    if (result != 2) {
        SetBeaconError(result);
        return FALSE;
    }
    return TRUE;
}

void ReceiveBeaconScanEndReply(WirelessMessage *message) {
    if (message->mResultCode != 0) {
        SetBeaconError(message->mResultCode);
    } else {
        SetBeaconState(BEACON_STATE_IDLE);
    }
}

void ReceiveBeaconEndReply(WirelessMessage *message) {
    if (message->mResultCode != 0) {
        SetBeaconState(10);
    } else {
        SetBeaconState(BEACON_STATE_STOP);
        if (gBeaconDownload->mEventCallback != NULL) {
            gBeaconDownload->mEventCallback(BEACON_EVENT_STOPPED);
        }
    }
}

BOOL StartBeaconRadio() {
    gBeaconDownload->mErrorCode = 0;
    if (InitBeaconRadio()) {
        return TRUE;
    }
    return FALSE;
}

void ReceiveBeaconIndication(WirelessMessage *message) {
    if (message->mResultCode == 8) {
        SetBeaconState(BEACON_STATE_ERROR);
        if (gBeaconDownload->mEventCallback != NULL) {
            gBeaconDownload->mEventCallback(BEACON_EVENT_ERROR);
        }
        OS_Terminate();
    }
}

BOOL InitBeaconRadio() {
    SetBeaconState(BEACON_STATE_BUSY);
    s32 result = WM_Initialize(gBeaconDownload, ReceiveBeaconInitReply, 2);
    if (result != 2) {
        SetBeaconError(result);
        SetBeaconState(10);
        return FALSE;
    }
    return TRUE;
}

void ReceiveBeaconInitReply(WirelessMessage *message) {
    if (message->mResultCode != 0) {
        SetBeaconError(message->mResultCode);
        SetBeaconState(10);
    } else {
        s32 result = SetIndCallback(ReceiveBeaconIndication);
        if (result != 0) {
            SetBeaconError(result);
            SetBeaconState(10);
        } else {
            SetBeaconState(BEACON_STATE_IDLE);
            StartBeaconSearch();
        }
    }
}

BOOL EndBeaconRadio() {
    if (gBeaconDownload->mState != BEACON_STATE_IDLE) {
        OS_Terminate();
    }
    SetBeaconState(BEACON_STATE_BUSY);
    if (WM_End(ReceiveBeaconEndReply) != 2) {
        SetBeaconState(BEACON_STATE_ERROR);
        if (gBeaconDownload->mEventCallback != NULL) {
            gBeaconDownload->mEventCallback(BEACON_EVENT_ERROR);
        }
        return FALSE;
    }
    return TRUE;
}

void StopBeaconDownload() {
    if (gBeaconDownload->mState == BEACON_STATE_IDLE) {
        EndBeaconRadio();
    } else {
        ResetBeaconRadio();
    }
}

BOOL ResetBeaconRadio() {
    SetBeaconState(BEACON_STATE_BUSY);
    s32 result = WM_Reset(ReceiveBeaconResetReply);
    if (result != 2) {
        SetBeaconError(result);
        return FALSE;
    }
    return TRUE;
}

void ReceiveBeaconResetReply(WirelessMessage *message) {
    if (message->mResultCode != 0) {
        SetBeaconState(BEACON_STATE_ERROR);
        SetBeaconError(message->mResultCode);
        if (gBeaconDownload->mEventCallback != NULL) {
            gBeaconDownload->mEventCallback(BEACON_EVENT_ERROR);
        }
    } else {
        SetBeaconState(BEACON_STATE_IDLE);
        EndBeaconRadio();
    }
}

BOOL StartBeaconDownload(u8 *dataBuffer, void (*eventCallback)(u32), u32 workMemory) {
    BeaconDownload *work = (BeaconDownload *) ((workMemory + 31) & ~31);
    gBeaconDownload = work;
    work->mState = BEACON_STATE_STOP;
    gBeaconDownload->mReceiveState = BEACON_RECEIVE_INIT;
    gBeaconDownload->mDataBuffer = dataBuffer;
    gBeaconDownload->mChunkCount = 0;
    gBeaconDownload->mReceivedChunkCount = 0;
    gBeaconDownload->mEventCallback = eventCallback;
    gBeaconDownload->mChannelCursor = 16;
    gBeaconDownload->mHasInfoChunk = FALSE;
    gBeaconDownload->mLinkLevel = -1;
    return StartBeaconRadio();
}

void ResetBeaconDownload(UserGameInfo *info) {
    gBeaconDownload->mHasInfoChunk = FALSE;
    gBeaconDownload->mReceiveState = BEACON_RECEIVE_PARENT_CHOSEN;
    gBeaconDownload->mChecksum = info->mUnk_00_h;
    gBeaconDownload->mDataSize = info->mUnk_04_w;
    BeaconDownload *work = gBeaconDownload;
    work->mChunkCount = (work->mDataSize - 1) / BEACON_CHUNK_SIZE + 1;
    gBeaconDownload->mReceivedChunkCount = 0;
    gBeaconDownload->mMismatchCount = 0;
    s32 i;
    for (i = 0; i < gBeaconDownload->mChunkCount; i++) {
        gBeaconDownload->mChunkReceived[i] = 0;
    }
}

// Stores one chunk of the delivery. TRUE once every chunk has arrived.
BOOL StoreBeaconChunk(UserGameInfo *info) {
    BeaconDownload *work = gBeaconDownload;
    if (work->mChecksum != info->mUnk_00_h || work->mDataSize != info->mUnk_04_w) {
        // Only after many chunks of another delivery does it start over with that one.
        u32 mismatches = work->mMismatchCount++;
        if (mismatches >= 16) {
            ResetBeaconDownload(info);
            if (gBeaconDownload->mEventCallback != NULL) {
                gBeaconDownload->mEventCallback(BEACON_EVENT_DATA_CHANGED);
            }
        } else {
            return FALSE;
        }
    }
    u32 chunk = info->mUnk_02_h;
    if (chunk == BEACON_INFO_CHUNK) {
        MIi_CpuCopy32(info->mUnk_08_b, &gBeaconDownload->mInfoChunk, BEACON_CHUNK_SIZE);
        gBeaconDownload->mHasInfoChunk = TRUE;
    } else {
        gBeaconDownload->mChunkIndex = chunk;
        work = gBeaconDownload;
        if (info->mUnk_02_h >= work->mChunkCount) {
            if (work->mEventCallback != NULL) {
                work->mEventCallback(BEACON_EVENT_ERROR);
            }
            SetBeaconState(BEACON_STATE_ERROR);
        }
        work = gBeaconDownload;
        u8 *flags = work->mChunkReceived;
        if (flags[info->mUnk_02_h] == 0) {
            flags[info->mUnk_02_h] = 1;
            work = gBeaconDownload;
            chunk = info->mUnk_02_h;
            if (chunk == work->mChunkCount - 1) {
                chunk *= BEACON_CHUNK_SIZE;
                MIi_CpuCopy32(info->mUnk_08_b, work->mDataBuffer + chunk, work->mDataSize - chunk);
            } else {
                MIi_CpuCopy32(info->mUnk_08_b, work->mDataBuffer + chunk * BEACON_CHUNK_SIZE, 104);
            }
            gBeaconDownload->mReceivedChunkCount++;
            work = gBeaconDownload;
            if (work->mReceivedChunkCount == work->mChunkCount) {
                if (work->mEventCallback != NULL) {
                    work->mEventCallback(BEACON_EVENT_COMPLETE);
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}

u16 ComputeRotatingChecksum(u16 *data, u32 size) {
    u16 sum = 0;
    u16 i = 0;
    u32 halfCount = size >> 1;
    for (; i < halfCount; i++) {
        sum += data[i];
        sum = (sum << 1) | (sum >> 15);
    }
    return sum;
}

u16 GetReceivedChunkCount() {
    return gBeaconDownload->mReceivedChunkCount;
}

u16 GetDownloadChunkCount() {
    return gBeaconDownload->mChunkCount;
}

u32 GetDownloadSize() {
    return gBeaconDownload->mDataSize;
}

BOOL IsDownloadChecksumOk() {
    u16 sum = ComputeRotatingChecksum((u16 *) gBeaconDownload->mDataBuffer, gBeaconDownload->mDataSize);
    return gBeaconDownload->mChecksum == sum;
}

s32 GetBeaconLinkLevel() {
    return gBeaconDownload->mLinkLevel;
}

u32 GetBeaconDownloadWorkSize() {
    return 0x1300;
}

BeaconInfoChunk *GetBeaconInfoChunk() {
    if (gBeaconDownload->mHasInfoChunk != FALSE) {
        return &gBeaconDownload->mInfoChunk;
    }
    return NULL;
}
