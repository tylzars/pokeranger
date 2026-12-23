#pragma once

#include "types.h"

typedef struct WirelessMessage WirelessMessage;

typedef struct WMStatus {
    /* 00 */ u16 mState;
    /* 02 */ u8 mUnk_02[10];
    /* 0c */ u32 mMpFlag;
    /* 10 */ u8 mUnk_10[0x2c];
    /* 3c */ u16 mUnk_3c;
    /* 3e */ u16 mMpRecvBufSize;
    /* 40 */ u8 mUnk_40[6];
    /* 46 */ u16 mUnk_46;
    /* 48 */ u8 mUnk_48[8];
    /* 50 */ u32 mUnk_50;
    /* 54 */ u8 mUnk_54[0x1e];
    /* 72 */ u16 mUnk_72;
    /* 74 */ u8 mUnk_74[8];
    /* 7c */ void *mUnk_7c;
    /* 80 */ u8 mUnk_80[6];
    /* 86 */ u16 mMpReadyBitmap;
    /* 88 */ u8 mUnk_88[0x10];
    /* 98 */ u16 mUnk_98;
    /* 9a */ u8 mUnk_9a[0x1e];
    /* b8 */ u16 mLinkLevel;
    /* ba */ u8 mUnk_ba[0x4];
    /* be */ u8 mUnk_be[0x4];
    /* c2 */ u16 mUnk_c2;
    /* c4 */ u8 mUnk_c4[0x30];
    /* f4 */ u16 mMaxEntry;
    /* f6 */ u8 mUnk_f6[0x4];
    /* fa */ u8 mUnk_fa[0x84];
    // Bit n is set while child n is connected.
    union {
        /* 17e */ u16 mUnk_17e;
        /* 17e */ u16 mConnectedChildren;
    };
    /* 180 */ u8 mUnk_180[4];
    // This station's number: 0 for the parent.
    union {
        /* 184 */ u16 mUnk_184w;
        /* 184 */ u16 mOwnMemberIndex;
    };
    /* 186 */ u8 mUnk_186[0x4];
    /* 18a */ u8 mUnk_18a[0x4];
    /* 18e */ u16 mMpSendSize;
    /* 190 */ u16 mMpRecvSize;
    /* 192 */ u8 mUnk_192[0x62e];
} WMStatus;

// Called with the message of the port; each user reads it through its own view of it (for example data sharing, ROM
// archive, MP link, multiboot).
typedef void (*WirelessPortCallback)(void *portMessage);

typedef struct WMArm9Buf {
    /* 000 */ void *mWM7;
    /* 004 */ WMStatus *mStatusArea;
    /* 008 */ u32 mIndBuf;
    // Set once at initialization, after mStatusArea; only used to place mMessageArea.
    /* 00c */ void *mRequestArea;
    /* 010 */ WirelessMessage *mMessageArea;
    /* 014 */ u16 mDmaNo;
    /* 016 */ u16 mScanOnlyFlag;
    /* 018 */ void (*mCommandCallbacks[0x29])(void *a);
    /* 0bc */ void (*mIndicationCallback)(void *a);
    /* 0c0 */ WirelessPortCallback mPortCallbacks[16];
    /* 100 */ void *mPortCallbackArgs[16];
    /* 140 */ u32 mUnk_140;
    /* 144 */ u16 mUnk_144;
} WMArm9Buf;

typedef struct PortRecvCallback {
    /* 00 */ u16 mCommand;
    /* 02 */ u16 mResultCode;
    /* 04 */ u16 mState;
    /* 06 */ u16 mPort;
    /* 08 */ void *mRecvBuf;
    /* 0c */ void *mData;
    /* 10 */ u16 mLength;
    /* 12 */ u16 mAid;
    /* 14 */ u8 mPeerBytes[6];
    /* 1a */ u16 mSeqNo;
    /* 1c */ void *mArg;
    /* 20 */ u16 mOwnIndex;
    /* 22 */ u8 mUnk_22[2];
    /* 24 */ u8 mSsid[0x18];
} PortRecvCallback;

// The name part of UserGameDetails: mName.
typedef struct UserGameNameBlock {
    /* 00 */ u8 mUnk_00[2];
    /* 02 */ u8 mName[0x14];
    /* 16 */ u8 mUnk_16[0x16];
} UserGameNameBlock;

