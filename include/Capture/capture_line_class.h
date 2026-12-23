#pragma once

#include "types.h"
#include "Character/character_mgr.h"
#include "Memory/new_and_delete.h"
#include "Effect/effect_sound_queue_and_flight.h"
#include "Graphics/texture_vram.h"
#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Camera/map_camera_class.h"
#include "Character/script_control_create.h"
#include "Effect/flying_effect.h"
#include "Menu/menu_screens.h"
#include "Memory/new_and_block_alloc.h"
#include "Math/vector_arithmetic.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Collision/hit_area_effect_bonus.h"
#include "Effect/emitter_alloc.h"
#include "Effect/effect_finish_find_by_id_owner.h"
#include "Effect/effect_steering.h"
#include "Effect/effect_scale_alpha_and_flags.h"
#include "Effect/effect_position_read.h"

struct CaptureLine;

u32 GetLineFlashIndex(CaptureLine *captureLine);

struct LineCharacter {
    LineCharacter() {
        mCharacter.mCharacter = 0;
    }
    /* 0x00 */ CharacterHandle mCharacter;
    /* 0x08 */ u8 mLoopCountOrTimer;
    /* 0x09 */ u8 mRepeatsRemaining;
    /* 0x0a */ u8 mLoopCharacterCount;
    /* 0x0b */ u8 pad_0b;
};

void RemoveLineCharacter(CaptureLine *line, Character *character);

void SpawnCyanLineParticles(CaptureLine *line, Vec3 *mapPos);
void SpawnYellowLineParticles(CaptureLine *line, Vec3 *mapPos);
void SetLineType(CaptureLine *line, s32 type, s32 duration, s32 unread);
Vec3 GetLineTouchMapPos(CaptureLine *line);
BOOL GetLineTailScreenPos(CaptureLine *line, s32 *screenPos);
BOOL GetLineHeadScreenPos(CaptureLine *line, s32 *screenPos);

struct HitArea;

// Left x, left y, right x and right y of the line at one point.
struct LineEdge {
    /* 0x0 */ s32 mCoords[4];
};

struct QueuedLineType {
    /* 0x0 */ s32 mType;
    s32 mDuration;
    s32 mUnk_08[2];
};

struct LinePoint {
    union {
        struct {
            /* 0x00 */ u16 mX;
            /* 0x02 */ u16 mY;
        };
        struct {
            /* 0x00 */ s16 mSignedX;
            /* 0x02 */ s16 mSignedY;
        };
    };
    /* 0x04 */ LineEdge mEdge;
    /* 0x14 */ s32 mLength;
};

// LineLoop::mState
#define LINE_LOOP_STATE_NEW 0
#define LINE_LOOP_STATE_GROW 1
#define LINE_LOOP_STATE_SHRINK 2
#define LINE_LOOP_STATE_DIM 3
struct LineLoop {
    /* 0x00 */ s32 mPointCount;
    /* 0x04 */ s32 mState;
    /* 0x08 */ s32 mHalfWidth;
    /* 0x0c */ s32 mBrightness;
    /* 0x10 */ s16 mDepth;
    /* 0x12 */ u8 pad_12[2];
};

struct ClearedEffectHandle : EffectHandle {
    ClearedEffectHandle() {
        mEmitter = NULL;
        mSerial = 0;
    }
};

// LineTypeEffect::mState
#define LINE_TYPE_EFFECT_STATE_LAUNCH 0
#define LINE_TYPE_EFFECT_STATE_FLY 1
#define LINE_TYPE_EFFECT_STATE_SQUASH 2
#define LINE_TYPE_EFFECT_STATE_STRETCH 3
struct LineTypeEffect {
    LineTypeEffect() {
        mCharacterHandle.mCharacter = 0;
        mEffect.mEmitter = NULL;
        mEffect.mSerial = 0;
    }
    /* 0x00 */ s32 mState;
    /* 0x04 */ s32 mAngle;
    /* 0x08 */ s32 mVelocityY;
    /* 0x0c */ s32 mType;
    /* 0x10 */ s32 mDuration;
    /* 0x14 */ s32 mTimer;
    /* 0x18 */ CharacterHandle mCharacterHandle;
    /* 0x20 */ EffectHandle mEffect;
};

