#include "main/code_02021cc0.h"
#include "main/code_02007048.h"
#include "main/code_0200568c.h"
#include "main/code_020b62ac.h"
#include "main/code_02053f40.h"
#include "main/code_020027b8.h"
#include "main/code_0206facc.h"
#include "main/code_0206fd84.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_020b46d8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b20e8.h"
#include "main/code_0200568c.h"
#include "main/code_020b5bec.h"
#include "main/code_020b494c.h"
#include "main/code_020b132c.h"
#include "main/code_02006fb8.h"
#include "main/code_02007010.h"
#include "main/code_020070c8.h"
#include "main/code_02066774.h"
#include "main/code_0206450c.h"
#include "main/code_02006e80.h"
#include "main/code_02064494.h"
#include "registers.h"
#include "code_020d3510.h"
#include "code_020d339c.h"
#include "main/code_02020478.h"
#include "fixed_vector_math.h"
#include "main/code_020021e8.h"
#include "main/code_02048acc.h"
#include "main/code_02047210.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_020b2bb8.h"
#include "main/code_02066e28.h"
#include "main/code_0201f8d4.h"
#include "main/code_02007818.h"
#include "main/code_0204307c.h"
#include "itcm/code_01ff9ddc.h"
#include "main/code_020b2bd4.h"
#include "main/code_02003260.h"
#include "main/code_020c3d6c.h"
#include "main/code_020346f0.h"
#include "main/code_0206a390.h"
#include "fixed_arctangent.h"
#include "code_020c1504.h"
#include "code_020c1b28.h"
#include "main/code_0206b158.h"
#include "main/code_02001af4.h"
#include "main/code_02001650.h"
#include "main/code_02001afc.h"
#include "main/code_020655e0.h"
#include "main/code_02065658.h"
#include "main/code_0206b4ac.h"
#include "main/code_0206eb08.h"
#include "main/code_0206ec18.h"
#include "main/code_0206efd8.h"
#include "main/code_020b12fc.h"
#include "fixed_vector_math_4.h"
#include "main/code_02065670.h"
#include "main/code_0206efac.h"
#include "main/code_02040018.h"
#include "main/code_0206b98c.h"
#include "main/code_0206e34c.h"
#include "main/code_020621d8.h"
#include "main/code_02021460.h"
#include "itcm/code_01ffa148.h"
#include "main/code_020207ac.h"
#include "main/code_02035760.h"
#include "main/code_020b2bfc.h"
#include "main/code_020b6508.h"
#include "main/code_02020ea8.h"
#include "main/code_020e3ec4.h"

inline void Anchor::LoadNormalAnchor(s32 a) {
    char path[32];
    CachedDataFile *file;
    sprintf(path, "anchor/anchor_%s.dat", func_020e3ec4_inline(a));
    file = mDataFileRef->mFile;
    GetDataFileCache();
    if (file) {
        file->mFlags |= 1;
    }
    LoadEffectBaseFile(this, path);
    file = mDataFileRef->mFile;
    GetDataFileCache();
    if (file) {
        file->mFlags &= ~1;
    }
    mStandDesc = FindEffectBaseEntry(this, "standObjDesc");
    SetBillboardDataAndRestart(this, mStandDesc);
}

static char *gLineDescNames[18] = {
    "normalObjDesc", "kakutouObjDesc", "dokuObjDesc",   "jimenObjDesc",  "hikouObjDesc", "musiObjDesc",
    "iwaObjDesc",    "ghostObjDesc",   "haganeObjDesc", "honooObjDesc",  "mizuObjDesc",  "denkiObjDesc",
    "kusaObjDesc",   "kooriObjDesc",   "espObjDesc",    "dragonObjDesc", "akuObjDesc",   0,
};
static const s32 gLineCameraBounds[4] = {-0xc00, 0xc00, -0x1000, 0x1000};
static const u16 gLineLoopPalette[16] = {0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff,
                                         0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff};

static inline void CopyVecByValue(Vec3 *dest, Vec3 *source) {
    Vec3 copy;
    copy = *source;
    CopyVec(dest, &copy);
}

inline Anchor::Anchor() : EffectBase(0x898, 0) {
    Vec3 v0;
    AllocTextureVram(GetBillboardTexture(this), 0x2800, 0x200);
    SetEffectBasePolygonId(this, 0x15);
    SetEffectBaseAlpha(this, 0x1e);
    LoadNormalAnchor(0);
    SetVec(&v0, 0, 0, 0x800);
    SetBillboardPosition(this, &v0);
}

inline LineFlash::LineFlash() : EffectBase("flash.dat") {
    Vec3 v1;
    GetBillboardTexture(this)->mFlags |= 0x20;
    SetEffectBasePolygonId(this, 0x15);
    SetEffectBaseAlpha(this, 0x1e);
    mStandDesc = FindEffectBaseEntry(this, "standObjDesc");
    mHideDesc = FindEffectBaseEntry(this, "hideObjDesc");
    SetBillboardDataAndRestart(this, mStandDesc);
    SetVec(&v1, 0, 0, 0x800);
    SetBillboardPosition(this, &v1);
}

CaptureLine::CaptureLine()
    : mLineDat(0), mHeadIndex(-1), mPrevHeadIndex(-1), mLength(0), mLengthUnit(0xb000), mLengthLimit(100),
      mLoopIndex(0), mLoopCount(5), mTouchDown(0), mTouchPressed(0), mTouchReleased(0), mLineDropped(0), mPrevTouchX(0),
      mPrevTouchY(0), mTouchMoveLevel(0), mHitStrength(0), mFlashTimer(0), mNoHitTimer(0), mHitScreenPos(0, 0, 0),
      mHitMapPos(0, 0, 0), mNeedsAllAtOnce(0), mMaxCapturedAtOnce(0), mMultiCaptureCount(0), mTotalLength(0),
      mParticleSearchStartIndex(0), mTailPos(0, 0, 0x400), mUnk_dd48(0), mUnk_dd4c(0), mLastEffectPos(-100, -100, 0),
      mUnk_dd5c(0) {
    Vec3 cameraPos;
    Vec3 cameraTarget;
    DataFile dataFile;
    CompressibleFile file;
    s32 i;
    mHikouPointCount = 0;
    mIwaCharge = 0;
    mMusiCharge = 0;
    mMizuVelocity.x = mMizuVelocity.y = mMizuVelocity.z = 0;
    mIwaVelocity.x = mIwaVelocity.y = mIwaVelocity.z = 0;
    mMusiVelocity.x = mMusiVelocity.y = mMusiVelocity.z = 0;
    mQueuedTypeCount = 0;
    mTypeTimerEnabled = 1;
    mAddedLength = 0;
    mTextureScroll = 0;
    mUpdateFrames = 0;
    mTouchFrames = 0;
    mMosaicTimer = 0;
    mUnk_e3b0 = 2;
    mUnk_e3b4 = 3;
    mUnk_e3b8 = 0;
    mUnk_e3bc = 0;
    mUnk_e3c0 = 1;
    mUsePolygonIds = 0;
    mUnk_e3c8 = 4;
    mCamera.mProjectionMode = CAMERA_PROJECTION_ORTHO;
    mCamera.mAspectOrTop = gLineCameraBounds[0];
    mCamera.mBottom = gLineCameraBounds[1];
    mCamera.mFovSinOrLeft = gLineCameraBounds[2];
    mCamera.mFovCosOrRight = gLineCameraBounds[3];
    SetVec(&cameraPos, 0, 0, 0x1000);
    SetCameraPosition(&mCamera, &cameraPos);
    SetVec(&cameraTarget, 0, 0, 0);
    CopyVecByValue(&mCamera.mLookAt, &cameraTarget);
    InitAndOpenFile(&file, "line.dat");
    mLineDat = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
    ReadFileData(&file, mLineDat, 0);
    DC_FlushRange(mLineDat, GetFileDataSize(&file));
    ClearDataFile(&dataFile);
    LoadDataFileData(&dataFile, mLineDat, GetFileDataSize(&file));
    for (i = 0; i < 18; i++) {
        mTypeDescs[i] = gLineDescNames[i] ? (ObjDescEntry *) FindDataFileEntry(&dataFile, gLineDescNames[i]) : 0;
    }
    for (i = 0; i < 18; i++) {
        if (mTypeDescs[i]) {
            UploadVramPalette(&mTextures[i], mTypeDescs[i]->mPalette->mColors, mTypeDescs[i]->mPalette->mSize);
            UploadVramTexture(&mTextures[i], 3, mTypeDescs[i]->mTextures->mPieces->mData,
                              mTypeDescs[i]->mTextures->mPieces->mSize, 0, 0);
        }
    }
    UploadVramPalette(&mTextures[18], gLineLoopPalette, 0x20);
    mTouchY = 0;
    mTouchX = mTouchY;
    func_020d342c(mPoints, 0, 0xc00);
    func_020d342c(mLoopPoints, 0, 0x3c00);
    func_020d342c(mLoops, 0, 100);
    func_020d342c(mLoopedCharacters, 0, 0x78);
    func_020d342c(mRepeatLoopCharacters, 0, 0x78);
    func_020d342c(mParticles, 0, 0x800);
    func_020d342c(&pad_e2c4, 0, 0xec);
    func_020d342c(mKooriPoints, 0, 0xc8);
    for (i = 0; i < 5; i++) {
        mLoops[i].mPointCount = -1;
    }
    mAnchor.mDrawFlags |= 1;
    mLineFlash.mDrawFlags |= 1;
    ((vu8 *) &reg_G2_MOSAIC)[0] = 0;
    reg_G2_BG3CNT |= 0x40;
    mSavedVisiblePlanes = GetMainVisiblePlanes(gModeMgr);
    SetLineType(this, 0, 0, 0);
    if ((file.mStat & 0x10) != 0 ? 1 : 0) {
        FS_CloseFile(&file);
    }
}

static inline Vec3 GetMapViewOrigin(Map *map) {
    Vec3 zero;
    if (map) {
        return map->mUnk_19ec;
    }
    zero.z = 0;
    zero.y = 0;
    zero.x = 0;
    return zero;
}

CaptureLine::~CaptureLine() {
    if (mLineDat) {
        ::operator delete(mLineDat);
    }
    StopLineDrawFgm(this);
}

inline Billboard::~Billboard() {
    DestructTextureVram(&mPaletteBlend);
    DestructTextureVram(&mTexture);
}
inline CaptureNumberMgr::~CaptureNumberMgr() {
    FreeBlock(mMarkFile);
    FreeBlock(mOkFile);
    FreeBlock(mDigitFile);
}

BOOL GetLineHeadScreenPos(CaptureLine *line, s32 *screenPos) {
    s32 width;
    s32 height;
    s32 bottom;
    s32 top;
    s32 pointX;
    s32 pointY;
    if (line->mHeadIndex >= 0) {
        width = (line->mCamera.mProjectionMode == CAMERA_PROJECTION_ORTHO) ? line->mCamera.mFovCosOrRight : 0;
        width -= (line->mCamera.mProjectionMode == CAMERA_PROJECTION_ORTHO) ? line->mCamera.mFovSinOrLeft : 0;
        top = (line->mCamera.mProjectionMode == CAMERA_PROJECTION_ORTHO) ? line->mCamera.mAspectOrTop : 0;
        bottom = (line->mCamera.mProjectionMode == CAMERA_PROJECTION_ORTHO) ? line->mCamera.mBottom : 0;
        height = top - bottom;
        pointX = (s16) line->mPoints[line->mHeadIndex].mX;
        pointY = (s16) line->mPoints[line->mHeadIndex].mY;
        pointX = (pointX - 128) << 5;
        pointY = (96 - pointY) << 5;
        screenPos[0] = FX_DivS32((pointX + (width >> 1)) << 8, width);
        screenPos[1] = FX_DivS32((pointY + (height >> 1)) * 192, height);
        return TRUE;
    }
    return FALSE;
}

