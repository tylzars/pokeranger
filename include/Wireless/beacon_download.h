#pragma once

#include "types.h"
#include "wireless_library_init_and_messaging.h"

#define BEACON_STATE_STOP 0
#define BEACON_STATE_IDLE 1
#define BEACON_STATE_SCANNING 2
#define BEACON_STATE_BUSY 3
#define BEACON_STATE_CONNECTED 4
#define BEACON_STATE_RADIO_ERROR 10
#define BEACON_STATE_ERROR 9
#define BEACON_EVENT_SEARCHING 0
#define BEACON_EVENT_PARENT_FOUND 1
#define BEACON_EVENT_COMPLETE 2
#define BEACON_EVENT_STOPPED 3
#define BEACON_EVENT_ERROR 4
#define BEACON_EVENT_DATA_CHANGED 5
#define BEACON_RECEIVE_INIT 1
#define BEACON_RECEIVE_SEARCHING 2
#define BEACON_RECEIVE_PARENT_CHOSEN 3
#define BEACON_RECEIVE_COMPLETE 4
#define BEACON_GGID 0x179
#define BEACON_CHUNK_SIZE 104
#define BEACON_INFO_CHUNK 0xffff

struct BeaconInfoChunk {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ u8 mDeliveryNumberText[0x28];
    /* 2c */ u16 mDeliveryText[0x1e];
};

// Data that a parent spreads over its beacons, gathered chunk by chunk.
typedef struct BeaconDownload {
    /* 0000 */ u8 pad_0000[0xf00];
    /* 0f00 */ u8 mBeaconBuffer[0xc0];
    /* 0fc0 */ u8 *mScanBuffer;
    /* 0fc4 */ u16 mScanChannel;
    /* 0fc6 */ u16 mScanPeriod;
    union {
        /* 0fc8 */ u8 mScanBssid[6];
        /* 0fc8 */ u16 mScanBssidHalves[3];
    };
    /* 0fce */ u8 pad_0fce[0x12];
    /* 0fe0 */ BeaconInfoChunk mInfoChunk;
    /* 1048 */ BOOL mHasInfoChunk;
    /* 104c */ u32 mState;
    /* 1050 */ s32 mErrorCode;
    /* 1054 */ u16 mReceiveState;
    /* 1056 */ u16 mChecksum;
    /* 1058 */ u16 mChunkCount;
    /* 105a */ u16 mReceivedChunkCount;
    /* 105c */ u32 mDataSize;
    /* 1060 */ u32 mMismatchCount;
    /* 1064 */ s32 mChunkIndex;
    /* 1068 */ s32 mLinkLevel;
    /* 106c */ u8 mParentMacAddress[6];
    /* 1072 */ u16 mChannelCursor;
    /* 1074 */ u8 *mDataBuffer;
    /* 1078 */ void (*mEventCallback)(u32);
    /* 107c */ u8 mChunkReceived[0x284];
} BeaconDownload;

BeaconInfoChunk *GetBeaconInfoChunk();
u32 GetBeaconDownloadWorkSize();
s32 GetBeaconLinkLevel();
BOOL IsDownloadChecksumOk();
u32 GetDownloadSize();
u16 GetDownloadChunkCount();
u16 GetReceivedChunkCount();
u16 ComputeRotatingChecksum(u16 *data, u32 size);
BOOL StoreBeaconChunk(UserGameInfo *info);
void ResetBeaconDownload(UserGameInfo *info);
BOOL StartBeaconDownload(u8 *dataBuffer, void (*eventCallback)(u32), u32 workMemory);
void ReceiveBeaconResetReply(WirelessMessage *message);
BOOL ResetBeaconRadio();
void StopBeaconDownload();
BOOL StopBeaconRadio();
void ReceiveBeaconInitReply(WirelessMessage *message);
BOOL InitBeaconRadio();
void ReceiveBeaconIndication(WirelessMessage *message);
BOOL StartBeaconRadio();
void ReceiveBeaconEndReply(WirelessMessage *message);
void ReceiveBeaconScanEndReply(WirelessMessage *message);
BOOL StopBeaconScan();
void ReceiveBeaconScanReply(WirelessMessage *message);
BOOL StartBeaconScan();
BOOL StartBeaconSearch();
void SetBeaconError(s32 errorCode);
void SetBeaconState(u32 state);