struct LineSpreadPoint {
    /* 0x00 */ s32 mPresent;
    /* 0x04 */ s16 mTimer;
    /* 0x06 */ s16 mX;
    /* 0x08 */ s16 mY;
    /* 0x0a */ s16 mStartX;
    /* 0x0c */ s16 mStartY;
    /* 0x0e */ s16 mEndX;
    /* 0x10 */ s16 mEndY;
    /* 0x12 */ u8 pad_12[2];
};

// mKind values of a line particle
#define LINE_PARTICLE_FREE 0
#define LINE_PARTICLE_BREAK 1
#define LINE_PARTICLE_BREAK_WEAK_HIT 2
#define LINE_PARTICLE_BREAK_STRONG_HIT 3
#define LINE_PARTICLE_HIT 4
#define LINE_PARTICLE_HIT_WEAK 5
#define LINE_PARTICLE_HIT_STRONG 6
#define LINE_PARTICLE_TIMED 7
#define LINE_PARTICLE_TURN_BACK 8
#define LINE_PARTICLE_RETURN 9
#define LINE_PARTICLE_SPIN_YELLOW 10
#define LINE_PARTICLE_SPIN_CYAN 11
struct LineParticle {
    /* 0x00 */ u8 mKind;
    /* 0x01 */ u8 mTimer;
    /* 0x02 */ s16 mSize;
    /* 0x04 */ u16 mColor;
    /* 0x06 */ u16 mAngle;
    /* 0x08 */ s16 mX;
    /* 0x0a */ s16 mY;
    /* 0x0c */ s16 mVelocityX;
    /* 0x0e */ s16 mVelocityY;
};

struct AgedEffect {
    AgedEffect() {
        mEffect.mEmitter = NULL;
        mEffect.mSerial = 0;
    }
    /* 0x00 */ s32 mFrames;
    /* 0x04 */ EffectHandle mEffect;
};

struct GhostEffect {
    GhostEffect() {
        mWanderPos.x = mWanderPos.y = mWanderPos.z = 0;
        mEffect.mEmitter = NULL;
        mEffect.mSerial = 0;
    }
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mTimer;
    /* 0x08 */ Vec3 mWanderPos;
    /* 0x14 */ EffectHandle mEffect;
};

class Anchor : public EffectBase {
public:
    Anchor();
    virtual ~Anchor() {}
    void LoadNormalAnchor(s32 type);

    /* 0x2b8 */ ObjDescEntry *mStandDesc;
};

class LineFlash : public EffectBase {
public:
    LineFlash();
    virtual ~LineFlash() {}
    void SetFlashPaletteRow(s32 flashIndex);

    /* 0x2b8 */ ObjDescEntry *mStandDesc;
    /* 0x2bc */ ObjDescEntry *mHideDesc;
};

struct InitializedVec3 : Vec3 {
    InitializedVec3(s32 x, s32 y, s32 z) {
        SetVec(this, x, y, z);
    }
};

#include "Capture/capture_numbers.h"

struct CaptureLine {
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    CaptureLine();
    ~CaptureLine();
    virtual void Draw();
    virtual void DrawLoops();