BOOL GetLineTailScreenPos(CaptureLine *line, s32 *screenPos) {
    s32 width;
    s32 height;
    s32 bottom;
    s32 top;
    s32 pointX;
    s32 pointY;
    if (line->mHeadIndex >= 0) {
        width = (line->mCamera.mProjectionMode == CAMERA_PROJECTION_ORTHO) ? line->mCamera.mFovCosOrRight : 0;
        width -= (line->mCamera.mProjectionMode == CAMERA_PROJECTION_ORTHO) ? line->mCamera.mFovSinOrLeft : 0;
        top = (line->mCamera.mProjectionMode == CAMERA_PROJECTION_ORTHO) ? line->mCamera.mAspectOrTop : 0;
        bottom = (line->mCamera.mProjectionMode == CAMERA_PROJECTION_ORTHO) ? line->mCamera.mBottom : 0;
        height = top - bottom;
        pointX = (s16) line->mPoints[0].mX;
        pointY = (s16) line->mPoints[0].mY;
        pointX = (pointX - 128) << 5;
        pointY = (96 - pointY) << 5;
        screenPos[0] = FX_DivS32((pointX + (width >> 1)) << 8, width);
        screenPos[1] = FX_DivS32((pointY + (height >> 1)) * 192, height);
        return TRUE;
    }
    return FALSE;
}

Vec3 GetLineTouchMapPos(CaptureLine *line) {
    Vec3 origin;
    Vec3 touchPos;
    origin = GetMapViewOrigin(gMapMgr->mUnk_6f2c);
    SetVec(&touchPos, origin.x + ((line->mTouchX + 8) << 9), 0, origin.z + ((line->mTouchY + 3) << 9));
    return touchPos;
}

inline s32 func_020dc684_inline(s32 a) {
    static const u8 gFlashPaletteNumbers[18] = {0, 0, 1, 0, 2, 0, 0, 3, 0, 4, 5, 6, 7, 8, 9, 0, 10, 0};
    return gFlashPaletteNumbers[a];
}

inline void LineFlash::func_020273bc_inline(s32 a) {
    mPaletteRow = func_020dc684_inline(a);
}

void SetLineType(CaptureLine *line, s32 type, s32 duration, s32 unread) {
    line->mType = type;
    line->mTypeDuration = duration;
    line->mUnk_e204 = unread;
    switch (type) {
        case 0:
            line->mTypeTimer = 0;
            break;
        case 1:
            line->mTypeTimer = duration * 60;
            break;
        case 2:
            line->mTypeTimer = duration * 60;
            break;
        case 3:
            line->mTypeTimer = duration * 60;
            break;
        case 4:
            line->mTypeTimer = duration * 60;
            break;
        case 5:
            line->mTypeTimer = duration * 60;
            break;
        case 6:
            line->mTypeTimer = duration * 60;
            break;
        case 7:
            line->mTypeTimer = duration * 60;
            break;
        case 8:
            line->mTypeTimer = duration * 60;
            break;
        case 9:
            line->mTypeTimer = duration * 60;
            break;
        case 10:
            line->mTypeTimer = duration * 60;
            break;
        case 11:
            line->mTypeTimer = duration * 60;
            break;
        case 12:
            line->mTypeTimer = duration * 60;
            break;
        case 13:
            line->mTypeTimer = duration * 60;
            break;
        case 14:
            line->mTypeTimer = duration;
            break;
        case 15:
            line->mTypeTimer = duration * 60;
            break;
        case 16:
            line->mTypeTimer = duration;
            break;
        case 17:
            line->mTypeTimer = duration;
            break;
    }
    line->mAnchor.LoadNormalAnchor(line->mType);
    line->mLineFlash.func_020273bc_inline(func_02026558(line));
    s32 timer = line->mTypeTimer;
    MenuBase *listener = data_020f4724->mUnk_09c;
    if (listener) {
        listener->func_v16(timer);
    }
}

static inline s32 AddBaseSpeed(s32 speed) {
    return speed + 20;
}

