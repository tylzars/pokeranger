#pragma once

#include "types.h"
#include "wireless_library_init_and_messaging.h"
// mParentState
#define PARENT_STATE_OPENING 1
#define PARENT_STATE_OPEN 2
// No transfer id: a new receive holds it; a send refuses ids above 240.
#define TRANSFER_ID_NONE 254
#define WIRELESS_SCRAMBLED 1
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
#define WIRELESS_ROLE_CHILD 1
#define WIRELESS_ROLE_PARENT 2
#define TRANSFER_MODE_SEND 1
#define TRANSFER_MODE_RECEIVE 2
#define TRANSFER_STATE_READY 0
#define TRANSFER_STATE_WAITING_REPLY 1
#define TRANSFER_STATE_DONE 2
#define TRANSFER_STATE_WAITING_FIRST 3
#define WIRELESS_STATE_DISABLED 1
#define WIRELESS_STATE_ENABLED 2
#define WIRELESS_STATE_BUSY 3
#define WIRELESS_STATE_ERROR 4
#define WIRELESS_STATE_SCANNING 6
#define WIRELESS_STATE_SCAN_ENDED 7
#define WIRELESS_STATE_PARENT_OPEN 8
#define WIRELESS_STATE_CHILD_JOINED 9
#define WIRELESS_STATE_PARENT_LINKED 10
#define WIRELESS_STATE_CHILD_LINKED 11
#define WIRELESS_STATE_FINISHED 12
#define WIRELESS_GGID 0x400131
#define BEACON_GGID 0x179
#define BEACON_CHUNK_SIZE 104
#define BEACON_INFO_CHUNK 0xffff
#define TRANSFER_ID_READY 0xfd
#define WIRELESS_STATE_INIT 0
#define PARENT_SEARCH_SCANNING 1
#define PARENT_SEARCH_CONNECT 2

struct BeaconInfoChunk {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ u8 mDeliveryNumberText[0x28];
    /* 2c */ u16 mDeliveryText[0x1e];
};

void ReceiveEndReply(WirelessMessage *message);

void ReceiveResetReply(WirelessMessage *message);
void ReceivePowerOffReply(WirelessMessage *message);
void ReceivePowerOnReply(WirelessMessage *message);
void ReceivePortMessage(WirelessMessage *message);
void ReceiveTransferData(WirelessMessage *message);
void ReceiveReadyPacket(WirelessMessage *message);
void ReceiveTransferReply(WirelessMessage *message);

struct ScannedBeacon;

void ReceiveMpReply(WirelessMessage *message);
void ReceiveDisconnectReply(WirelessMessage *message);
void StartWirelessRole();
void ReceiveConnectReply(WirelessMessage *message);
void ReceiveScanEndReply(WirelessMessage *message);
void ReceiveScanReply(WirelessMessage *message);
BOOL CheckFoundBeacon(WirelessMessage *message);
void ContinueParentScan();
BOOL AddFoundParent(WirelessMessage *message, ScannedBeacon *beacon);
void ReceiveParentModeReply(WirelessMessage *message);
void ReceiveSetParentReply(WirelessMessage *message);
void ReceiveMeasureReply(WirelessMessage *message);

struct WirelessWordBlock {
    u16 mWords[12];
};

struct WirelessChild {
    /* 0x00 */ u32 mMacTail;
    /* 0x04 */ u16 mMacHead;
    /* 0x06 */ u16 mAid;
    /* 0x08 */ u8 mIsReady;
    /* 0x09 */ u8 mAckRemaining;
    /* 0x0a */ u8 mIsConnected;
    /* 0x0b */ u8 mUnk_0b;
};

struct FoundParentExtra {
    u16 mMacHead;
    u8 mLinkLevel;
    u8 mUnk_03;
};

struct FoundParent {
    /* 0x00 */ u32 mMacTail;
    /* 0x04 */ WirelessWordBlock mFirstWords;
    /* 0x1c */ WirelessWordBlock mSecondWords;
    /* 0x34 */ FoundParentExtra mExtra;
};