    /* 0x0004 */ HSN::CameraStd mCamera;
    /* 0x0048 */ void *mLineDat;
    /* 0x004c */ ObjDescEntry *mTypeDescs[18];
    /* 0x0094 */ TextureVram mTextures[19];
    /* 0x0178 */ MapFgmHandle mFgmHandles[4];
    /* 0x01f8 */ FlyingEffectSet mFlyingEffects;
    /* 0x0400 */ LinePoint mPoints[128];
    /* 0x1000 */ s32 mHeadIndex;
    /* 0x1004 */ s32 mPrevHeadIndex;
    /* 0x1008 */ s32 mLength;
    /* 0x100c */ s32 mLengthUnit;
    /* 0x1010 */ s32 mLengthLimit;
    /* 0x1014 */ LinePoint mLoopPoints[5][128];
    /* 0x4c14 */ LineLoop mLoops[5];
    /* 0x4c78 */ s32 mLoopIndex;
    /* 0x4c7c */ s32 mLoopCount;
    /* 0x4c80 */ u8 mTouchDown;
    /* 0x4c81 */ u8 mTouchPressed;
    /* 0x4c82 */ u8 mTouchReleased;
    /* 0x4c83 */ u8 mLineDropped;
    /* 0x4c84 */ s16 mTouchX;
    /* 0x4c86 */ s16 mTouchY;
    /* 0x4c88 */ s32 mPrevTouchX;
    /* 0x4c8c */ s32 mPrevTouchY;
    /* 0x4c90 */ s32 mTouchMoveLevel;
    /* 0x4c94 */ s32 mHitStrength;
    /* 0x4c98 */ s32 mFlashTimer;
    /* 0x4c9c */ s32 mNoHitTimer;
    /* 0x4ca0 */ InitializedVec3 mHitScreenPos;
    /* 0x4cac */ InitializedVec3 mHitMapPos;
    /* 0x4cb8 */ LineCharacter mLoopedCharacters[10];
    /* 0x4d30 */ LineCharacter mRepeatLoopCharacters[10];
    /* 0x4da8 */ u8 mNeedsAllAtOnce;
    /* 0x4da9 */ u8 pad_4da9[3];
    /* 0x4dac */ s32 mMaxCapturedAtOnce;
    /* 0x4db0 */ s32 mMultiCaptureCount;
    /* 0x4db4 */ s64 mTotalLength;
    /* 0x4dbc */ s32 mParticleSearchStartIndex;
    /* 0x4dc0 */ LineParticle mParticles[128];
    /* 0x55c0 */ InitializedVec3 mTailPos;
    /* 0x55cc */ Anchor mAnchor;
    /* 0x5888 */ LineFlash mLineFlash;
    /* 0x5b48 */ CaptureNumberMgr mNumberMgr;
    /* 0xdd48 */ s32 mUnk_dd48;
    /* 0xdd4c */ s32 mUnk_dd4c;
    /* 0xdd50 */ InitializedVec3 mLastEffectPos;
    /* 0xdd5c */ s32 mUnk_dd5c;
    /* 0xdd60 */ GhostEffect mGhostEffects[4];
// Members named after a line type: kusa grass, jimen ground, doku poison, hikou flying, musi bug, iwa rock, honoo
// fire, mizu water, koori ice.
    /* 0xddd0 */ ClearedEffectHandle mMizuEffect;
    /* 0xddd8 */ LineTypeEffect mTypeEffects[4];
    /* 0xde78 */ LineSpreadPoint mKooriPoints[10];
    /* 0xdf40 */ AgedEffect mKusaEffects[8];
    /* 0xdfa0 */ AgedEffect mJimenEffects[10];
    /* 0xe018 */ AgedEffect mDokuEffects[8];
    /* 0xe078 */ AgedEffect mHonooEffects[10];
    /* 0xe0f0 */ AgedEffect mMizuBursts[6];
    /* 0xe138 */ ClearedEffectHandle mHikouEffects[6];
    /* 0xe168 */ ClearedEffectHandle mIwaEffects[6];
    /* 0xe198 */ ClearedEffectHandle mMusiEffects[6];
    /* 0xe1c8 */ s32 mHikouPointCount;
    /* 0xe1cc */ s32 mIwaCharge;
    /* 0xe1d0 */ s32 mMusiCharge;
    /* 0xe1d4 */ Vec3 mMizuVelocity;
    /* 0xe1e0 */ Vec3 mIwaVelocity;
    /* 0xe1ec */ Vec3 mMusiVelocity;
    /* 0xe1f8 */ s32 mType;
    /* 0xe1fc */ s32 mTypeDuration;
    /* 0xe200 */ u32 mTypeTimer;
    /* 0xe204 */ s32 mUnk_e204;
    /* 0xe208 */ QueuedLineType mQueuedTypes[10];
    /* 0xe2a8 */ s32 mQueuedTypeCount;
    /* 0xe2ac */ u8 mTypeTimerEnabled;
    /* 0xe2ad */ u8 pad_e2ad[3];
    /* 0xe2b0 */ s32 mAddedLength;
    /* 0xe2b4 */ s32 mTextureScroll;
    /* 0xe2b8 */ s32 mUpdateFrames;
    /* 0xe2bc */ s32 mTouchFrames;
    /* 0xe2c0 */ s32 mMosaicTimer;
    /* 0xe2c4 */ u8 pad_e2c4[0xec];
    /* 0xe3b0 */ s32 mUnk_e3b0;
    /* 0xe3b4 */ s32 mUnk_e3b4;
    /* 0xe3b8 */ s32 mUnk_e3b8;
    /* 0xe3bc */ s32 mUnk_e3bc;
    /* 0xe3c0 */ s32 mUseAntiAlias;
    /* 0xe3c4 */ s32 mUsePolygonIds;
    /* 0xe3c8 */ s32 mUnk_e3c8;
    /* 0xe3cc */ s32 mSavedVisiblePlanes;
};