void SpawnYellowLineParticles(CaptureLine *line, Vec3 *mapPos) {
    Vec3 origin;
    s16 screenX;
    s16 screenY;
    s32 zero = 0;
    s32 i;
    origin = GetMapViewOrigin(gMapMgr->mUnk_6f2c);
    screenX = (s16) ((((mapPos->x - origin.x - 0x1000) >> 9) - 128) << 5);
    screenY = (s16) ((((mapPos->z - mapPos->y - origin.z - 0x600) >> 9) - 96) << 5);
    for (i = 0; i < 24; i++) {
        s32 sine;
        s32 velocityX;
        s32 velocityY;
        s32 yAngle;
        RandomState *random = &gMapMgr->mUnk_04;
        s32 xAngle = RandomBelow(random, 0x6488);
        RandomState *yRandom;
        if (xAngle >= 0) {
            sine = gSinCosTable[(((xAngle << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            sine = -gSinCosTable[(((-xAngle << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        sine *= RandomBelow(random, 20) + 20;
        velocityX = (sine << 4) >> 16;
        yRandom = &gMapMgr->mUnk_04;
        yAngle = RandomBelow(yRandom, 0x6488);
        yAngle = (yAngle < 0) ? -yAngle : yAngle;
        velocityY = RandomBelow(yRandom, 20);
        velocityY =
            (gSinCosTable[(((yAngle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * AddBaseSpeed(velocityY) << 4) >> 16;
        if (SpawnLineParticle(line, 10, screenX, screenY, (s16) (velocityX * 2), (s16) (velocityY * 2), 60) == ~zero) {
            break;
        }
    }
}

void SpawnCyanLineParticles(CaptureLine *line, Vec3 *mapPos) {
    Vec3 origin;
    s16 screenX;
    s16 screenY;
    s32 zero = 0;
    s32 i;
    origin = GetMapViewOrigin(gMapMgr->mUnk_6f2c);
    screenX = (s16) ((mapPos->x - origin.x - 0x1000 >> 9) - 128 << 5);
    screenY = (s16) ((mapPos->z - mapPos->y - origin.z - 0x600 >> 9) - 96 << 5);
    for (i = 0; i < 24; i++) {
        s32 sine;
        s16 velocityX;
        s32 velocityY;
        s32 yAngle;
        RandomState *random = &gMapMgr->mUnk_04;
        s32 xAngle = RandomBelow(random, 0x6488);
        RandomState *yRandom;
        if (xAngle >= 0) {
            sine = gSinCosTable[(((xAngle << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            sine = -gSinCosTable[(((-xAngle << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        sine *= RandomBelow(random, 20) + 20;
        velocityX = (s16) (sine >> 12);
        yRandom = &gMapMgr->mUnk_04;
        yAngle = RandomSigned(yRandom, 0x1922);
        yAngle = (yAngle < 0) ? (-yAngle) : (yAngle);
        velocityY = RandomBelow(yRandom, 20);
        velocityY =
            (s16) -
            ((u32) (gSinCosTable[(((yAngle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * AddBaseSpeed(velocityY)) >> 12);
        if (SpawnLineParticle(line, 11, screenX, screenY, velocityX, velocityY * 3, 60) == ~zero) {
            break;
        }
    }
}

// Spawns the effect of a capture line mode number; numbers without one spawn nothing
void SpawnCaptureLineTypeEffect(CaptureLine *captureLine, Unk02003260A *character, Vec3 *position, s32 type, s32 e) {
    s32 effectId = 0;
    switch (type) {
        case 2:
            effectId = 0x163;
            break;
        case 4:
            effectId = 0x164;
            break;
        case 7:
            effectId = 0x165;
            break;
        case 9:
            effectId = 0x166;
            break;
        case 10:
            effectId = 0x167;
            break;
        case 11:
            effectId = 0x168;
            break;
        case 14:
            effectId = 0x169;
            break;
        case 12:
            effectId = 0x16a;
            break;
        case 13:
            effectId = 0x16b;
            break;
        case 16:
            effectId = 0x16c;
            break;
        case 0:
            effectId = 0x16d;
            break;
    }
    if (effectId != 0) {
        func_02023634(captureLine, character, effectId, position, type, e);
    }
}

void RemoveLineCharacter(CaptureLine *line, void *character) {
    s32 i;
    s32 j;
    s32 noLooped = 0;
    Unk02003260A *emptyLooped = NULL;
    s32 noRepeat = 0;
    Unk02003260A *emptyRepeat = NULL;
    LineCharacter *entry;
    LineCharacter *repeatEntry;

    for (i = 0; i < 10; i++) {
        entry = &line->mLoopedCharacters[i];
        if (IsCharacterHandleValid(entry) != 0) {
            s32 current;
            if (IsCharacterHandleValid(entry) != 0) {
                current = (s32) entry->mCharacter.mCharacter;
            } else {
                current = noLooped;
            }
            if ((s32) character == current) {
                SetCharacterHandle(&entry->mCharacter, emptyLooped);
            }
        }
    }
    for (j = 0; j < 10; j++) {
        repeatEntry = &line->mRepeatLoopCharacters[j];
        if (IsCharacterHandleValid(repeatEntry) != 0) {
            s32 repeatCurrent;
            if (IsCharacterHandleValid(repeatEntry) != 0) {
                repeatCurrent = (s32) repeatEntry->mCharacter.mCharacter;
            } else {
                repeatCurrent = noRepeat;
            }
            if ((s32) character == repeatCurrent) {
                SetCharacterHandle(&repeatEntry->mCharacter, emptyRepeat);
            }
        }
    }
}

void RemoveAllLineCharacters(CaptureLine *line) {
    s32 i;
    s32 j;
    Pokemon *noCharacter = NULL;
    Unk02003260A *emptyLooped = NULL;
    Unk02003260A *emptyRepeat = NULL;
    LineCharacter *entry;
    LineCharacter *repeatEntry;
    for (i = 0; i < 10; i++) {
        entry = &line->mLoopedCharacters[i];
        if (IsCharacterHandleValid(entry) != 0) {
            Pokemon *character;
            if (IsCharacterHandleValid(entry) != 0) {
                character = (Pokemon *) entry->mCharacter.mCharacter;
            } else {
                character = noCharacter;
            }
            character->ResetCaptureCount();
            SetCharacterHandle(&entry->mCharacter, emptyLooped);
        }
    }
    for (j = 0; j < 10; j++) {
        repeatEntry = &line->mRepeatLoopCharacters[j];
        if (IsCharacterHandleValid(repeatEntry) != 0) {
            SetCharacterHandle(&repeatEntry->mCharacter, emptyRepeat);
        }
    }
}

s32 GetLineLengthLimit(CaptureLine *line) {
    if (line->mType == 16) {
        return line->mLengthLimit << 1;
    }
    return line->mLengthLimit;
}

#pragma thumb off

void UpdateLineParticles(LineParticle *particles, s32 count) {
    s32 i;
    LineParticle *particle;
    for (i = 0; i < count; i++) {
        switch (particles[i].mKind) {
            case 1:
            case 2:
            case 3:
                particle = &particles[i];
                if (particle->mTimer != 0) {
                    particle->mTimer--;
                    break;
                }
                particle->mSize -= 12;
                if (particle->mSize < 4) {
                    particles[i].mKind = 0;
                    break;
                }
                particle->mX += particle->mVelocityX;
                particle->mY += particle->mVelocityY;
                break;
            case 4:
            case 5:
            case 6:
                particle = &particles[i];
                particle->mSize--;
                if (particle->mSize < 1) {
                    particles[i].mKind = 0;
                    break;
                }
                particle->mX += particle->mVelocityX;
                particle->mY += particle->mVelocityY;
                break;
            case 7:
                particle = &particles[i];
                particle->mTimer--;
                if (particle->mTimer < 1) {
                    particles[i].mKind = 0;
                    break;
                }
                particle->mX += particle->mVelocityX;
                particle->mY += particle->mVelocityY;
                break;
            case 8:
                particle = &particles[i];
                particle->mTimer--;
                if (particle->mTimer < 1) {
                    particles[i].mKind = 9;
                    particle->mVelocityX = -particle->mVelocityX >> 1;
                    particle->mVelocityY = -particle->mVelocityY >> 1;
                    break;
                }
                particle->mX += particle->mVelocityX;
                particle->mY += particle->mVelocityY;
                break;
            case 9:
                particle = &particles[i];
                particle->mSize -= 8;
                if (particle->mSize < 1) {
                    particles[i].mKind = 0;
                    break;
                }
                particle->mX += particle->mVelocityX;
                particle->mY += particle->mVelocityY;
                break;
            case 10:
                particle = &particles[i];
                particle->mSize -= 12;
                if (particle->mSize < 1) {
                    particles[i].mKind = 0;
                    break;
                }
                particle->mAngle += 0x600;
                particle->mX += particle->mVelocityX;
                particle->mY += particle->mVelocityY;
                break;
            case 11:
                particle = &particles[i];
                particle->mSize -= 12;
                if (particle->mSize < 1) {
                    particles[i].mKind = 0;
                    break;
                }
                particle->mAngle += 0x600;
                particle->mX += particle->mVelocityX;
                particle->mY += particle->mVelocityY;
                particle->mVelocityY += 8;
                break;
        }
    }
}

void DrawLineParticles(LineParticle *particles, s32 count, s32 frame) {
    s32 i;
    s32 posX;
    s32 k;
    s32 l;
    s32 m;
    s32 n;
    s32 o;
    s32 p;
    s32 q;
    s32 r;
    s32 s;
    s32 posY;
    s32 size;
    s32 color;
    s32 kind;
    m = (frame << 13 & 0xffff) >> 4 << 1;
    o = ((frame << 13) + 0x5555 & 0xffff) >> 4 << 1;
    n = ((frame << 13) + 0xaaaa & 0xffff) >> 4 << 1;
    reg_G3_TEXIMAGE_PARAM = 0x20000000;
    k = gSinCosTable[m + 1];
    l = gSinCosTable[m];
    p = gSinCosTable[o + 1];
    q = gSinCosTable[o];
    r = gSinCosTable[n + 1];
    s = gSinCosTable[n];
    for (i = 0; i < count; i++) {
        LineParticle *particle;
        kind = particles[i].mKind;
        if (kind == 0) {
            continue;
        }
        if (kind == 1 && particles[i].mTimer != 0) {
            continue;
        }
        particle = &particles[i];
        posX = particle->mX;
        posY = particle->mY;
        size = particle->mSize;
        color = particle->mColor;
        switch (kind) {
            case 4:
            case 5:
            case 6:
                reg_G3_POLYGON_ATTR = 0x031e00c0;
                reg_G3_COLOR = color;
                reg_G3_BEGIN_VTXS = 0;
                reg_G3_VTX_16 = (u16) posX | (u16) (s16) (posY - size) << 16;
                reg_G3_VTX_16 = 0xfc00;
                reg_G3_VTX_XY = (u16) (s16) (posX - size) | (u16) (s16) (posY + size) << 16;
                reg_G3_VTX_XY = (u16) (s16) (posX + size) | (u16) (s16) (posY + size) << 16;
                reg_G3_END_VTXS = 0;
                break;
            case 1:
            case 2:
            case 3:
            case 7:
            case 8:
            case 9:
                reg_G3_POLYGON_ATTR = 0x031e00c0;
                reg_G3_COLOR = color;
                reg_G3_BEGIN_VTXS = 0;
                reg_G3_VTX_16 =
                    (u16) (s16) (posX + (s16) (l * size >> 12)) | (u16) (s16) (posY + (s16) (k * size >> 12)) << 16;
                reg_G3_VTX_16 = 0xfc00;
                reg_G3_VTX_XY =
                    (u16) (s16) (posX + (s16) (q * size >> 12)) | (u16) (s16) (posY + (s16) (p * size >> 12)) << 16;
                reg_G3_VTX_XY =
                    (u16) (s16) (posX + (s16) (s * size >> 12)) | (u16) (s16) (posY + (s16) (r * size >> 12)) << 16;
                reg_G3_END_VTXS = 0;
                break;
            case 10:
            case 11:
                m = (particle->mAngle & 0xffff) >> 4 << 1;
                reg_G3_POLYGON_ATTR = 0x031700c0;
                reg_G3_COLOR = color;
                reg_G3_MTX_PUSH = 0;
                reg_G3_MTX_TRANS = posX;
                reg_G3_MTX_TRANS = posY;
                reg_G3_MTX_TRANS = -1024;
                s32 x = gSinCosTable[m + 1];
                s32 y = gSinCosTable[m];
                MultRotationX(y, x);
                MultRotationY(y, x);
                reg_G3_BEGIN_VTXS = 0;
                reg_G3_VTX_16 = (u16) (s16) -size << 16;
                reg_G3_VTX_16 = 0;
                reg_G3_VTX_XY = (u16) (s16) -size | (u16) size << 16;
                reg_G3_COLOR = 0x7fff;
                reg_G3_VTX_XY = (u16) size | (u16) size << 16;
                reg_G3_END_VTXS = 0;
                reg_G3_MTX_POP = 1;
                break;
        }
    }
}

s32 SpawnLineParticle(CaptureLine *line, s32 kind, s16 posX, s16 posY, s16 velocityX, s16 velocityY, u8 timer) {
    s32 i;
    for (i = line->mParticleSearchStartIndex; i < 128; i++) {
        if (line->mParticles[i].mKind == 0) {
            break;
        }
    }
    line->mParticleSearchStartIndex = i;
    if (i >= 128) {
        return -1;
    }
    line->mParticles[i].mKind = kind;
    line->mParticles[i].mX = posX;
    line->mParticles[i].mY = posY;
    line->mParticles[i].mVelocityX = velocityX;
    line->mParticles[i].mVelocityY = velocityY;
    line->mParticles[i].mTimer = timer;
    switch (kind) {
        case 1:
        case 2:
        case 3:
            line->mParticles[i].mVelocityX >>= 1;
            line->mParticles[i].mVelocityY >>= 1;
            line->mParticles[i].mSize = 192;
            switch (kind) {
                case 1:
                    line->mParticles[i].mColor = 0x7fff;
                    break;
                case 2:
                    line->mParticles[i].mColor = 0x3ff;
                    break;
                case 3:
                    line->mParticles[i].mColor = 0x1f;
                    break;
            }
            break;
        case 4:
        case 5:
        case 6:
            line->mParticles[i].mSize = 64;
            switch (kind) {
                case 4:
                    line->mParticles[i].mColor = 0x7fff;
                    break;
                case 5:
                    line->mParticles[i].mColor = 0x3ff;
                    break;
                case 6:
                    line->mParticles[i].mColor = 0x1f;
                    break;
            }
            break;
        case 7:
        case 8:
            line->mParticles[i].mColor = 0x7fff;
            line->mParticles[i].mSize = 128;
            break;
        case 10:
        case 11:
            line->mParticles[i].mX += velocityX * RandomBelow(&gMapMgr->mUnk_04, 8);
            line->mParticles[i].mY += velocityY * RandomBelow(&gMapMgr->mUnk_04, 8);
            line->mParticles[i].mAngle = NextRandom(&gMapMgr->mUnk_04);
            line->mParticles[i].mSize = RandomBelow(&gMapMgr->mUnk_04, 128) + 256;
            if (kind == 10) {
                line->mParticles[i].mColor = 0x3ff;
            } else {
                line->mParticles[i].mColor = 0x7fe0;
            }
            break;
    }
    return i;
}

void RefreshLineEdgePoints(CaptureLine *line, LinePoint *points, s32 count, s32 halfWidth) {
    s32 i;
    for (i = 0; i < count; i++) {
        SetLineEdgePoints(line, points, i, halfWidth);
    }
}

void RefreshLineLoopDepths(CaptureLine *line) {
    s32 i;
    s32 loop;
    loop = line->mLoopIndex;
    for (i = 0; i < line->mLoopCount; i++) {
        line->mLoops[loop].mDepth = -4096 - (i << 9);
        loop--;
        if (loop < 0) {
            loop = line->mLoopCount - 1;
        }
    }
}

static const u32 data_020dd784[18] = {0, 0, 3, 0, 5, 0, 0, 0, 0, 6, 9, 2, 8, 7, 4, 0, 1, 0};

u32 func_02026558(CaptureLine *captureLine) {
    return data_020dd784[captureLine->mType];
}

// Counts down what is left of the mode, then starts the next queued mode or mode 0
void AdvanceCaptureLineType(CaptureLine *captureLine) {
    s32 i;
    if (captureLine->mType == 0) {
        return;
    }
    if (captureLine->mTypeTimer != 0) {
        if (captureLine->mTypeTimerEnabled != 0) {
            (*(s32 *) &captureLine->mTypeTimer)--;
        }
    }
    if (captureLine->mTypeTimer != 0) {
        return;
    }
    captureLine->mUnk_0178[1].Play(13);
    if (captureLine->mQueuedTypeCount > 0) {
        SetLineType(captureLine, captureLine->mQueuedTypes[0].mUnk_00, captureLine->mQueuedTypes[0].mUnk_04, 0);
        captureLine->mQueuedTypeCount--;
        for (i = 0; i < captureLine->mQueuedTypeCount; i++) {
            captureLine->mQueuedTypes[i].mUnk_00 = captureLine->mQueuedTypes[i + 1].mUnk_00;
            captureLine->mQueuedTypes[i].mUnk_04 = captureLine->mQueuedTypes[i + 1].mUnk_04;
            captureLine->mQueuedTypes[i].mUnk_08 = captureLine->mQueuedTypes[i + 1].mUnk_08;
            captureLine->mQueuedTypes[i].mUnk_0c = captureLine->mQueuedTypes[i + 1].mUnk_0c;
        }
    } else {
        gModeMgr->vfunc_79(0);
        SetLineType(captureLine, 0, 0, 0);
    }
}

#pragma thumb on

void Map::vfunc_61() {}

void Map::vfunc_70(s32 a) {}

void Map::vfunc_60() {}

#pragma thumb off

void BreakCaptureLine(CaptureLine *line) {
    s32 i;
    s32 j;
    s32 k;
    Unk0206a318C effect;
    Unk0206a318C secondEffect;
    Vec3 hitPos;
    LineCharacter *entry;
    LineCharacter *otherEntry;
    SpawnLineHitParticles(line);
    if (line->mHitStrength != 0) {
        hitPos = line->mHitMapPos;
        SetEffectHandle(&effect,
                        SpawnEffect(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0xbb, NULL, &hitPos, NULL, NULL, 0xffff, 0, 0, 6));
        SetEffectHandle(&secondEffect,
                        SpawnEffect(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0xbc, NULL, &hitPos, NULL, NULL, 0xffff, 0, 0, 6));
        for (i = 0; i < line->mHitStrength; i++) {
            gMapMgr->mUnk_6f2c->vfunc_61();
        }
        if (gMapMgr->mUnk_6f2c != NULL) {
            gMapMgr->mUnk_6f2c->vfunc_70(2);
        }
    } else {
        gMapMgr->mUnk_6f2c->vfunc_60();
    }
    SpawnBrokenLineParticles(line);
    for (j = 0; j < 10; j++) {
        entry = &line->mLoopedCharacters[j];
        if (IsCharacterHandleValid(entry) != 0) {
            Pokemon *character;
            if (IsCharacterHandleValid(entry) != 0) {
                character = (Pokemon *) entry->mCharacter.mCharacter;
            } else {
                character = NULL;
            }
            character->ReactToLineBreak();
            character->ResetCaptureCount();
            SetCharacterHandle(&entry->mCharacter, NULL);
        }
    }
    for (k = 0; k < 10; k++) {
        otherEntry = &line->mRepeatLoopCharacters[k];
        if (IsCharacterHandleValid(otherEntry) != 0) {
            SetCharacterHandle(&otherEntry->mCharacter, NULL);
        }
    }
    StartLineBreakFgm(line);
    line->mAnchor.mDrawFlags |= 1;
    line->mLineFlash.mDrawFlags |= 1;
    line->mLength = 0;
    line->mHeadIndex = -1;
}

void SpawnLineHitParticles(CaptureLine *line) {
    s32 kind = 4;
    s16 x;
    s16 y;
    s32 i;
    if (line->mHitStrength > 0) {
        if (line->mHitStrength <= 4) {
            kind = 5;
        } else {
            kind = 6;
        }
    }
    x = (s16) ((line->mHitScreenPos.x - 128) << 5);
    y = (s16) ((line->mHitScreenPos.z - 96) << 5);
    for (i = 0; i < 32; i++) {
        s32 velocity;
        s16 velocityX;
        s32 speed;
        s32 velocityY;
        RandomState *random = &gMapMgr->mUnk_04;
        s32 angle = RandomBelow(random, 0x6488);
        RandomState *otherRandom;
        if (angle >= 0) {
            velocity = gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            velocity = -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        velocity *= RandomBelow(random, 20) + 20;
        velocityX = (s16) (velocity >> 12);
        otherRandom = &gMapMgr->mUnk_04;
        velocityY = RandomBelow(otherRandom, 0x6488);
        velocityY = (velocityY < 0) ? -velocityY : velocityY;
        speed = RandomBelow(otherRandom, 20);
        velocityY = gSinCosTable[(((velocityY << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
        velocityY *= speed + 20;
        if (SpawnLineParticle(line, kind, x, y, velocityX, (s16) (velocityY >> 12), 0) == -1) {
            break;
        }
    }
}

void SpawnBrokenLineParticles(CaptureLine *line) {
    s32 walked = 0;
    s32 side = 0;
    s32 i;
    for (i = 1; i <= line->mHeadIndex; i++) {
        s32 nextLength = walked + line->mPoints[i].mLength;
        if (nextLength >= 0x4000) {
            s32 pos = walked;
            walked = nextLength;
            s32 nextMark = 0x4000;
            s32 startX = (s16) ((line->mPoints[i - 1].mUnk_00_s - 128) << 5);
            s32 startY = (s16) ((line->mPoints[i - 1].mUnk_02_s - 96) << 5);
            s32 endX = (s16) ((line->mPoints[i].mUnk_00_s - 128) << 5);
            s32 endY = (s16) ((line->mPoints[i].mUnk_02_s - 96) << 5);
            s32 angle = FX_Atan2(startX - endX, startY - endY);
            s32 o;
            if (angle >= 0) {
                o = gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                o = -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            s32 p = -(o << 5);
            s32 q = -(gSinCosTable[((((angle < 0 ? -angle : angle) << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] << 5);
            s32 x = startX << 12;
            s32 y = startY << 12;
            angle += 0x1922;
            if ((angle < 0 ? -angle : angle) >= 0x6488) {
                angle = angle % 0x6488;
            }
            if (angle > 0x3244) {
                angle -= 0x6488;
            }
            if (angle <= -0x3244) {
                angle += 0x6488;
            }
            s32 f;
            if (angle >= 0) {
                f = gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                f = -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            s32 r = -(f << 14) >> 12;
            if (angle < 0) {
                angle = -angle;
            }
            s32 s = -(gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] << 14) >> 12;
            s32 kind = 1;
            if (line->mHitStrength > 0) {
                if (line->mHitStrength <= 4) {
                    kind = 2;
                } else {
                    kind = 3;
                }
            }
            s32 c0 = s << 3 >> 12;
            s32 c1 = r << 3 >> 12;
            s32 c2 = -s << 3 >> 12;
            s32 c3 = -r << 3 >> 12;
            while (pos <= nextLength) {
                pos += 0x1000;
                x += p;
                y += q;
                if (pos >= nextMark) {
                    nextMark += 0x4000;
                    walked -= 0x4000;
                    s32 w = line->mHitScreenPos.x - ((x >> 17) + 128);
                    s32 b = line->mHitScreenPos.z - ((y >> 17) + 96);
                    u8 c = (u16) (FX_Sqrt((w * w + b * b) << 12) >> 12) >> 3;
                    if (side != 0) {
                        if (SpawnLineParticle(line, kind, (s16) (x + r >> 12), (s16) (y + s >> 12), (s16) c1, (s16) c0,
                                              c) == -1) {
                            break;
                        }
                    } else {
                        if (SpawnLineParticle(line, kind, (s16) (x - r >> 12), (s16) (y - s >> 12), (s16) c3, (s16) c2,
                                              c) == -1) {
                            break;
                        }
                    }
                    if (side == 0) {
                        side = 1;
                    } else {
                        side = 0;
                    }
                }
            }
        } else {
            walked = nextLength;
        }
    }
}

static inline void func_020253a4_inline(Unk0206a318C *e, EffectEmitter *p) {
    e->mUnk_00 = p;
    if (p != 0) {
        e->mUnk_04 = p->mSerial;
    } else {
        e->mUnk_04 = 0;
    }
}

void func_02025a54(CaptureLine *a) {
    s32 x;
    s32 y;
    a->mTouchPressed = (GetPressedKeys(&gInputMgr->mUnk_54) & 0x4000) ? 1 : 0;
    a->mTouchReleased = (GetReleasedKeys(&gInputMgr->mUnk_54) & 0x4000) ? 1 : 0;
    a->mTouchDown = (GetHeldKeys(&gInputMgr->mUnk_54) & 0x4000) ? 1 : 0;
    y = (s16) gInputMgr->mUnk_54.mTouchY;
    x = (s16) gInputMgr->mUnk_54.mTouchX;
    if (gModeMgr->vfunc_91(x, y) != 0) {
        if (a->mTouchPressed != 0) {
            a->mTouchDown = 0;
            a->mTouchPressed = a->mTouchDown;
        }
    }
    if (data_020f4724->mUnk_204 <= 0) {
        a->mTouchDown = 0;
        a->mTouchPressed = a->mTouchDown;
    }
    if (a->mTouchDown != 0 && x >= 0 && x <= 255 && y >= 0 && y <= 191) {
        a->mTouchX = x;
        a->mTouchY = y;
    }
    if (a->mTouchDown != 0 && a->mTouchPressed == 0) {
        a->mTouchFrames++;
        return;
    }
    a->mTouchFrames = 0;
}

void func_02025858(CaptureLine *a) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (a->mLoops[i].mPointCount > 0) {
            switch (a->mLoops[i].mState) {
                case 0:
                    a->mLoops[i].mState = a->mLoops[i].mState + 1;
                    break;
                case 1:
                    a->mLoops[i].mHalfWidth += 0x2000;
                    if (a->mLoops[i].mHalfWidth >= 0xc000) {
                        a->mLoops[i].mState++;
                    }
                    RefreshLineEdgePoints(a, a->mLoopPoints[i], a->mLoops[i].mPointCount, a->mLoops[i].mHalfWidth);
                    a->mLoopPoints[i][a->mLoops[i].mPointCount] = a->mLoopPoints[i][0];
                    break;
                case 2:
                    a->mLoops[i].mHalfWidth -= 0x2000;
                    if (a->mLoops[i].mHalfWidth <= 0x4000) {
                        a->mLoops[i].mState++;
                    }
                    RefreshLineEdgePoints(a, a->mLoopPoints[i], a->mLoops[i].mPointCount, a->mLoops[i].mHalfWidth);
                    a->mLoopPoints[i][a->mLoops[i].mPointCount] = a->mLoopPoints[i][0];
                    break;
                case 3:
                    a->mLoops[i].mBrightness -= 0x30000;
                    if (a->mLoops[i].mBrightness <= 0x100000) {
                        a->mLoops[i].mState++;
                    }
                    break;
                default:
                    a->mLoops[i].mPointCount = -1;
                    break;
            }
        }
    }
}

void func_020257e8(Unk02024a4c *a, Unk020655e0 *b) {
    Vec3 v;
    Vec3 *p;
    if (GetHitEffectAliveFrames((Unk020655e0 *) a) >= 60) {
        if (GetHitEffectId(b) == 138) {
            p = &a->mUnk_0c;
            SetVec(&v, -p->x, -p->y, -p->z);
            a->mUnk_0c.x = v.x;
            a->mUnk_0c.y = v.y;
            a->mUnk_0c.z = v.z;
        }
    }
}

void func_020254e8(CaptureLine *a) {
    s32 x = a->mTouchX;
    s32 y = a->mTouchY;
    Unk0206a318C t;
    Vec3 w;
    Vec3 d;
    Vec3 v;
    s32 m;
    v = GetLineTouchMapPos(a);
    w.x = v.x;
    w.y = v.y;
    w.z = v.z;
    if (a->mType == 10) {
        if (a->mHeadIndex >= 1) {
            SetVec(&d, (x - (s16) a->mPoints[a->mHeadIndex - 1].mX) << 9, 0,
                   (y - (s16) a->mPoints[a->mHeadIndex - 1].mY) << 9);
            m = VEC_Mag(&d);
            if (m > 0) {
                if (m < 0x800) {
                    m = 0x800;
                }
                ResizeVec(&d, m);
            }
            CopyVec(&a->mMizuVelocity, &d);
        }
        if (a->mTouchPressed != 0) {
            w.y += GetEffectBaseHitExtent(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x156);
            SetEffectHandle(&t, SpawnEffect(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x156, 0, &w, 0, 0, 0xffff, 0x44, 0, 6));
            a->mMizuEffect.mUnk_00 = t.mUnk_00;
            a->mMizuEffect.mUnk_04 = t.mUnk_04;
            if (IsEffectAlive(&a->mMizuEffect)) {
                SetEffectHitCallbackBySerial(&gMapMgr->mUnk_6f2c->mUnk_19b0, &a->mMizuEffect, func_020257e8);
                SetEffectUniformScale(&a->mMizuEffect, 0x4cc);
            }
        } else if (a->mTouchDown != 0) {
            if (IsEffectAlive(&a->mMizuEffect)) {
                if (IsEffectFinishing(&a->mMizuEffect)) {
                    func_020253a4_inline(&a->mMizuEffect, 0);
                } else if (a->mHeadIndex >= 0) {
                    SetEffectPos(&a->mMizuEffect, &w);
                    m = GetEffectScaleX(&a->mMizuEffect) + 0x5b;
                    if (m > 0x2000) {
                        m = 0x2000;
                    }
                    SetEffectUniformScale(&a->mMizuEffect, m);
                } else {
                    RequestEffectFinish(&a->mMizuEffect);
                    func_020253a4_inline(&a->mMizuEffect, 0);
                }
            }
        } else {
            func_020253a4(a, &w, &a->mMizuVelocity);
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    } else {
        func_020253a4(a, &w, &a->mMizuVelocity);
    }
    func_020248b8(a, a->mMizuBursts, 6);
}

void func_020253a4(CaptureLine *a, Vec3 *b, Vec3 *c) {
    s32 r;
    Unk0206a318C t;
    if (IsEffectAlive(&a->mMizuEffect)) {
        if (IsEffectFinishing(&a->mMizuEffect)) {
            func_020253a4_inline(&a->mMizuEffect, 0);
        } else {
            r = GetEffectScaleX(&a->mMizuEffect);
            StopEffectBySerial(&gMapMgr->mUnk_6f2c->mUnk_19b0, &a->mMizuEffect);
            func_020253a4_inline(&a->mMizuEffect, 0);
            b->y += GetEffectBaseHitExtent(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x157);
            func_020248fc(&t, a, 0x157, b, a->mMizuBursts, 6, c, 0x44);
            if (IsEffectAlive(&t)) {
                SetEffectUniformScale(&t, r);
            }
        }
    }
}

void func_02025140(CaptureLine *a) {
    s32 i;
    s32 m;
    Unk0206a318C t;
    Vec3 d;
    Vec3 w;
    Vec3 v;
    s32 x = a->mTouchX;
    s32 y = a->mTouchY;
    if (a->mType == 6) {
        if (a->mTouchDown != 0 && a->mHeadIndex >= 1) {
            if (a->mPrevHeadIndex != a->mHeadIndex) {
                SetVec(&d, (x - (s16) a->mPoints[a->mHeadIndex - 1].mX) << 9, 0,
                       (y - (s16) a->mPoints[a->mHeadIndex - 1].mY) << 9);
                m = VEC_Mag(&d);
                if (m > 0) {
                    a->mIwaCharge += m;
                    if (a->mIwaCharge > 0x5000) {
                        a->mIwaCharge = 0x4000;
                    }
                    if (m > 0x1000) {
                        m = 0x1000;
                    }
                    if (m < 0x800) {
                        m = 0x800;
                    }
                    ResizeVec(&d, m);
                    CopyVec(&a->mIwaVelocity, &d);
                }
            } else {
                a->mIwaCharge -= 0x1000;
                if (a->mIwaCharge < 0) {
                    a->mIwaCharge = 0;
                }
            }
        } else {
            if (a->mTouchReleased != 0 && a->mIwaCharge >= 0x4000) {
                for (i = 0; i < 6; i++) {
                    if (IsEffectAlive(&a->mIwaEffects[i]) == 0) {
                        v = GetLineTouchMapPos(a);
                        w.x = v.x;
                        w.y = v.y;
                        w.z = v.z;
                        w.y += GetEffectBaseHitExtent(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x86);
                        SetEffectHandle(&t, SpawnEffect(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x86, 0, &w, &a->mIwaVelocity,
                                                        0, 0xffff, 4, 0, 6));
                        a->mIwaEffects[i].mUnk_00 = t.mUnk_00;
                        a->mIwaEffects[i].mUnk_04 = t.mUnk_04;
                        break;
                    }
                }
            }
            a->mIwaCharge = 0;
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    } else {
        a->mIwaCharge = 0;
    }
}

void func_02024edc(CaptureLine *a) {
    s32 i;
    s32 m;
    Unk0206a318C t;
    Vec3 d;
    Vec3 w;
    Vec3 v;
    s32 x = a->mTouchX;
    s32 y = a->mTouchY;
    if (a->mType == 5) {
        if (a->mTouchDown != 0 && a->mHeadIndex >= 1) {
            if (a->mPrevHeadIndex != a->mHeadIndex) {
                SetVec(&d, (x - (s16) a->mPoints[a->mHeadIndex - 1].mX) << 9, 0,
                       (y - (s16) a->mPoints[a->mHeadIndex - 1].mY) << 9);
                m = VEC_Mag(&d);
                if (m > 0) {
                    a->mMusiCharge += m;
                    if (a->mMusiCharge > 0x5000) {
                        a->mMusiCharge = 0x4000;
                    }
                    if (m > 0x1000) {
                        m = 0x1000;
                    }
                    if (m < 0x800) {
                        m = 0x800;
                    }
                    ResizeVec(&d, m);
                    CopyVec(&a->mMusiVelocity, &d);
                }
            } else {
                a->mMusiCharge -= 0x1000;
                if (a->mMusiCharge < 0) {
                    a->mMusiCharge = 0;
                }
            }
        } else {
            if (a->mTouchReleased != 0 && a->mMusiCharge >= 0x4000) {
                for (i = 0; i < 6; i++) {
                    if (IsEffectAlive(&a->mMusiEffects[i]) == 0) {
                        v = GetLineTouchMapPos(a);
                        w.x = v.x;
                        w.y = v.y;
                        w.z = v.z;
                        w.y += GetEffectBaseHitExtent(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x85);
                        SetEffectHandle(&t, SpawnEffect(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x85, 0, &w, &a->mMusiVelocity,
                                                        0, 0xffff, 4, 0, 6));
                        a->mMusiEffects[i].mUnk_00 = t.mUnk_00;
                        a->mMusiEffects[i].mUnk_04 = t.mUnk_04;
                        break;
                    }
                }
            }
            a->mMusiCharge = 0;
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    } else {
        a->mMusiCharge = 0;
    }
}

void func_02024d84(CaptureLine *a, Vec3 *b) {
    s32 i;
    Vec3 v;
    Unk0206a318C t;
    v.x = b->x;
    v.y = b->y;
    v.z = b->z;
    for (i = 0; i < 4; i++) {
        if (IsEffectAlive(&a->mGhostEffects[i].mEffect) == 0) {
            v.y += GetEffectBaseHitExtent(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x87);
            SetEffectHandle(&t, SpawnEffect(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x87, 0, &v, 0, 0, 0xffff, 4, 0, 6));
            a->mGhostEffects[i].mEffect.mUnk_00 = t.mUnk_00;
            a->mGhostEffects[i].mEffect.mUnk_04 = t.mUnk_04;
            if (IsEffectAlive(&a->mGhostEffects[i].mEffect)) {
                CopyVec(&a->mGhostEffects[i].mWanderPos, &v);
                a->mGhostEffects[i].mTimer = 600;
                a->mGhostEffects[i].mUnk_00 = 0;
                break;
            }
        }
    }
}

static inline s32 func_02024a4c_inline2(const Vec3 *w, const Vec3 *t) {
    s32 x = w->x - t->x;
    s32 z = w->z - t->z;
    return FX_Sqrt(MUL_FIXED12_NO_ROUND(x, x) + MUL_FIXED12_NO_ROUND(z, z));
}
void func_02024a4c(CaptureLine *a) {
    s32 i;
    s32 s;
    s32 m;
    s32 v1;
    Vec3 *q;
    for (i = 0; i < 4; i++) {
        if (IsEffectAlive(&a->mGhostEffects[i].mEffect)) {
            s = 0;
            q = GetEffectPos(&a->mGhostEffects[i].mEffect);
            if (q) {
                Vec3 t = *q;
                Vec3 o;
                a->mGhostEffects[i].mTimer--;
                if (a->mGhostEffects[i].mTimer <= 0) {
                    s = 1;
                } else {
                    if (func_02024a4c_inline2(&a->mGhostEffects[i].mWanderPos, &t) < 0x800) {
                        Vec3 g;
                        g = func_02024a4c_inline();
                        s32 x = RandomBelow(&gMapMgr->mUnk_04, 256);
                        m = RandomBelow(&gMapMgr->mUnk_04, 192);
                        SetVec(&o, g.x + ((x + 8) << 9), 0, g.z + ((m + 3) << 9));
                        CopyVec(&a->mGhostEffects[i].mWanderPos, &o);
                    }
                    v1 = FX_Atan2(t.x - a->mGhostEffects[i].mWanderPos.x, t.z - a->mGhostEffects[i].mWanderPos.z);
                    if (v1 >= 0) {
                        m = gSinCosTable[(((v1 << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        m = -gSinCosTable[(((-v1 << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    t.x += -(m << 8) >> 12;
                    if (v1 < 0) {
                        v1 = -v1;
                    }
                    t.z += -(gSinCosTable[(((v1 << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] << 8) >> 12;
                    SetEffectPos(&a->mGhostEffects[i].mEffect, &t);
                }
            }
            if (s != 0) {
                if (IsEffectAlive(&a->mGhostEffects[i].mEffect)) {
                    StopEffectBySerial(&gMapMgr->mUnk_6f2c->mUnk_19b0, &a->mGhostEffects[i].mEffect);
                }
                func_020253a4_inline(&a->mGhostEffects[i].mEffect, 0);
            }
        }
    }
    if (a->mType == 7) {
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
}

void func_020248fc(Unk0206a318C *a, CaptureLine *b, s32 c, Vec3 *d, AgedEffect *e, s32 f, Vec3 *g, u16 h) {
    s32 i;
    s32 j;
    s32 k;
    Unk0206a318C q;
    SetEffectHandle(a, 0);
    j = -1;
    k = -1;
    for (i = 0; i < f; i++) {
        if (IsEffectAlive(&e[i].mEffect) == 0) {
            break;
        }
        if (e[i].mFrames > k) {
            j = i;
            k = e[i].mFrames;
        }
    }
    if (i >= f && j >= 0) {
        StopEffectBySerial(&gMapMgr->mUnk_6f2c->mUnk_19b0, &e[j].mEffect);
        i = j;
    }
    if (i < f) {
        SetEffectHandle(&q, SpawnEffect(&gMapMgr->mUnk_6f2c->mUnk_19b0, c, 0, d, g, 0, 0xffff, h, 0, 6));
        a->mUnk_00 = q.mUnk_00;
        a->mUnk_04 = q.mUnk_04;
        e[i].mEffect.mUnk_00 = a->mUnk_00;
        e[i].mEffect.mUnk_04 = a->mUnk_04;
        e[i].mFrames = 0;
    }
}

void func_020248b8(CaptureLine *a, AgedEffect *b, s32 c) {
    s32 i;
    for (i = 0; i < c; i++) {
        if (IsEffectAlive(&b[i].mEffect)) {
            b[i].mFrames++;
        }
    }
}

void func_020247a8(CaptureLine *a) {
    if (a->mType == 12) {
        if (a->mTouchDown != 0 && a->mPrevHeadIndex != a->mHeadIndex) {
            s16 x = a->mTouchX;
            s16 y = a->mTouchY;
            s32 v1 = a->mLastEffectPos.y - y;
            s32 v2 = a->mLastEffectPos.x - x;
            if (FX_Sqrt((v2 * v2 + v1 * v1) << 12) >= 0x10000) {
                Vec3 w;
                Vec3 v;
                Unk0206a318C u;
                a->mLastEffectPos.x = x;
                a->mLastEffectPos.y = y;
                v = GetLineTouchMapPos(a);
                w = v;
                func_020248fc(&u, a, 0x8c, &w, a->mKusaEffects, 8, 0, 4);
            }
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
    func_020248b8(a, a->mKusaEffects, 8);
}

void func_02024698(CaptureLine *a) {
    if (a->mType == 3) {
        if (a->mTouchDown != 0 && a->mPrevHeadIndex != a->mHeadIndex) {
            s16 x = a->mTouchX;
            s16 y = a->mTouchY;
            s32 v1 = a->mLastEffectPos.y - y;
            s32 v2 = a->mLastEffectPos.x - x;
            if (FX_Sqrt((v2 * v2 + v1 * v1) << 12) >= 0x10000) {
                Vec3 w;
                Vec3 v;
                Unk0206a318C u;
                a->mLastEffectPos.x = x;
                a->mLastEffectPos.y = y;
                v = GetLineTouchMapPos(a);
                w = v;
                func_020248fc(&u, a, 0x83, &w, a->mJimenEffects, 10, 0, 4);
            }
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
    func_020248b8(a, a->mJimenEffects, 10);
}

void func_02024550(CaptureLine *a) {
    if (a->mType == 2) {
        if (a->mTouchDown != 0 && a->mPrevHeadIndex != a->mHeadIndex) {
            s16 x = a->mTouchX;
            s16 y = a->mTouchY;
            s32 v1 = a->mLastEffectPos.y - y;
            s32 v2 = a->mLastEffectPos.x - x;
            if (FX_Sqrt((v2 * v2 + v1 * v1) << 12) >= 0x10000) {
                Vec3 w;
                Vec3 v;
                Unk0206a318C u;
                a->mLastEffectPos.x = x;
                a->mLastEffectPos.y = y;
                v = GetLineTouchMapPos(a);
                w = v;
                w.y += GetEffectBaseHitExtent(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x151);
                func_020248fc(&u, a, 0x151, &w, a->mDokuEffects, 8, 0, 4);
            }
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
    func_020248b8(a, a->mDokuEffects, 8);
}

void func_020242a0(CaptureLine *a) {
    s16 x = a->mTouchX;
    s16 y = a->mTouchY;
    if (a->mType == 4) {
        if (a->mTouchDown != 0 && a->mHeadIndex >= 1) {
            if (a->mPrevHeadIndex != a->mHeadIndex) {
                a->mHikouPointCount++;
            }
            if (a->mHikouPointCount >= 4) {
                LinePoint *k;
                Vec3 v;
                s32 m;
                a->mHikouPointCount = 0;
                k = (LinePoint *) ((u8 *) &((LinePoint *) a)[a->mHeadIndex - 1] + 0x400);
                SetVec(&v, (x - k->mUnk_00_s) << 9, 0, (y - k->mUnk_02_s) << 9);
                m = VEC_Mag(&v);
                if (m > 0) {
                    EffectControl *p;
                    s32 i;
                    a->mLastEffectPos.x = x;
                    a->mLastEffectPos.y = y;
                    if (m > 0x1000) {
                        m = 0x1000;
                    }
                    if (m < 0x800) {
                        m = 0x800;
                    }
                    ResizeVec(&v, m);
                    p = FindFirstEffectByIdOwner(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x84, 0);
                    while (p != 0) {
                        SetEffectSteerDirection(p, &v, 0x1000U / (((u32) p->mUnk_334 + 1) << 4));
                        p = FindNextEffectByIdOwner(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x84, 0);
                    }
                    for (i = 0; i < 6; i++) {
                        if (IsEffectAlive(&a->mHikouEffects[i]) == 0) {
                            Vec3 z;
                            Vec3 w;
                            Unk0206a318C u;
                            w = GetLineTouchMapPos(a);
                            z = w;
                            z.y += GetEffectBaseHitExtent(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x84);
                            SetEffectHandle(
                                &u, SpawnEffect(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x84, 0, &z, &v, 0, 0xffff, 4, 0, 6));
                            a->mHikouEffects[i].mUnk_00 = u.mUnk_00;
                            a->mHikouEffects[i].mUnk_04 = u.mUnk_04;
                            break;
                        }
                    }
                }
            }
        } else {
            a->mHikouPointCount = 0;
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    } else {
        a->mHikouPointCount = 0;
    }
}

void func_02024278(CaptureLine *a) {
    if (a->mType == 1) {
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
}

void func_02024244(CaptureLine *a) {
    if (a->mType == 15) {
        a->mNoHitTimer = 10;
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
}

void func_0202421c(CaptureLine *a) {
    if (a->mType == 11) {
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
}

void func_02024114(CaptureLine *a) {
    if (a->mType == 9) {
        if (a->mTouchDown != 0 && a->mPrevHeadIndex != a->mHeadIndex) {
            s32 v2 = a->mLastEffectPos.x - a->mTouchX;
            s32 v1 = a->mLastEffectPos.y - a->mTouchY;
            if (FX_Sqrt((v2 * v2 + v1 * v1) << 12) >= 0x18000) {
                Vec3 w;
                Vec3 v;
                Unk0206a318C u;
                v = GetLineTouchMapPos(a);
                w = v;
                func_020248fc(&u, a, 0x162, &w, a->mHonooEffects, 10, 0, 4);
            }
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
    func_020248b8(a, a->mHonooEffects, 10);
}

void func_02023fc8(CaptureLine *a) {
    if (a->mType == 13) {
        s16 x = a->mTouchX;
        s16 y = a->mTouchY;
        s32 f = 0;
        if (a->mTouchDown != 0) {
            if (a->mPrevHeadIndex != a->mHeadIndex) {
                s32 v1 = a->mLastEffectPos.x - x;
                s32 v2 = a->mLastEffectPos.y - y;
                if (FX_Sqrt((v1 * v1 + v2 * v2) << 12) >= 0x10000) {
                    a->mLastEffectPos.x = x;
                    a->mLastEffectPos.y = y;
                    f = 1;
                }
            }
            if ((a->mTouchFrames & 0x3f) == 0) {
                f = 1;
            }
        }
        if (f) {
            Vec3 w;
            Vec3 v;
            Unk0206a318C u;
            v = GetLineTouchMapPos(a);
            w = v;
            SetEffectHandle(&u, SpawnEffect(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x15e, 0, &w, 0, 0, 0xffff, 0x44, 0, 6));
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
    func_02023d78(a);
}

void func_02023d78(CaptureLine *a) {
    s32 i;
    for (i = 0; i < 10; i++) {
        Vec3 w;
        s32 x;
        s32 z;
        const Vec3 &v = func_02024a4c_inline();
        x = v.x;
        z = v.z;
        if (a->mKooriPoints[i].mPresent != 0) {
            a->mKooriPoints[i].mTimer--;
            if (a->mKooriPoints[i].mTimer <= 0) {
                s32 v1;
                s32 v2;
                a->mKooriPoints[i].mTimer = 6;
                v1 = a->mKooriPoints[i].mEndX - a->mKooriPoints[i].mX;
                v2 = a->mKooriPoints[i].mEndY - a->mKooriPoints[i].mY;
                if (v1 * v1 + v2 * v2 >= 0x900) {
                    Unk0206a318C u;
                    s32 v3 = FX_Atan2Idx(v1 << 12, v2 << 12);
                    s32 v4 = (u16) (v3 + RandomSigned(&gMapMgr->mUnk_04, 0x4000)) >> 4;
                    a->mKooriPoints[i].mX += (s16) ((gSinCosTable[v4 * 2] * 16) >> 12);
                    a->mKooriPoints[i].mY += (s16) ((gSinCosTable[v4 * 2 + 1] * 16) >> 12);
                    SetVec(&w, x + ((a->mKooriPoints[i].mX + 8) << 9), 0, z + ((a->mKooriPoints[i].mY + 3) << 9));
                    SetEffectHandle(&u,
                                    SpawnEffect(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x8d, 0, &w, 0, 0, 0xffff, 4, 0, 6));
                    if (IsEffectAlive(&u)) {
                        SetEffectUniformScale(&u, GetEffectScaleX(&u) >> 1);
                    }
                } else {
                    a->mKooriPoints[i].mPresent = 0;
                }
            }
        }
    }
}

void func_02023c5c(CaptureLine *a, s32 b, s32 c) {
    s32 t = a->mLoopIndex;
    s32 d = a->mLoops[t].mPointCount;
    s32 h;
    s32 k = 0;
    s32 n = d >> 6;
    s32 i;
    s32 z = 0;
    s32 m;
    if (n == 0) {
        n = 1;
    }
    h = d >> 1;
    m = n + 2;
    for (i = 0; i <= n; i++) {
        s32 v;
        s16 x;
        s16 y;
        if (n <= 1) {
            v = (i == 0) ? z : h;
        } else {
            v = FX_DivS32(d * i, m);
        }
        x = a->mLoopPoints[t][v].mUnk_00_s;
        y = a->mLoopPoints[t][v].mUnk_02_s;
        for (; k < 10; k++) {
            if (a->mKooriPoints[k].mPresent == 0) {
                a->mKooriPoints[k].mPresent = 1;
                a->mKooriPoints[k].mTimer = 1;
                a->mKooriPoints[k].mX = b;
                a->mKooriPoints[k].mY = c;
                a->mKooriPoints[k].mStartX = b;
                a->mKooriPoints[k].mStartY = c;
                a->mKooriPoints[k].mEndX = x;
                a->mKooriPoints[k].mEndY = y;
                break;
            }
        }
    }
}

struct Unk02023760A {
    s32 mUnk_00;
    s32 mUnk_04;
};

enum Unk02023760B { Unk02023760B_0 };

static inline Unk02023760A func_02023760_inline(Map *a, Vec3 *b) {
    Unk02023760A c;
    Unk02023760B d = (Unk02023760B) (((b->z - a->mUnk_1a10.z - a->mUnk_19ec.z) >> 9) -
                                     ((b->y - a->mUnk_1a10.y - a->mUnk_19ec.y) >> 9));
    s32 e = (b->x - a->mUnk_1a10.x - a->mUnk_19ec.x) >> 9;
    c.mUnk_00 = e + 128;
    c.mUnk_04 = (s32) d + 96;
    return c;
}

static inline Unk02023760A func_02023760_inline2(Map *a, Vec3 *b) {
    Unk02023760A c;
    if (a != 0) {
        c = func_02023760_inline(a, b);
    } else {
        c.mUnk_00 = 0;
        c.mUnk_00 = 0;
    }
    return c;
}

static inline void func_02023760_inline3(Unk0206a318C *a, EffectEmitter *b) {
    a->mUnk_00 = b;
    if (b != 0) {
        a->mUnk_04 = b->mSerial;
    } else {
        a->mUnk_04 = 0;
    }
}

void func_02023760(CaptureLine *a) {
    s32 i;
    for (i = 0; i < 4; i++) {
        Vec3 *v1;
        s32 r8;
        s32 r7;
        s32 r6;
        s32 r4;
        if (IsEffectAlive(&a->mTypeEffects[i].mEffect) == 0) {
            continue;
        }
        v1 = GetEffectPos(&a->mTypeEffects[i].mEffect);
        if (v1 == 0) {
            continue;
        }
        Vec3 v2 = *v1;
        Vec3 v3;
        Unk02023760A k = func_02023760_inline2(gMapMgr->mUnk_6f2c, &v2);
        r8 = a->mTypeEffects[i].mState;
        r7 = a->mTypeEffects[i].mAngle;
        r6 = a->mTypeEffects[i].mVelocityY;
        r4 = a->mTypeEffects[i].mTimer;
        v3.x = GetEffectScaleX(&a->mTypeEffects[i].mEffect);
        v3.y = GetEffectScaleY(&a->mTypeEffects[i].mEffect);
        v3.z = GetEffectScaleZ(&a->mTypeEffects[i].mEffect);
        switch (r8) {
            case 0: {
                s32 m = (k.mUnk_00 < 0x80) ? -0x1922 : 0x1922;
                r7 = m + RandomSigned(&gMapMgr->mUnk_04, 0x648);
                r6 = 0x1000;
                r8 = 1;
            }
            case 1: {
                s32 s;
                if (r7 >= 0) {
                    s = gSinCosTable[((((r7 << 16) / 0x6488) & 0xffff) >> 4) * 2];
                } else {
                    s = -gSinCosTable[((((-r7 << 16) / 0x6488) & 0xffff) >> 4) * 2];
                }
                s32 e = -(s << 9) >> 12;
                s32 f = -(gSinCosTable[((((r7 < 0 ? -r7 : r7) << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] << 9) >> 12;
                v2.x += e;
                v2.z += f;
                v2.y += r6;
                r6 -= 0x100;
                if (v2.y <= 0) {
                    v2.y = 0;
                    if (a->mTypeEffects[i].mType == 0) {
                        r6 = (-r6 * 0xb2f) >> 12;
                    } else {
                        r4 = 7;
                        r6 = 0x1000;
                        r8 = 2;
                    }
                }
                break;
            }
            case 2:
                r4--;
                if (r4 <= 0) {
                    r8 = 3;
                } else {
                    v3.x = (v3.x * 0x69) / 100;
                    v3.y = (v3.y * 0x4b) / 100;
                }
                break;
            case 3: {
                s32 t;
                v3.x = (v3.x * 0x5f) / 100;
                t = (v3.z * 0x32) / 100;
                if (t > v3.x) {
                    v3.x = t;
                }
                v3.y = (v3.y * 0x78) / 100;
                t = (v3.z * 0x96) / 100;
                if (t < v3.y) {
                    v3.y = t;
                }
                v2.y += r6;
                if (v2.y > 0x18000) {
                    s32 q = a->mTypeEffects[i].mType;
                    if (q != 0) {
                        SetLineType(a, q, a->mTypeEffects[i].mDuration, 0);
                        IsCharacterHandleValid(&a->mTypeEffects[i].mUnk_18);
                    }
                    StopEffectBySerial(&gMapMgr->mUnk_6f2c->mUnk_19b0, &a->mTypeEffects[i].mEffect);
                    func_02023760_inline3(&a->mTypeEffects[i].mEffect, 0);
                }
                break;
            }
        }
        if (IsEffectAlive(&a->mTypeEffects[i].mEffect)) {
            a->mTypeEffects[i].mState = r8;
            a->mTypeEffects[i].mAngle = r7;
            a->mTypeEffects[i].mVelocityY = r6;
            a->mTypeEffects[i].mTimer = r4;
            SetEffectPos(&a->mTypeEffects[i].mEffect, &v2);
            SetEffectScale(&a->mTypeEffects[i].mEffect, &v3);
        }
    }
}

void func_02023634(CaptureLine *a, Unk02003260A *b, s32 c, Vec3 *d, s32 e, s32 f) {
    Vec3 v = *d;
    Unk0206a318C t;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (IsEffectAlive(&a->mTypeEffects[i].mEffect) == 0) {
            SetEffectHandle(&t, SpawnEffect(&gMapMgr->mUnk_6f2c->mUnk_19b0, c, 0, &v, 0, 0, 0xffff, 0, 0, 6));
            if (IsEffectAlive(&t) != 0) {
                a->mTypeEffects[i].mEffect.mUnk_00 = t.mUnk_00;
                a->mTypeEffects[i].mEffect.mUnk_04 = t.mUnk_04;
                a->mTypeEffects[i].mState = 0;
                a->mTypeEffects[i].mType = e;
                a->mTypeEffects[i].mDuration = f;
                SetCharacterHandle(&a->mTypeEffects[i].mUnk_18, b);
                SetEffectViewCull(&t, 0);
            }
            break;
        }
    }
}

void func_0202360c(CaptureLine *a) {
    if (a->mType == 16) {
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
}

void func_02023590(CaptureLine *a) {
    u32 v = a->mTypeTimer;
    switch (v) {
        case 60:
        case 120:
        case 180:
            a->mUnk_0178[1].Play(22);
            break;
        case 0:
            a->mUnk_0178[1].Play(13);
            break;
    }
}

void func_020232e0(CaptureLine *a, s32 b, s32 c, s32 d) {
    Vec3 v1;
    Vec3 v;
    Unk0206a318C t1;
    Unk0206a318C t2;
    Unk0206a318C t3;
    Unk0206a318C t4;
    s32 i;
    v = func_02024a4c_inline();
    SetVec(&v1, v.x + ((b + 8) << 9), 0, v.z + ((c + 3) << 9));
    switch (a->mType) {
        case 9:
            if (d > 0x100000) {
                SetEffectHandle(&t1, SpawnEffect(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x160, 0, &v1, 0, 0, 0xffff, 4, 0, 6));
            } else {
                SetEffectHandle(&t2, SpawnEffect(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x89, 0, &v1, 0, 0, 0xffff, 4, 0, 6));
            }
            break;
        case 11:
            SetEffectHandle(&t3, SpawnEffect(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x8b, 0, &v1, 0, 0, 0xffff, 4, 0, 6));
            break;
        case 13:
            RequestEffectFinishByIdOwner(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x8d, 0);
            for (i = 0; i < 10; i++) {
                a->mKooriPoints[i].mPresent = 0;
            }
            SetEffectHandle(&t4, SpawnEffect(&gMapMgr->mUnk_6f2c->mUnk_19b0, 0x8d, 0, &v1, 0, 0, 0xffff, 4, 0, 6));
            func_02023c5c(a, b, c);
            break;
        case 7:
            func_02024d84(a, &v1);
            break;
    }
}

void func_02023168(CaptureLine *a) {
    s32 x = a->mTouchX;
    s32 y = a->mTouchY;
    if (a->mTouchDown != 0 && a->mHeadIndex >= 0) {
        if (a->mTouchPressed != 0) {
            a->mTailPos.x = (x - 128) << 5;
            a->mTailPos.y = (y - 96) << 5;
            a->mAnchor.mDrawFlags &= ~1;
            SetBillboardPosition(&a->mAnchor, &a->mTailPos);
            SetBillboardDataAndRestart(&a->mAnchor, a->mAnchor.mStandDesc);
            a->mAnchor.mAngle = -0x8000;
            a->mLineFlash.mDrawFlags &= ~1;
            SetBillboardPosition(&a->mLineFlash, &a->mTailPos);
            SetBillboardDataAndRestart(&a->mLineFlash, a->mLineFlash.mStandDesc);
            a->mLineFlash.mAngle = -0x8000;
        }
        Vec3 w;
        SetVec(&w, (x - 128) << 5, (y - 96) << 5, 0x400);
        SetBillboardPosition(&a->mAnchor, &w);
        SetBillboardPosition(&a->mLineFlash, &a->mTailPos);
    } else if (a->mTouchReleased != 0) {
        a->mAnchor.mDrawFlags |= 1;
        a->mLineFlash.mDrawFlags |= 1;
    }
}

#pragma thumb on

void Map::vfunc_37() {}

void Map::vfunc_38() {}

#pragma thumb off

void UpdateLineTouch(CaptureLine *line) {
    if (line->mTouchDown != 0) {
        if (line->mTouchPressed != 0) {
            StartLinePressOrEmptyLoopFgm(line);
            Map *pressMap = gMapMgr->mUnk_6f2c;
            if (pressMap != NULL) {
                pressMap->vfunc_37();
            }
            line->mPrevTouchX = line->mTouchX;
            line->mPrevTouchY = line->mTouchY;
            line->mTouchMoveLevel = 0;
        }
        if (line->mHeadIndex >= 0) {
            UpdateLineDrawFgm(line, line->mTouchX, line->mTouchY);
        }
    } else if (line->mTouchReleased != 0) {
        Map *releaseMap = gMapMgr->mUnk_6f2c;
        if (releaseMap != NULL) {
            releaseMap->vfunc_38();
        }
        if (line->mLineDropped != 0) {
            StartLineReleaseFgm(line);
        }
        StopLineDrawFgm(line);
    }
    if (line->mHeadIndex >= 0) {
        data_020f4724->mUnk_0b4.mSlideState = HP_GAUGE_SLIDE_PART_OUT;
        if (data_020f4724->mUnk_208.mUnk_60 != -1) {
            data_020f4724->mUnk_208.mUnk_61 = 3;
        }
    } else {
        data_020f4724->mUnk_0b4.mSlideState = HP_GAUGE_SLIDE_BACK;
        if (data_020f4724->mUnk_208.mUnk_60 != -1) {
            data_020f4724->mUnk_208.mUnk_61 = 1;
        }
    }
}

// Fades out a mosaic; nothing sets the count above zero.
void UpdateLineMosaic(CaptureLine *line) {
    if (line->mMosaicTimer != 0) {
        line->mMosaicTimer = line->mMosaicTimer - 1;
        s32 level = line->mMosaicTimer >> 2;
        QueueCallTwoArgs(gCallQueue, 0x5d, level, level);
    } else {
        QueueCallTwoArgs(gCallQueue, 0x5d, 0, 0);
    }
}

// Where the line crosses itself, stores the closed part as a loop and cuts it off.
void AddLineLoopAtCrossing(CaptureLine *line) {
    s32 n = line->mHeadIndex;
    if (n >= 2) {
        s32 x = line->mPoints[n].mUnk_00_s;
        s32 y = line->mPoints[n].mUnk_02_s;
        s32 p = line->mPoints[n - 1].mUnk_00_s;
        s32 q = line->mPoints[n - 1].mUnk_02_s;
        s32 v2 = x - p;
        s32 v1 = y - q;
        s32 length = FX_Sqrt((v2 * v2 + v1 * v1) << 12) >> 12;
        s32 i;
        if (length != 0) {
            s32 unitX = FX_DivS32(v2 << 12, length);
            s32 unitY = FX_DivS32(v1 << 12, length);
            x += (unitX << 2) >> 12;
            y += (unitY << 2) >> 12;
        }
        for (i = 0; i < line->mHeadIndex - 2; i++) {
            s32 startX = line->mPoints[i].mUnk_00_s;
            s32 startY = line->mPoints[i].mUnk_02_s;
            s32 endX = line->mPoints[i + 1].mUnk_00_s;
            s32 endY = line->mPoints[i + 1].mUnk_02_s;
            if (DoesSegmentCross(startX, startY, endX, endY, x, y, p, q)) {
                s32 k = line->mHeadIndex - i;
                line->mLoops[line->mLoopIndex].mPointCount = k;
                line->mLoops[line->mLoopIndex].mState = 0;
                line->mLoops[line->mLoopIndex].mHalfWidth = 0x4000;
                line->mLoops[line->mLoopIndex].mBrightness = 0x1f0000;
                RefreshLineLoopDepths(line);
                s32 sumX = 0;
                s32 sumY = 0;
                s32 pointCount = 0;
                s32 j = i;
                while (j <= line->mHeadIndex) {
                    line->mLoopPoints[line->mLoopIndex][pointCount] = line->mPoints[j];
                    sumX += line->mPoints[j].mUnk_00_s;
                    sumY += line->mPoints[j].mUnk_02_s;
                    j++;
                    pointCount++;
                }
                if (pointCount > 0) {
                    sumX = FX_DivS32(sumX, pointCount);
                    sumY = FX_DivS32(sumY, pointCount);
                }
                s32 crossX;
                s32 crossY;
                s32 m;
                ComputeLineCrossPoint(startX, startY, endX, endY, x, y, p, q, &crossX, &crossY);
                line->mLoopPoints[line->mLoopIndex][k].mX = crossX;
                line->mLoopPoints[line->mLoopIndex][0].mUnk_00_s = line->mLoopPoints[line->mLoopIndex][k].mUnk_00_s;
                line->mLoopPoints[line->mLoopIndex][k].mY = crossY;
                line->mLoopPoints[line->mLoopIndex][0].mUnk_02_s = line->mLoopPoints[line->mLoopIndex][k].mUnk_02_s;
                for (m = 0; m <= k; m++) {
                    SetLineEdgePoints(line, line->mLoopPoints[line->mLoopIndex], m, 0x4000);
                }
                line->mLoopPoints[line->mLoopIndex][k] = line->mLoopPoints[line->mLoopIndex][0];
                s32 perimeter = 0;
                line->mLoopPoints[line->mLoopIndex][0].mLength = 0;
                for (m = 1; m <= k; m++) {
                    s32 v3 = line->mLoopPoints[line->mLoopIndex][m - 1].mUnk_00_s -
                             line->mLoopPoints[line->mLoopIndex][m].mUnk_00_s;
                    s32 v4 = line->mLoopPoints[line->mLoopIndex][m - 1].mUnk_02_s -
                             line->mLoopPoints[line->mLoopIndex][m].mUnk_02_s;
                    s32 r = FX_Sqrt((v3 * v3 + v4 * v4) << 12);
                    line->mLoopPoints[line->mLoopIndex][m].mLength = r;
                    perimeter += r;
                }
                if (pointCount > 0) {
                    func_020232e0(line, sumX, sumY, perimeter);
                }
                if (!AddLoopAroundCharacters(line, line->mLoopPoints[line->mLoopIndex], k + 1)) {
                    StartLinePressOrEmptyLoopFgm(line);
                }
                line->mLoopIndex++;
                if (line->mLoopIndex >= line->mLoopCount) {
                    line->mLoopIndex = 0;
                }
                {
                    s32 v7 = line->mPoints[line->mHeadIndex].mUnk_00_s;
                    s32 v8 = line->mPoints[line->mHeadIndex].mUnk_02_s;
                    s32 v9 = line->mPoints[i].mUnk_00_s;
                    s32 v10 = line->mPoints[i].mUnk_02_s;
                    s32 crossCoord = (s16) crossX;
                    s32 oldToEnd = FX_Sqrt(((v9 - v7) * (v9 - v7) + (v10 - v8) * (v10 - v8)) << 12);
                    s32 crossToEnd =
                        FX_Sqrt(((crossCoord - v7) * (crossCoord - v7) + (crossCoord - v8) * (crossCoord - v8)) << 12);
                    s32 oldToCross = FX_Sqrt(
                        ((v9 - crossCoord) * (v9 - crossCoord) + (v10 - crossCoord) * (v10 - crossCoord)) << 12);
                    if (oldToEnd < 0x4000) {
                        line->mPoints[i].mUnk_00_s = line->mPoints[line->mHeadIndex].mUnk_00_s;
                        line->mPoints[i].mUnk_02_s = line->mPoints[line->mHeadIndex].mUnk_02_s;
                        SetLineEdgePoints(line, line->mPoints, i, 0x4000);
                        line->mHeadIndex = i;
                    } else if (crossToEnd < 0x4000 || oldToCross < 0x4000) {
                        line->mPoints[i + 1].mUnk_00_s = line->mPoints[line->mHeadIndex].mUnk_00_s;
                        line->mPoints[i + 1].mUnk_02_s = line->mPoints[line->mHeadIndex].mUnk_02_s;
                        SetLineEdgePoints(line, line->mPoints, i + 1, 0x4000);
                        line->mHeadIndex = i + 1;
                    } else {
                        line->mPoints[i + 2].mUnk_00_s = line->mPoints[line->mHeadIndex].mUnk_00_s;
                        line->mPoints[i + 2].mUnk_02_s = line->mPoints[line->mHeadIndex].mUnk_02_s;
                        line->mPoints[i + 1].mX = crossX;
                        line->mPoints[i + 1].mY = crossY;
                        SetLineEdgePoints(line, line->mPoints, i + 1, 0x4000);
                        SetLineEdgePoints(line, line->mPoints, i + 2, 0x4000);
                        line->mHeadIndex = i + 2;
                    }
                }
                line->mLength = 0;
                line->mPoints[0].mLength = 0;
                for (m = 1; m <= line->mHeadIndex; m++) {
                    s32 v3 = line->mPoints[m - 1].mUnk_00_s - line->mPoints[m].mUnk_00_s;
                    s32 v4 = line->mPoints[m - 1].mUnk_02_s - line->mPoints[m].mUnk_02_s;
                    line->mPoints[m].mLength = FX_Sqrt((v3 * v3 + v4 * v4) << 12);
                    line->mLength += line->mPoints[m].mLength;
                }
                break;
            }
        }
    }
}

void TrimLineToLimit(CaptureLine *line) {
    s32 length;
    s32 limit;
    s32 i;
    s32 j;
    s32 dropCount;
    s32 room;
    s32 shift;
    s32 source;
    if (line->mHeadIndex < 0) {
        return;
    }
    length = FX_DivS32(line->mLength, line->mLengthUnit);
    limit = GetLineLengthLimit(line);
    room = limit - length;
    if (room >= 0) {
        if (line->mHeadIndex < 127) {
            return;
        }
        s32 firstLength = line->mPoints[0].mLength;
        line->mLength -= firstLength;
        line->mTextureScroll += firstLength;
        FX_DivS32(line->mLength, line->mLengthUnit);
        for (i = 1; i <= line->mHeadIndex; i++) {
            line->mPoints[i - 1].mX = line->mPoints[i].mX;
            line->mPoints[i - 1].mY = line->mPoints[i].mY;
            *((Unk02003260W *) (&line->mPoints[i - 1].mEdge)) = *((Unk02003260W *) (&line->mPoints[i].mEdge));
            line->mPoints[i - 1].mLength = line->mPoints[i].mLength;
        }

        line->mPoints[0].mLength = 0;
        line->mTailPos.x = (s16) line->mPoints[0].mX - 128 << 5;
        line->mTailPos.y = (s16) line->mPoints[0].mY - 96 << 5;
        SetBillboardPosition(&line->mLineFlash, &line->mTailPos);
        line->mHeadIndex--;
    } else {
        dropCount = 0;
        while (room < 0) {
            dropCount++;
            s32 droppedLength = line->mPoints[dropCount].mLength;
            line->mLength -= droppedLength;
            line->mTextureScroll += droppedLength;
            room = limit - FX_DivS32(line->mLength, line->mLengthUnit);
        }

        shift = dropCount;
        shift -= 1;
        for (j = 1; j <= line->mHeadIndex - shift; j++) {
            line->mPoints[j - 1].mX = line->mPoints[j + shift].mX;
            line->mPoints[j - 1].mY = line->mPoints[j + shift].mY;
            source = j;
            source += shift;
            *((Unk02003260W *) (&line->mPoints[j - 1].mEdge)) = *((Unk02003260W *) (&line->mPoints[source].mEdge));
            line->mPoints[j - 1].mLength = line->mPoints[j + shift].mLength;
        }

        line->mPoints[0].mLength = 0;
        line->mTailPos.x = (s16) line->mPoints[0].mX - 128 << 5;
        line->mTailPos.y = (s16) line->mPoints[0].mY - 96 << 5;
        SetBillboardPosition(&line->mLineFlash, &line->mTailPos);
        line->mHeadIndex -= dropCount;
    }
}

// Stylus lifted: rolls each looped Pokemon against its capture percent.
void FinishLineCaptures(CaptureLine *line) {
    Pokemon *looped[10];
    s32 loopedCount = 0;
    s32 failed = 0;
    s32 i = 0;
    Pokemon *noCharacter = 0;
    Unk02003260A *clearedHandle = 0;
    s32 one = 1;
    s32 rollRange = 100;
    s32 neededCount;
    s32 success;
    s32 specialPending;
    s32 capturedCount;
    s32 order;
    s32 noSuccess = 0;
    s32 notHandled = 0;
    s32 noSpecial = 0;
    s32 failRoll = 255;
    Pokemon *other;
    Pokemon *character;
    s32 index;
    for (i = 0; i < 10; i++) {
        LineCharacter *entry = &line->mLoopedCharacters[i];
        if (IsCharacterHandleValid(entry) != 0) {
            if (IsCharacterHandleValid(entry) != 0) {
                character = (Pokemon *) entry->mCharacter.mCharacter;
            } else {
                character = noCharacter;
            }
            if ((character->mCharacterFlags & 0x10) && (character->mFlags & COLLISION_FLAG_ENABLED) &&
                character->mCaptureStarted == 0 && character->mCaptureOrder == 0 && character->mCaptureCount != 0 &&
                character->IsIgnoringHits() == 0) {
                looped[loopedCount] = character;
                loopedCount++;
                character->SetCaptureRoll(RandomBelow(&gMapMgr->mUnk_04, rollRange));
                if (line->mNeedsAllAtOnce != 0) {
                    if (character->IsCaptureRollWon() == 0) {
                        failed = one;
                    }
                }
                SetCharacterHandle(&entry->mCharacter, clearedHandle);
            } else {
                character->ResetCaptureCount();
            }
        }
    }
    if (line->mNeedsAllAtOnce != 0) {
        neededCount = 0;
        other = gMapMgr->mUnk_6f2c->vfunc_10()->mFirst;
        while (other != 0) {
            if ((other->mCharacterFlags & 0x10) && other->mKind == 2) {
                neededCount++;
            }
            other = other->mNext;
        }
        if (loopedCount < neededCount) {
            failed = 1;
        }
    }
    specialPending = line->mType == 14;
    capturedCount = 0;
    for (order = 0; order < loopedCount; order++) {
        success = noSuccess;
        character = looped[order];
        if (failed != 0) {
            character->SetCaptureRoll(failRoll);
        } else if (character->IsCaptureRollWon() != 0) {
            success = one;
            capturedCount++;
        }
        s32 handled = notHandled;
        if (success == 0 && specialPending != 0) {
            character->SetState93();
            specialPending = noSpecial;
            handled = one;
            AdvanceCaptureLineType(line);
        }
        if (handled == 0) {
            character->mCaptureOrder = order + 1;
            if (character->IsCaptureRollWon() != 0) {
                ShowCaptureOk(&line->mUnk_5b48, character);
            }
        }
    }
    if (failed == 0) {
        for (index = 0; index < loopedCount; index++) {
            character = looped[index];
            if (character->IsCaptureRollWon() != 0) {
                character->mUnk_72c = capturedCount;
                gMapMgr->mUnk_6f2c->vfunc_50((Unk02003260A *) character, capturedCount);
            }
        }
    }
    if (line->mMaxCapturedAtOnce < capturedCount) {
        line->mMaxCapturedAtOnce = capturedCount;
    }
    if (capturedCount >= 2) {
        line->mMultiCaptureCount++;
    }
}

#pragma thumb on

void func_020222a4() {}

#pragma thumb off

void UpdateCaptureLine(CaptureLine *line) {
    s32 hitCharacter;
    s32 hitArea;
    line->mPrevHeadIndex = line->mHeadIndex;
    line->mParticleSearchStartIndex = 0;
    line->mLineDropped = 0;
    if (line->mNoHitTimer != 0) {
        line->mNoHitTimer--;
    }
    func_02025a54(line);
    func_02025858(line);
    line->mAddedLength = 0;
    UpdateLinePoints(line, line->mTouchX, line->mTouchY, 0x4000);
    if (line->mTouchDown != 0) {
        if (line->mPrevHeadIndex != line->mHeadIndex && line->mHeadIndex >= 0) {
            AddLineLoopAtCrossing(line);
            TrimLineToLimit(line);
        }
    }
    if (line->mTouchReleased != 0) {
        FinishLineCaptures(line);
        line->mLastEffectPos.y = -100;
        line->mLastEffectPos.x = line->mLastEffectPos.y;
    }
    line->mHitStrength = 0;
    hitCharacter = CollideLineWithCharacters(line);
    hitArea = CollideLineWithHitAreas(line);
    if (hitCharacter != 0 || hitArea != 0) {
        BreakCaptureLine(line);
    }
    UpdateRepeatLoops(line);
    func_020254e8(line);
    func_02025140(line);
    func_02024edc(line);
    func_02024a4c(line);
    func_020247a8(line);
    func_020242a0(line);
    func_02024698(line);
    func_02024278(line);
    func_02024244(line);
    func_02024550(line);
    func_0202421c(line);
    func_02024114(line);
    func_02023fc8(line);
    func_02023760(line);
    func_02023760(line);
    func_0202360c(line);
    func_02023168(line);
    UpdateLineTouch(line);
    UpdateLineParticles(line->mParticles, 0x80);
    UpdateLineMosaic(line);
    UpdateFlyingEffects((FlyingEffectSet *) &line->mFlyingEffects);
    if (TryTakeArrivedEffect((FlyingEffectSet *) &line->mFlyingEffects) != 0) {
        func_02070808(data_020f4724, 5);
    }
    MenuBase *menu = data_020f4724->mUnk_09c;
    s32 typeTimer = line->mTypeTimer;
    if (menu != 0) {
        menu->func_v16(typeTimer);
    }
    line->mUpdateFrames++;
}

void UpdateLinePoints(CaptureLine *line, s32 touchX, s32 touchY, s32 minDistance) {
    s32 segmentLength = 0;
    s32 previousHead = line->mHeadIndex;
    if (line->mTouchDown != 0) {
        if (line->mTouchPressed != 0) {
            line->mHeadIndex = segmentLength;
        } else if (previousHead >= 0) {
            s32 x = (s16) line->mPoints[previousHead].mX;
            s32 y = (s16) line->mPoints[previousHead].mY;
            s32 deltaX = touchX - x;
            s32 deltaY = touchY - y;
            segmentLength = FX_Sqrt(deltaX * deltaX + deltaY * deltaY << 12);
            if (segmentLength >= minDistance) {
                if (line->mHeadIndex < 127) {
                    line->mHeadIndex++;
                }
            }
        }
        if (previousHead != line->mHeadIndex) {
            line->mPoints[line->mHeadIndex].mX = touchX;
            line->mPoints[line->mHeadIndex].mY = touchY;
            line->mPoints[line->mHeadIndex].mLength = segmentLength;
            line->mLength += segmentLength;
            line->mTotalLength += segmentLength;
            SetLineEdgePoints(line, line->mPoints, line->mHeadIndex, 0x4000);
        }
    }
    if (line->mTouchReleased != 0) {
        if (line->mHeadIndex >= 0) {
            line->mLineDropped = 1;
            line->mHeadIndex = -1;
        }
        line->mLength = 0;
    }
    line->mAddedLength += segmentLength;
}

void DrawScreenFlash(CaptureLine *line) {
    if (line->mFlashTimer != 0) {
        line->mFlashTimer = line->mFlashTimer - 1;
        if ((line->mFlashTimer & 3) != 0) {
            reg_G3_COLOR = 0x7fff;
        } else {
            reg_G3_COLOR = 31;
        }
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_POLYGON_ATTR = 0x1f00c0;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_VTX_16 = 0xf000f000;
        reg_G3_VTX_16 = 0x9000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0x1000f000;
        reg_G3_END_VTXS = 0;
    } else {
        SetMainVisiblePlanes(gModeMgr, line->mSavedVisiblePlanes);
    }
}

void CaptureLine::Draw() {
    NopCaptureLine();
    if (mCamera.SetupView() == 0) {
        return;
    }
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    DrawCaptureNumbers(&mUnk_5b48);
    s32 anchorAlpha = GetEffectBaseAlpha(&mAnchor);
    if (anchorAlpha != 0) {
        reg_G3_POLYGON_ATTR = (GetEffectBasePolygonId(&mAnchor) << 24) | 0xc0 | ((anchorAlpha & 0xff) << 16);
        mAnchor.Draw();
    }
    s32 flashAlpha = GetEffectBaseAlpha(&mLineFlash);
    if (flashAlpha != 0) {
        reg_G3_POLYGON_ATTR = (GetEffectBasePolygonId(&mLineFlash) << 24) | 0xc0 | ((flashAlpha & 0xff) << 16);
        mLineFlash.Draw();
    }
    DrawFlashAndLine(this);
    DrawLineParticles(mParticles, 0x80, mUpdateFrames);
    mCamera.ReleaseView();
}