// A peer is known by its MAC address, split into the first two and last four bytes.
struct MacTail {
    u32 mBytes;
};

struct MacHead {
    u16 mBytes;
};

struct MacHeadPair {
    u16 mHead;
    u16 mHeadCopy;
};

struct WirelessGameParameter;
struct WirelessPacketView;
struct WirelessPacket;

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
BOOL IsWirelessFinished();
void RequestWirelessEnd();
BOOL HasReadyPeer();
BOOL HasConnectedPeer();
BOOL IsTransferReceiveDone();
BOOL IsTransferSendDone();
void StartTransferReceive(void *buffer);
void StartReadyReceive();
void StartTransferSend(void *data, s32 size, s32 transferId);
u32 GetReadyPeerId(s32 rank);
u32 GetPeerId(u32 index);
u32 CountReadyPeers();
u32 CountPeers();
s32 GetLinkLevelUnlessFinished();
void DisconnectOtherPeers(u32 peerId);
u32 GetChildPeerId(u32 index);
u32 GetReadyChildIndex(u32 rank);
u32 CountReadyChildren();
u32 CountConnectedChildren();
u32 GetParentPeerId(u32 index);
u32 CountFoundParents();
void StartWirelessParent();
void UpdateWireless();
void UpdateWirelessParent();
void UpdateWirelessChild();
void UpdateTransfer();
void UpdateTransferReceive();
void UpdateTransferSend();
u16 InitWireless(WirelessGameParameter *gameParameter, u32 workMemory);
u32 GetWirelessWorkSize();
u32 GetFixedRecvBufferSize();
u32 GetFixedSendBufferSize();
void SendWirelessPacket(WirelessPacket *packet, u32 size, u16 aidBits);
void EnableWirelessIfStopped();
BOOL SetWirelessIndicationCallback();
BOOL ReleaseWireless();
BOOL ResetWireless();
BOOL PowerOffWireless();
BOOL PowerOnWireless();
BOOL StartWirelessMp();
BOOL DisconnectChildren(u16 aidBits);
BOOL ConnectToParent();
BOOL StopParentScan();
BOOL StartParentScan();
BOOL StartWirelessParentMode();
BOOL SetWirelessParentParameter();
BOOL MeasureWirelessChannel(u32 channel);
BOOL DisableWireless();
BOOL EnableWireless();
BOOL SendWirelessData(void *data, u32 size, u16 aidBits);

struct WirelessTag {
    u32 mProtocolId : 8;
    u32 mVersion : 4;
    u32 mScrambleMode : 4;
    u32 mSeedOrMatchId : 16;
};

struct WirelessPacket {
    void BuildPacket(void *data, u32 size, u32 resend, u32 transferId);
    WirelessTag mLinkTag;
    WirelessTag mGameTag;
    u8 mTransferId;
    u8 mResend;
    u16 mCrc;
    u32 mHeaderSize : 8;
    u32 mDataSize : 24;
};

struct ScannedBeacon {
    /* 0x00 */ u8 mUnk_00[4];
    /* 0x04 */ u8 mBssid[0x40];
    /* 0x44 */ u32 mGgid;
    /* 0x48 */ u8 mUnk_48[8];
    /* 0x50 */ WirelessTag mBeaconTags[2];
    /* 0x58 */ WirelessWordBlock mFirstWords;
    /* 0x70 */ WirelessWordBlock mSecondWords;
    /* 0x88 */ u8 mUnk_88[0x38];
};

struct ChildTable {
    /* 0x00 */ WirelessChild mChildren[8];
    /* 0x60 */ u8 mParentState;
    /* 0x61 */ u8 mBestBusyRatio;
    /* 0x62 */ u16 mChannelsToMeasure;
    /* 0x64 */ u8 mBestChannel;
    /* 0x65 */ u8 pad_65[3];
};

