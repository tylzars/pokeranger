#pragma once

#include "types.h"
#include "Sprite/billboard_anim_restart.h"
#include "Camera/map_camera_class.h"
#include "Sound/fgm_handle_class.h"

struct CachedDataFileRef;
struct DataFile;

// One row of the telop table: what is shown, for how long, and which row follows
struct TelopRow {
    /* 00 */ const char *mPath;
    /* 04 */ const char *mDescPrefix;
    // Effect sound at the row's start; 0 (none) in every row of the table
    /* 08 */ s32 mStartFgmId;
    /* 0c */ s32 mShownFgmId;
    /* 10 */ s8 mAnimId;
    /* 11 */ s8 mSecondAnimId;
    /* 12 */ u16 mShowFrameCount;
    /* 14 */ u8 mShrinksIn;
    /* 15 */ s8 mPositionY;
    /* 16 */ s8 mRiseHeight;
    /* 17 */ u8 pad_17[1];
    /* 18 */ s32 mNextId;
};

// Telop: a title or icon shown over play, loaded from telop/ and menu/icon_ files
class Telop {
public:
    Telop(s32 rowId);
    ~Telop();
    void Start(s32 rowId);
    void StartEx(s32 rowId, s32 variant);
    void Draw();
    void Update();
    BOOL IsDone();
    void ReleaseVram();
    void ReleaseData();

    /* 000 */ DataFile *mDataFile;
    /* 004 */ void *mFileData;
    /* 008 */ u32 mFileDataSize;
    /* 00c */ Billboard mBillboard;
    /* 2bc */ Billboard mSecondBillboard;
    /* 56c */ HSN::CameraStd mCamera;
    /* 5b0 */ s32 mScale;
    /* 5b4 */ s32 mAlpha;
    /* 5b8 */ s32 mOffsetYPerFrame;
    /* 5bc */ s32 mOffsetY;
    /* 5c0 */ Vec3 mPosition;
    /* 5cc */ u16 mTimer;
    /* 5ce */ u8 mVariant;
    /* 5cf */ u8 mDone;
    /* 5d0 */ u8 mSecondBillboardVisible;
    /* 5d1 */ u8 mFullyShown;
    /* 5d2 */ u8 pad_5d2[2];
    /* 5d4 */ s32 mId;
    /* 5d8 */ HSN::FgmHandle mFgmHandle;
};

u8 *GetDataFileRefEntryByIndex(CachedDataFileRef *ref, u32 index);
