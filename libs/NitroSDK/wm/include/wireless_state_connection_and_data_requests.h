#pragma once

#include "types.h"
#include "wireless_library_init_and_messaging.h"

typedef enum WirelessRequest {
    WIRELESS_REQUEST_ID_POWER_UP_STACK = 0,
    WIRELESS_REQUEST_ID_RESTART = 1,
    WIRELESS_REQUEST_ID_CLOSE_STACK = 2,
    WIRELESS_REQUEST_ID_ACTIVATE = 3,
    WIRELESS_REQUEST_ID_DEACTIVATE = 4,
    WIRELESS_REQUEST_ID_RADIO_ON = 5,
    WIRELESS_REQUEST_ID_RADIO_OFF = 6,
    WIRELESS_REQUEST_ID_CONFIGURE_HOST = 7,
    WIRELESS_REQUEST_ID_OPEN_HOST = 8,
    WIRELESS_REQUEST_ID_CLOSE_HOST = 9,
    WIRELESS_REQUEST_ID_BEGIN_SEARCH = 10,
    WIRELESS_REQUEST_ID_STOP_SEARCH = 11,
    WIRELESS_REQUEST_ID_ENTER_HOST = 12,
    WIRELESS_REQUEST_ID_LEAVE = 13,
    WIRELESS_REQUEST_ID_BEGIN_EXCHANGE = 14,
    WIRELESS_REQUEST_ID_QUEUE_EXCHANGE_DATA = 15,
    WIRELESS_REQUEST_ID_STOP_EXCHANGE = 16,
    WIRELESS_REQUEST_ID_BEGIN_FRAME_MODE = 17,
    WIRELESS_REQUEST_ID_QUEUE_FRAME_DATA = 18,
    WIRELESS_REQUEST_ID_STOP_FRAME_MODE = 19,
    WIRELESS_REQUEST_ID_SET_BASIC_CIPHER_KEY = 20,
    WIRELESS_REQUEST_ID_BEGIN_KEY_SHARE = 21,
    WIRELESS_REQUEST_ID_STOP_KEY_SHARE = 22,
    WIRELESS_REQUEST_ID_SET_HOST_ADVERT = 24,
    WIRELESS_REQUEST_ID_WATCH_BEACONS = 25,
    WIRELESS_REQUEST_ID_SET_TIMEOUT = 29,
    WIRELESS_REQUEST_ID_MEASURE_CHANNEL = 30,
    WIRELESS_REQUEST_ID_SET_JOIN_ALLOWED = 33,
    WIRELESS_REQUEST_ID_SET_EXCHANGE_RATE = 35,
    WIRELESS_REQUEST_ID_BEGIN_SEARCH_CHANNELS = 38,
    WIRELESS_REQUEST_ID_SET_CIPHER_KEY = 39,
    WIRELESS_REQUEST_ID_COUNT = 42,
    WIRELESS_REQUEST_ID_EVENT_REPORT = 0x80,
    WIRELESS_REQUEST_ID_PORT_SENT = 0x81,
    WIRELESS_REQUEST_ID_PORT_DATA = 0x82
} WirelessRequest;

typedef void (*WirelessMessageCallback)(WirelessMessage *);

enum {
    WIRELESS_UNIT_PHASE_DISABLED = 0,
    WIRELESS_UNIT_PHASE_ENABLED = 1,
    WIRELESS_UNIT_PHASE_POWERED_ON = 2,
    WIRELESS_UNIT_PHASE_SCAN_START_EXTRA = 3,
    WIRELESS_UNIT_PHASE_SCANNING = 5,
    WIRELESS_UNIT_PHASE_PARENT_STARTED = 7,
    WIRELESS_UNIT_PHASE_CHILD_CONNECTED = 8,
    WIRELESS_UNIT_PHASE_PARENT_WITH_MP = 9,
    WIRELESS_UNIT_PHASE_CHILD_WITH_MP = 10,
    WIRELESS_UNIT_PHASE_CHILD_WITH_DCF = 11,
};