// The details of a game in a beacon: child count, language and mNameInfo.
typedef struct UserGameDetails {
    /* 00 */ u8 mUnk_00[6];
    /* 06 */ union {
        u8 mUnk_06;
        struct {
            u8 mChildCount : 4;
            u8 mLanguageIndex : 4;
        };
    };
    /* 07 */ union {
        u8 mUnk_07;
        struct {
            u8 mUnk_07_0 : 1;
            u8 mUnk_07_1 : 6;
        };
    };
    /* 08 */ u8 mUnk_08[2];
    /* 0a */ u8 mUnk_0a[4];
    /* 0e */ u8 mUnk_0e[0x28];
    /* 36 */ UserGameNameBlock mNameInfo;
} UserGameDetails;

typedef struct UserGameInfo {
    union {
        struct {
            /* 00 */ u8 mUnk_00[7];
            /* 07 */ u8 mKind;
            /* 08 */ u8 mUnk_08[2];
            /* 0a */ u8 mMemberCount;
            /* 0b */ u8 mUnk_0b[3];
            /* 0e */ UserGameDetails mGameInfoPart;
        };
        struct {
            /* 00 */ u16 mUnk_00_h;
            /* 02 */ u16 mUnk_02_h;
            /* 04 */ u32 mUnk_04_w;
            /* 08 */ u8 mUnk_08_b[0x68];
        };
    };
} UserGameInfo;

typedef struct WMGameInfo {
    /* 00 */ u16 mMagicNumber;
    /* 02 */ u8 mVer;
    /* 03 */ u8 mPlatform;
    /* 04 */ u32 mGgid;
    /* 08 */ u16 mTgid;
    /* 0a */ u8 mUserGameInfoLength;
    /* 0b */ u8 mAttribute;
    /* 0c */ u16 mParentMaxSize;
    /* 0e */ u16 mChildMaxSize;
    /* 10 */ UserGameInfo mUserGameInfo;
} WMGameInfo;

struct WirelessMessage {
    // Command number; 0x80, 0x81 and 0x82 are indications and port messages. Bit 15 marks a ring message as free.
    /* 00 */ u16 mCommand;
    // 0 on success, otherwise an error number.
    /* 02 */ u16 mResultCode;
    /* 04 */ u16 mState;
    /* 06 */ u16 mPort;
    /* 08 */ union {
        struct {
            void *mRecvBuf;
            void *mData;
        };
        struct {
            u16 mReplyState;
            union {
                u16 mBusyRatio;
                u16 mOwnAid;
                u16 mAidBitmap;
                u16 mUnk_0a;
            };
            u16 mUnk_0c;
        };
        struct {
            u8 mUnk_08_b[2];
            u8 mMacAddress[6];
        };
    };
    /* 10 */ u16 mLength;
    /* 12 */ u16 mAid;
    union {
        /* 14 */ u8 mPeerBytes[6];
        struct {
            /* 14 */ u8 mUnk_14[2];
            /* 16 */ u16 mUnk_16;
            /* 18 */ u16 mUnk_18;
        };
    };
    /* 1a */ u16 mSeqNo;
    /* 1c */ void *mArg;
    /* 20 */ u16 mOwnIndex;
    /* 22 */ u8 mUnk_22[2];
    union {
        /* 24 */ u8 mSsid[0x12];
        struct {
            /* 24 */ u8 mUnk_24[8];
            /* 2c */ u16 mUnk_2c;
            /* 2e */ u16 mUnk_2e;
        };
    };
    /* 36 */ u16 mGameInfoLength;
    /* 38 */ WMGameInfo mGameInfo;
};
#ifdef __cplusplus
extern "C" {
#endif

s32 WMi_CheckStateEx(s32 paramNum, ...);
s32 WMi_CheckIdle(void);
s32 WMi_CheckInitialized(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void ReceiveWirelessFifo(u32 tag, WirelessMessage *message, s32 error);

#ifdef __cplusplus
}
#endif

#include "code_020c6ad0.h"

typedef struct WirelessRequestBlock {
    /* 00 */ u16 mId;
    /* 02 */ u8 mUnk_02[2];
    /* 04 */ u32 mParams[0x3f];
} WirelessRequestBlock;
#ifdef __cplusplus
extern "C" {
#endif

WMArm9Buf *GetSystemWork(void);
s32 SendWirelessCommand(u32 id, u16 paramNum, ...);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void WMi_SetCallbackTable(u32 id, void (*callback)(void *));
s32 WM_Finish(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

s32 InitWirelessCore(WMArm9Buf *wmSysBuf, u16 dmaNo, u32 size);

#ifdef __cplusplus
}
#endif

#include "code_020c6950.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 WM_Init(void *wmSysBuf, u16 dmaNo);
u16 WM_GetNextTgid(void);
u16 WM_GetDispersionScanPeriod(void);
u16 WM_GetDispersionBeaconPeriod(void);

#ifdef __cplusplus
}
#endif