struct ParentTable {
    /* 0x000 */ FoundParent mParents[8];
    /* 0x1c0 */ u16 mScanTimer;
    /* 0x1c2 */ u8 mFoundBeaconCount;
    /* 0x1c3 */ u8 pad_1c3_0 : 4;
    /* 0x1c3 */ u8 mSearchState : 4;
};

struct WirelessTransfer {
    /* 0x00 */ void *mBuffer;
    /* 0x04 */ void *mData;
    /* 0x08 */ WirelessPacket *mSendPacket;
    union {
        /* 0x0c */ WirelessPacket *mRecvPacket;
        /* 0x0c */ WirelessPacketView *mRecvPacketView;
        /* 0x0c */ u8 *mRecvBytes;
    };
    /* 0x10 */ u32 mBufferSize;
    /* 0x14 */ u32 mDataSize;
    /* 0x18 */ u8 mMode;
    /* 0x19 */ u8 mState;
    /* 0x1a */ u8 mTimer;
    /* 0x1b */ u8 mRepliesRemaining;
    /* 0x1c */ u8 mTransferId;
};

struct WirelessSession {
    /* 0x00 */ u8 mState;
    /* 0x01 */ u8 mRequestedState;
    /* 0x02 */ u8 mRole;
    /* 0x03 */ u8 mDataPort;
    /* 0x04 */ u32 mGgid;
    /* 0x08 */ u8 pad_08[4];
    /* 0x0c */ u16 mOwnAid;
    /* 0x0e */ u8 pad_0e[2];
    /* 0x10 */ BOOL mIsCallbackSet;
    /* 0x14 */ BOOL mIsConnected;
    /* 0x18 */ BOOL mWasDisconnected;
    /* 0x1c */ BOOL mIsEndResetSent;
    /* 0x20 */ BOOL mIsFinished;
    /* 0x24 */ u32 mScanParameter;
    /* 0x28 */ u32 mBeaconBuffer;
    /* 0x2c */ u32 mSendBufferSize;
    /* 0x30 */ u32 mRecvBufferSize;
    /* 0x34 */ u32 mWmBuffer;
    /* 0x38 */ u32 mSendBuffer;
    /* 0x3c */ u32 mRecvBuffer;
    union {
        /* 0x40 */ WirelessTag mBeaconTags[2];
        /* 0x40 */ u32 mBeaconTagWords[2];
    };
    /* 0x48 */ u16 mFirstWords[12];
    /* 0x60 */ u16 mSecondWords[12];
    /* 0x78 */ u32 mSsid[2];
    /* 0x80 */ u8 pad_80[0x10];
    /* 0x90 */ u8 mRoleTableArea[0x1c4];
    /* 0x254 */ WirelessTransfer mTransfer;
    /* 0x274 */ u8 pad_274[0x10];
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

void ReceiveDisableReply(WirelessMessage *message);

struct MacHead;
struct MacTail;

void ReceiveEnableReply(WirelessMessage *message);
void ReceiveSendDataReply(WirelessMessage *message);
void ReceiveWirelessIndication(WirelessMessage *message);
void SetNextScanChannel();
void InitScanParameter();
void SetBeaconPeriodAndTgid();
BOOL InitChannelMeasure();
u32 TakeMeasureChannel();
void ClearChildConnection(s32 aid);
BOOL ResetIfEndRequested();
MacHead GetMacHead(u8 *address);
MacTail GetMacTail(u8 *address);
void AbortWireless();

struct WirelessScanParameter {
    /* 0x00 */ ScannedBeacon *mScanBuffer;
    /* 0x04 */ u16 mChannel;
    /* 0x06 */ u16 mScanPeriod;
    /* 0x08 */ u8 mBssid0;
    /* 0x09 */ u8 mBssid1;
    /* 0x0a */ u8 mBssid2;
    /* 0x0b */ u8 mBssid3;
    /* 0x0c */ u8 mBssid4;
    /* 0x0d */ u8 mBssid5;
};