typedef struct WirelessConnectRequest {
    /* 00 */ u16 mRequestId;
    /* 02 */ u8 mUnk_02[2];
    /* 04 */ u16 *mInfo;
    /* 08 */ u8 mSsid[0x18];
    /* 20 */ u32 mPowerSave;
    /* 24 */ u8 mUnk_24[2];
    /* 26 */ u16 mAuthMode;
} WirelessConnectRequest;

typedef struct ScanParam {
    /* 00 */ void *mScanBuf;
    /* 04 */ u16 mChannel;
    /* 06 */ u16 mMaxChannelTime;
    /* 08 */ u8 mBssid[6];
} ScanParam;

typedef struct WirelessScanRequest {
    /* 00 */ u16 mRequestId;
    /* 02 */ u16 mChannel;
    /* 04 */ void *mScanBuf;
    /* 08 */ u16 mMaxChannelTime;
    /* 0a */ u8 mBssid[6];
} WirelessScanRequest;

#define GAME_INFO_LENGTH_LIMIT 0x70

#define BEACON_PERIOD_MIN 10

#define BEACON_PERIOD_MAX 0x3e8

#define CHANNEL_NUMBER_LIMIT 0xe

// Parent parameters of WM_SetParentParameter.
typedef struct ParentParameter {
    /* 00 */ struct UserGameInfo *mUserGameInfo;
    /* 04 */ u16 mUserGameInfoLength;
    /* 06 */ u8 mUnk_06[2];
    /* 08 */ u32 mGgid;
    /* 0c */ u16 mTgid;
    /* 0e */ u16 mEntryFlag;
    /* 10 */ u16 mMaxEntry;
    /* 12 */ u16 mMultiBootFlag;
    /* 14 */ u16 mKsFlag;
    /* 16 */ u16 mCsFlag;
    /* 18 */ u16 mBeaconPeriod;
    /* 1a */ u8 mUnk_1a[0x18];
    /* 32 */ u16 mChannel;
    /* 34 */ u16 mParentMaxSize;
    /* 36 */ u16 mChildMaxSize;
} ParentParameter;

#ifdef __cplusplus
extern "C" {
#endif

s32 WM_EndScan(WirelessMessageCallback callback);
s32 GetMPReceiveBufferSize(void);
s32 GetMPSendBufferSize(void);
s32 SetPortCallback(u16 port, WirelessMessageCallback callback, void *arg);
s32 SetIndCallback(WirelessMessageCallback callback);
s32 DisconnectWirelessChildren(WirelessMessageCallback callback, u16 aidBitmap);
s32 StartConnectEx(WirelessMessageCallback callback, void *info, void *infoWords, s32 ssid, u16 powerSave);
s32 StartScan(WirelessMessageCallback callback, void *param);
s32 StartParent(WirelessMessageCallback callback);
s32 StartParentEx(WirelessMessageCallback callback, s32 powerSave);
u32 WmCheckParentParameter(const ParentParameter *param);
s32 WM_SetParentParameter(WirelessMessageCallback callback, ParentParameter *pparaBuf);
s32 WM_End(WirelessMessageCallback callback);
s32 WM_Reset(WirelessMessageCallback callback);
s32 WM_Initialize(void *wmSysBuf, WirelessMessageCallback callback, u16 dmaNo);
s32 WM_PowerOff(WirelessMessageCallback callback);
s32 WM_PowerOn(WirelessMessageCallback callback);
s32 WM_Disable(WirelessMessageCallback callback);
s32 WM_Enable(WirelessMessageCallback callback);
s32 SetMPDataToPortEx(WirelessMessageCallback callback, void *b, void *data, u16 size, u16 aidBits, u16 port, u16 g);
s32 StartMPEx(WirelessMessageCallback callback, void *recvBuffer, s32 recvSize, void *sendBuffer, u16 sendSize,
              u16 csOff, u16 g, u32 h, u32 i, u32 j, u32 k);
s32 MeasureChannel(WirelessMessageCallback callback, u16 b, u16 c, u16 channel, u16 e);

#ifdef __cplusplus
}
#endif