void AddLineLoopAtCrossing(CaptureLine *line);

void UpdateCaptureLine(CaptureLine *line);
void UpdateLinePoints(CaptureLine *line, s32 touchX, s32 touchY, s32 minDistance);
void DrawScreenFlash(CaptureLine *line);

void TrimLineToLimit(CaptureLine *line);
void FinishLineCaptures(CaptureLine *line);

void UpdateLineTouch(CaptureLine *line);
void UpdateLineMosaic(CaptureLine *line);

void SpawnLineTypeEffect(CaptureLine *line, Character *character, s32 effectId, Vec3 *pos, s32 lineType, s32 duration);
void UpdateAkuLine(CaptureLine *line);
void UpdateLineTypeTimerFgm(CaptureLine *line);
void SpawnLineLoopTypeEffect(CaptureLine *line, s32 centerX, s32 centerY, s32 loopLength);
void UpdateLineBillboards(CaptureLine *line);

void UpdateLineTypeEffects(CaptureLine *line);
void SpawnKooriPoints(CaptureLine *line, s32 startX, s32 startY);
void UpdateKooriPoints(CaptureLine *line);
void UpdateKooriLine(CaptureLine *line);
void UpdateHonooLine(CaptureLine *line);
void UpdateDenkiLine(CaptureLine *line);
void UpdateDragonLine(CaptureLine *line);
void UpdateKakutouLine(CaptureLine *line);
void UpdateHikouLine(CaptureLine *line);
void UpdateDokuLine(CaptureLine *line);
void UpdateJimenLine(CaptureLine *line);
void UpdateKusaLine(CaptureLine *line);
void IncrementAgedEffectFrames(CaptureLine *line, AgedEffect *effects, s32 count);
void SpawnAgedEffect(EffectHandle *handle, CaptureLine *line, s32 effectId, Vec3 *pos, AgedEffect *effects, s32 count,
                     Vec3 *direction, u16 targetMask);

void ReadLineTouchInput(CaptureLine *line);
void UpdateLineLoops(CaptureLine *line);
void BounceMizuEffect(HitArea *area, HitArea *other);
void UpdateMizuLine(CaptureLine *line);
void SpawnMizuBurst(CaptureLine *line, Vec3 *pos, Vec3 *velocity);
void UpdateIwaLine(CaptureLine *line);
void UpdateMusiLine(CaptureLine *line);
void SpawnGhostEffect(CaptureLine *line, Vec3 *pos);
void UpdateGhostLine(CaptureLine *line);

void SpawnBrokenLineParticles(CaptureLine *line);
void SpawnLineHitParticles(CaptureLine *line);
void BreakCaptureLine(CaptureLine *line);

void AdvanceCaptureLineType(CaptureLine *captureLine);

void RefreshLineLoopDepths(CaptureLine *line);
void RefreshLineEdgePoints(CaptureLine *line, LinePoint *points, s32 count, s32 halfWidth);
s32 SpawnLineParticle(CaptureLine *line, s32 kind, s16 posX, s16 posY, s16 velocityX, s16 velocityY, u8 timer);
void DrawLineParticles(LineParticle *particles, s32 count, s32 frame);
void UpdateLineParticles(LineParticle *particles, s32 count);

s32 GetLineLengthLimit(CaptureLine *line);
void RemoveAllLineCharacters(CaptureLine *line);

void SpawnCaptureLineTypeEffect(CaptureLine *captureLine, Character *character, Vec3 *position, s32 type, s32 duration);
