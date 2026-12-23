#include "Graphics/obj_palette_vram_mgr.h"
#include "Memory/heap_exp_and_heap_mgr.h"
#include "Menu/hp_gauge.h"
#include "Sprite/obj_matrix.h"
#include "Sound/sound_mgr.h"
#include "Runtime/memory_clear.h"
#include "Menu/menu_screens.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "File/compressible_file_open.h"
#include "Sound/fgm_handle_class.h"
#include "file_open_read_and_seek.h"
#include "File/compressible_file.h"
#include "Sprite/obj_position_and_draw_settings.h"
#include "Memory/heap_swap.h"
#include "Sprite/obj_park.h"
#include "Sprite/obj_set_desc.h"
#include "Memory/heap_find_and_current_alloc.h"
#include "Mode/game_main_loop.h"
#include "Sprite/obj_attr_bits_and_parked.h"
#include "Sprite/obj_anim_set_get.h"

InfoHpGaugePointObj::InfoHpGaugePointObj(u16 flags) : InfoHpGaugeObj(flags) {
    mScale = 0x1000;
    mRestAnimId = 0;
    mState = HP_POINT_EMPTY;
    mTimer = 0;
}

InfoHpGaugePointObj::InfoHpGaugePointObj(InfoHpGaugePointObj &source) : InfoHpGaugeObj(source) {
    mScale = source.mScale;
    mRestAnimId = source.mRestAnimId;
    mState = source.mState;
    mTimer = source.mTimer;
}

// Animates one HP point while it empties or fills.
void InfoHpGaugePointObj::UpdateObj() {
    s32 matrix[4];
    switch (mState) {
        case HP_POINT_EMPTY:
        case HP_POINT_FULL:
            SetObjAnim(this, mRestAnimId);
            break;
        case HP_POINT_EMPTYING:
        case HP_POINT_FILLING:
        case HP_POINT_DROP_EMPTYING:
            mTimer = mTimer - 1;
            if (mTimer == 0) {
                SetObjAttrBits(this, 0);
                SetObjPriority(this, 1);
                if (mState == HP_POINT_DROP_EMPTYING) {
                    mState = HP_POINT_DROP_EMPTIED;
                    mTimer = 60;
                } else if (mState == HP_POINT_FILLING) {
                    mState = HP_POINT_FULL;
                    SetObjAnim(this, mRestAnimId);
                } else {
                    mState = HP_POINT_EMPTY;
                    SetObjAnim(this, mRestAnimId);
                }
            } else {
                // It shrinks until ten frames remain, then grows back with the new picture.
                if (mTimer >= 10) {
                    mScale = mScale - 0x200;
                    if (mScale < 0x800) {
                        mScale = 0x800;
                        SetObjAnim(this, 2);
                    }
                } else {
                    mScale = mScale + 0x200;
                    if (mScale > 0x1000) {
                        mScale = 0x1000;
                    }
                    if (mState == HP_POINT_DROP_EMPTYING) {
                        SetObjAnim(this, 4);
                    } else {
                        SetObjAnim(this, mRestAnimId);
                    }
                }
                __clear(matrix, 16);
                matrix[0] = mScale;
                matrix[3] = mScale;
                FreeObjMatrix(this);
                SetObjMatrix(this, matrix);
            }
            break;
        case HP_POINT_DROP_EMPTIED:
            mTimer = mTimer - 1;
            if (mTimer == 0) {
                mState = HP_POINT_EMPTY;
                SetObjAnim(this, mRestAnimId);
            }
            break;
    }
}

void EmptyHpPoint(InfoHpGaugePointObj *point, BOOL dropping, BOOL gradual) {
    if (point->mState == HP_POINT_FILLING) {
        if (GetObjAnim(point) != 2) {
            SetObjAnim(point, 1);
        }
        if (dropping != FALSE) {
            point->mState = HP_POINT_DROP_EMPTYING;
        } else {
            point->mState = HP_POINT_EMPTYING;
        }
    }
    if (point->mState == HP_POINT_FULL) {
        if (gradual == FALSE) {
            point->mState = HP_POINT_EMPTY;
        } else {
            point->mTimer = 20;
            if (dropping != FALSE) {
                point->mState = HP_POINT_DROP_EMPTYING;
            } else {
                point->mState = HP_POINT_EMPTYING;
            }
            point->mScale = 0x1000;
            SetObjAttrBits(point, 0x100);
            SetObjPriority(point, 0);
            SetObjAnim(point, 4);
        }
    }
    point->mRestAnimId = 1;
}

void FillHpPoint(InfoHpGaugePointObj *point, s32 restAnimId, BOOL gradual) {
    u8 state = point->mState;
    if (state == HP_POINT_EMPTYING || state == HP_POINT_DROP_EMPTYING) {
        if (GetObjAnim(point) != 2) {
            SetObjAnim(point, restAnimId);
        }
        point->mState = HP_POINT_FILLING;
    } else if (state == HP_POINT_EMPTY || state == HP_POINT_DROP_EMPTIED) {
        if (gradual == FALSE) {
            point->mState = HP_POINT_FULL;
        } else {
            point->mTimer = 20;
            point->mState = HP_POINT_FILLING;
            point->mScale = 0x1000;
            SetObjAttrBits(point, 0x100);
            SetObjPriority(point, 0);
        }
    }
    point->mRestAnimId = restAnimId;
}

inline HSN::HeapExpBuf::HeapExpBuf(u32 size)
    : std::auto_ptr<u8>(static_cast<u8 *>(AllocBlock(size))), HeapExp((u32 *) get(), size) {}

InfoHpGauge::InfoHpGauge()
    : mHeap(0xf00), mBaseDesc(0), mDiskDesc(0), mPointDesc(0), mBoostDesc(0), mBaseFile(NULL), mDiskFile(NULL),
      mPointFile(NULL), mBoostFile(NULL), mBaseObj(NULL), mDiskObj(NULL), mEffectObj(NULL), mHp(0), mShownHp(-1),
      mHpMax(0), mPrevHpMax(0), mPartnerGaugeFlashMask(0), mPartnerGaugeHopMask(0), mPartnerGauge(0),
      mPrevPartnerGauge(0), mPartnerGaugeMax(0), mPrevPartnerGaugeMax(-1), mPrevPartnerGaugeFraction(0),
      mPartnerGaugeFraction(0), mUnk_118(0), mUnk_11a(0), mSlideX(0), mSlideY(0), mShakeOffsetX(0), mShakeOffsetY(0),
      mUnk_128(0), mPartnerGaugeHopOffset(0), mSlideState(HP_GAUGE_SLIDE_NONE), mLevelFgmId(0), mLevelFgmTimer(0),
      mLevel(8), mHpStepTimer(0), mColorFrames(0), mEffectVisible(FALSE), mShakeOffsetSet(FALSE),
      mDiskTouchEnabled(TRUE), mDropping(FALSE) {
    s32 i;
    for (i = 0; i < 2; i++) {
        mHpDigitObjs[i] = NULL;
        mHpMaxDigitObjs[i] = NULL;
    }
    for (i = 0; i < HP_GAUGE_POINT_COUNT; i++) {
        mPointObjs[i] = NULL;
        mPointBaseObjs[i] = NULL;
    }
    for (i = 0; i < PARTNER_GAUGE_SEGMENT_COUNT; i++) {
        mPartnerGaugeObjs[i] = NULL;
        mPartnerGaugeTimers[i] = 0;
    }
}

inline HSN::HeapExpBuf::~HeapExpBuf() {}

InfoHpGauge::~InfoHpGauge() {
    ReleaseHpGaugeObjs(this);
    FreeBlock(mBoostFile);
    FreeBlock(mPointFile);
    FreeBlock(mDiskFile);
    FreeBlock(mBaseFile);
}

void LoadHpGaugeFiles(InfoHpGauge *gauge) {
    CompressibleFile file;
    DataFile dataFile;
    InitFile(&file);
    ClearDataFile(&dataFile);
    OpenCompressibleFile(&file, "menu/base.dat");
    gauge->mBaseFile = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
    ReadFileData(&file, gauge->mBaseFile, 0);
    DC_FlushRange(gauge->mBaseFile, GetFileDataSize(&file));
    LoadDataFileData(&dataFile, gauge->mBaseFile, GetFileDataSize(&file));
    gauge->mBaseDesc = GetDataFileEntry(&dataFile, 0);
    OpenCompressibleFile(&file, "menu/disk.dat");
    gauge->mDiskFile = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
    ReadFileData(&file, gauge->mDiskFile, 0);
    DC_FlushRange(gauge->mDiskFile, GetFileDataSize(&file));
    LoadDataFileData(&dataFile, gauge->mDiskFile, GetFileDataSize(&file));
    gauge->mDiskDesc = GetDataFileEntry(&dataFile, 0);
    OpenCompressibleFile(&file, "menu/point.dat");
    gauge->mPointFile = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
    ReadFileData(&file, gauge->mPointFile, 0);
    DC_FlushRange(gauge->mPointFile, GetFileDataSize(&file));
    LoadDataFileData(&dataFile, gauge->mPointFile, GetFileDataSize(&file));
    gauge->mPointDesc = (ObjDescEntry *) GetDataFileEntry(&dataFile, 0);
    gauge->mPointDesc->mPalette->mSize = 0x60;
    OpenCompressibleFile(&file, "menu/boost.dat");
    gauge->mBoostFile = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
    ReadFileData(&file, gauge->mBoostFile, 0);
    DC_FlushRange(gauge->mBoostFile, GetFileDataSize(&file));
    LoadDataFileData(&dataFile, gauge->mBoostFile, GetFileDataSize(&file));
    gauge->mBoostDesc = (ObjDescEntry *) GetDataFileEntry(&dataFile, 0);
    if (IsFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

void UpdateHpGaugePositions(InfoHpGauge *gauge) {
    u32 segmentY;
    u32 pointY;
    u32 hpMaxY;
    u32 hpMaxWideY;
    u32 hpY;
    u32 hpWideY;
    u32 diskX;
    s32 diskY;
    u32 pointX;
    s32 x = gauge->mSlideX + gauge->mShakeOffsetX;
    s32 y = gauge->mSlideY + gauge->mShakeOffsetY;
    u32 i;
    if (gauge->mBaseObj == NULL) {
        return;
    }
    SetObjPosition(gauge->mBaseObj, x + 26, y + 19);
    diskY = y + 21;
    diskX = x;
    diskX = diskX + 20;
    SetObjPosition(gauge->mDiskObj, diskX, diskY);
    SetObjPosition(gauge->mEffectObj, diskX, diskY);
    // A leading zero is hidden: the first digit moves off the left and the second is centered.
    if (GetObjAnim(gauge->mHpDigitObjs[0]) != 1) {
        i = 0;
        hpY = y;
        hpY = hpY + 17;
        for (; i < 2; i++) {
            SetObjPosition(gauge->mHpDigitObjs[i], x + (i * 10 + 15), hpY);
        }
    } else {
        i = 0;
        hpWideY = y;
        hpWideY = hpWideY + 17;
        for (; i < 2; i++) {
            SetObjPosition(gauge->mHpDigitObjs[i], x + (i * 36 - 16), hpWideY);
        }
    }
    if (GetObjAnim(gauge->mHpMaxDigitObjs[0]) != 11) {
        i = 0;
        hpMaxY = y;
        hpMaxY = hpMaxY + 31;
        for (; i < 2; i++) {
            SetObjPosition(gauge->mHpMaxDigitObjs[i], x + (i * 6 + 20), hpMaxY);
        }
    } else {
        i = 0;
        hpMaxWideY = y;
        hpMaxWideY = hpMaxWideY + 31;
        for (; i < 2; i++) {
            SetObjPosition(gauge->mHpMaxDigitObjs[i], x + (i * 40 - 16), hpMaxWideY);
        }
    }
    i = 0;
    pointY = y;
    pointY = pointY + 10;
    for (; i < HP_GAUGE_POINT_COUNT; i++) {
        pointX = x + (i * 12 + 50);
        SetObjPosition(gauge->mPointObjs[i], pointX, pointY);
        SetObjPosition(gauge->mPointBaseObjs[i], pointX, pointY);
    }
    i = 0;
    segmentY = y;
    segmentY = segmentY + 28;
    for (; i < PARTNER_GAUGE_SEGMENT_COUNT; i++) {
        if (gauge->mPartnerGaugeHopMask & (1 << i)) {
            SetObjPosition(gauge->mPartnerGaugeObjs[i], x + (i * 36 + 57), y + 28 + gauge->mPartnerGaugeHopOffset);
        } else {
            SetObjPosition(gauge->mPartnerGaugeObjs[i], x + (i * 36 + 57), segmentY);
        }
    }
}

void PlaceHpGaugeOffScreen(InfoHpGauge *gauge) {
    u32 i;
    if (gauge->mBaseObj == NULL) {
        return;
    }
    SetObjPosition(gauge->mBaseObj, -10, -17);
    SetObjPosition(gauge->mDiskObj, -16, -15);
    SetObjPosition(gauge->mEffectObj, -16, -16);
    if (GetObjAnim(gauge->mHpDigitObjs[0]) != 1) {
        for (i = 0; i < 2; i++) {
            SetObjPosition(gauge->mHpDigitObjs[i], i * 10 - 21, -19);
        }
    } else {
        for (i = 0; i < 2; i++) {
            SetObjPosition(gauge->mHpDigitObjs[i], i * 36 - 52, -19);
        }
    }
    if (GetObjAnim(gauge->mHpMaxDigitObjs[0]) != 11) {
        for (i = 0; i < 2; i++) {
            SetObjPosition(gauge->mHpMaxDigitObjs[i], i * 6 - 16, -5);
        }
    } else {
        for (i = 0; i < 2; i++) {
            SetObjPosition(gauge->mHpMaxDigitObjs[i], i * 40 - 52, -5);
        }
    }
    for (i = 0; i < HP_GAUGE_POINT_COUNT; i++) {
        SetObjPosition(gauge->mPointObjs[i], i * 12 + 14, -26);
        SetObjPosition(gauge->mPointBaseObjs[i], i * 12 + 14, -26);
    }
    for (i = 0; i < PARTNER_GAUGE_SEGMENT_COUNT; i++) {
        SetObjPosition(gauge->mPartnerGaugeObjs[i], i * 36 + 21, -8);
    }
}

struct SavedHeap {
    HSN::HeapExpBase *v;
    SavedHeap() {}
    ~SavedHeap() {}
};

void SetHpGaugeShakeOffset(InfoHpGauge *gauge, Vec3 *shake) {
    gauge->mShakeOffsetSet = TRUE;
    gauge->mShakeOffsetX = shake->x * 2;
    gauge->mShakeOffsetY = shake->z * 2;
}

void ClearHpGaugeShakeOffset(InfoHpGauge *gauge) {
    if (gauge->mShakeOffsetSet != FALSE) {
        gauge->mShakeOffsetSet = FALSE;
        gauge->mShakeOffsetX = 0;
        gauge->mShakeOffsetY = 0;
    }
}

static s8 gHpGaugeColorFrames[8][4] = {{8, 14, 22, 28}, {10, 18, 28, 36}, {8, 18, 38, 48}, {8, 18, 38, 48},
                                       {8, 18, 38, 48}, {8, 18, 38, 48},  {8, 18, 38, 48}, {8, 18, 38, 48}};

static signed char gHpGaugePointBaseAnims[15] = {1, 1, 1, 1, 2, 2, 2, 3, 3, 3, 3, 3, 4, 4, 4};

// Creates whichever of the gauge's sprites are missing and lays them out.
void SetupHpGaugeObjs(InfoHpGauge *gauge) {
    // The sprites are allocated from the gauge's own heap.
    SavedHeap previousHeap;
    HSN::HeapExpBase *heapWord = &gauge->mHeap;
    previousHeap.v = ExchangeWord(&gHeapMgr->mCurrentHeap, &heapWord);
    HSN::HeapExpBase *restoreHeap;
    u32 i;
    if (gauge->mPointBaseObjs[0] == NULL) {
        gauge->mPointBaseObjs[0] = new InfoHpGaugeObj(0);
        SetObjDesc(gauge->mPointBaseObjs[0], gauge->mBaseDesc, 1, TRUE);
        SetObjPosition(gauge->mPointBaseObjs[0], 50, 10);
        SetObjAnim(gauge->mPointBaseObjs[0], gHpGaugePointBaseAnims[0]);
        SetObjPriority(gauge->mPointBaseObjs[0], 1);
        for (i = 1; i < HP_GAUGE_POINT_COUNT; i++) {
            gauge->mPointBaseObjs[i] = new InfoHpGaugeObj(*gauge->mPointBaseObjs[0]);
            SetObjPosition(gauge->mPointBaseObjs[i], i * 12 + 50, 10);
            SetObjAnim(gauge->mPointBaseObjs[i], gHpGaugePointBaseAnims[i]);
            SetObjPriority(gauge->mPointBaseObjs[i], 1);
        }
        if (gauge->mBaseObj == NULL) {
            gauge->mBaseObj = new InfoHpGaugeObj(*gauge->mPointBaseObjs[0]);
            SetObjPosition(gauge->mBaseObj, 26, 19);
            SetObjAnim(gauge->mBaseObj, 0);
            SetObjPriority(gauge->mBaseObj, 1);
        }
    }
    if (gauge->mDiskObj == NULL) {
        gauge->mDiskObj = new InfoHpGaugeObj(0);
        SetObjDesc(gauge->mDiskObj, gauge->mDiskDesc, 1, TRUE);
        SetObjPosition(gauge->mDiskObj, 20, 21);
        SetObjAnim(gauge->mDiskObj, 0);
        SetObjPriority(gauge->mDiskObj, 1);
    }
    if (gauge->mHpDigitObjs[0] == NULL) {
        for (i = 0; i < 2; i++) {
            gauge->mHpDigitObjs[i] = new InfoHpGaugeObj(*gauge->mDiskObj);
            SetObjPosition(gauge->mHpDigitObjs[i], i * 10 + 15, 17);
            SetObjAnim(gauge->mHpDigitObjs[i], 1);
            SetObjPriority(gauge->mHpDigitObjs[i], 1);
        }
        for (i = 0; i < 2; i++) {
            gauge->mHpMaxDigitObjs[i] = new InfoHpGaugeObj(*gauge->mDiskObj);
            SetObjPosition(gauge->mHpMaxDigitObjs[i], i * 6 + 20, 31);
            SetObjAnim(gauge->mHpMaxDigitObjs[i], 11);
            SetObjPriority(gauge->mHpMaxDigitObjs[i], 1);
        }
    }
    if (gauge->mPointObjs[0] == NULL) {
        gauge->mPointObjs[0] = new InfoHpGaugePointObj(0);
        SetObjDesc(gauge->mPointObjs[0], (u8 *) gauge->mPointDesc, 3, TRUE);
        SetObjPosition(gauge->mPointObjs[0], 50, 10);
        SetObjPriority(gauge->mPointObjs[0], 1);
        for (i = 1; i < HP_GAUGE_POINT_COUNT; i++) {
            if (gauge->mPointObjs[i] == NULL) {
                gauge->mPointObjs[i] = new InfoHpGaugePointObj(*gauge->mPointObjs[0]);
            }
            SetObjPosition(gauge->mPointObjs[i], i * 12 + 50, 10);
            SetObjAnim(gauge->mPointObjs[i], 1);
            SetObjPriority(gauge->mPointObjs[i], 1);
        }
    }
    if (gauge->mPartnerGaugeObjs[0] == NULL) {
        gauge->mPartnerGaugeObjs[0] = new InfoHpGaugeObj(0x800);
        SetObjDesc(gauge->mPartnerGaugeObjs[0], (u8 *) gauge->mBoostDesc, 4, TRUE);
        SetObjPosition(gauge->mPartnerGaugeObjs[0], 57, 28);
        SetObjPriority(gauge->mPartnerGaugeObjs[0], 1);
        SetObjParked(gauge->mPartnerGaugeObjs[0], TRUE);
    }
    for (i = 1; i < PARTNER_GAUGE_SEGMENT_COUNT; i++) {
        if (gauge->mPartnerGaugeObjs[i] == NULL) {
            gauge->mPartnerGaugeObjs[i] = new InfoHpGaugeObj(*gauge->mPartnerGaugeObjs[0]);
        }
        SetObjPosition(gauge->mPartnerGaugeObjs[i], i * 36 + 57, 28);
        SetObjAnim(gauge->mPartnerGaugeObjs[i], i);
        SetObjPriority(gauge->mPartnerGaugeObjs[i], 1);
    }
    if (gauge->mEffectObj == NULL) {
        gauge->mEffectObj = new InfoHpGaugeObj(*gauge->mPointBaseObjs[0]);
        SetObjPosition(gauge->mEffectObj, 20, 21);
        SetObjAnim(gauge->mEffectObj, 5);
        SetObjParked(gauge->mEffectObj, TRUE);
    }
    restoreHeap = previousHeap.v;
    ExchangeWord(&gHeapMgr->mCurrentHeap, &restoreHeap);
}

void ReleaseHpGaugeObjs(InfoHpGauge *gauge) {
    s32 i;

    for (i = 0; i < HP_GAUGE_POINT_COUNT; i++) {
        if (gauge->mPointObjs[i] != NULL) {
            delete gauge->mPointObjs[i];
            gauge->mPointObjs[i] = NULL;
        }
        if (gauge->mPointBaseObjs[i] != NULL) {
            delete gauge->mPointBaseObjs[i];
            gauge->mPointBaseObjs[i] = NULL;
        }
    }
    for (i = 0; i < PARTNER_GAUGE_SEGMENT_COUNT; i++) {
        if (gauge->mPartnerGaugeObjs[i] != NULL) {
            delete gauge->mPartnerGaugeObjs[i];
            gauge->mPartnerGaugeObjs[i] = NULL;
        }
    }
    if (gauge->mEffectObj != NULL) {
        delete gauge->mEffectObj;
        gauge->mEffectObj = NULL;
    }
    if (gauge->mBaseObj != NULL) {
        delete gauge->mBaseObj;
        gauge->mBaseObj = NULL;
    }
    for (i = 0; i < 2; i++) {
        if (gauge->mHpDigitObjs[i] != NULL) {
            delete gauge->mHpDigitObjs[i];
            gauge->mHpDigitObjs[i] = NULL;
        }
    }
    for (i = 0; i < 2; i++) {
        if (gauge->mHpMaxDigitObjs[i] != NULL) {
            delete gauge->mHpMaxDigitObjs[i];
            gauge->mHpMaxDigitObjs[i] = NULL;
        }
    }
    if (gauge->mDiskObj != NULL) {
        delete gauge->mDiskObj;
        gauge->mDiskObj = NULL;
    }
}

void GetHpGaugeDiskPosition(InfoHpGauge *gauge, s32 *outX, s32 *outY) {
    if (gauge->mDiskObj != NULL) {
        *outX = GetObjX(gauge->mDiskObj);
        *outY = GetObjY(gauge->mDiskObj);
    } else {
        *outX = 20;
        *outY = 21;
    }
}

BOOL IsPointOnHpGaugeDisk(InfoHpGauge *gauge, s32 pointX, s32 pointY) {
    s32 x;
    s32 y;

    if (gauge->mDiskTouchEnabled != FALSE && gauge->mDiskObj != NULL) {
        GetHpGaugeDiskPosition(gauge, &x, &y);
        if (pointX >= x - 16 && pointX <= x + 16 && pointY >= y - 16 && pointY <= y + 16) {
            return TRUE;
        }
    }
    return FALSE;
}

// Updates the HP gauge each frame: the shown HP, the partner gauge and the gauge's sliding.
void UpdateHpGauge(InfoHpGauge *gauge) {
    BOOL parked = TRUE;
    BOOL redraw = FALSE;
    BOOL copyColors;
    s32 i;
    u8 prevLevel;
    u16 prevHp;

    if (gauge->mBaseObj != NULL) {
        parked = IsObjParked(gauge->mBaseObj);
    }
    // Each partner segment has its own timer for flashing and hopping.
    for (i = 0; i < PARTNER_GAUGE_SEGMENT_COUNT; i++) {
        if (gauge->mPartnerGaugeTimers[i] != 0) {
            gauge->mPartnerGaugeTimers[i]--;
            if ((gauge->mPartnerGaugeFlashMask & (1 << i)) != 0 && gauge->mPartnerGaugeTimers[i] == 0) {
                gauge->mPartnerGaugeFlashMask ^= 1 << i;
                redraw = TRUE;
            }
            if ((gauge->mPartnerGaugeHopMask & (1 << i)) != 0) {
                if (gauge->mPartnerGaugeTimers[i] == 0) {
                    gauge->mPartnerGaugeHopMask ^= 1 << i;
                    gauge->mPartnerGaugeHopOffset = 0;
                    redraw = TRUE;
                } else if ((gauge->mPartnerGaugeTimers[i] >> 3 & 1) != 0) {
                    gauge->mPartnerGaugeHopOffset = -36;
                } else {
                    gauge->mPartnerGaugeHopOffset = 0;
                }
            }
        }
    }
    copyColors = FALSE;
    if (gauge->mHpMax != gauge->mPrevHpMax && parked == FALSE) {
        RefreshHpMaxDigits(gauge);
        gauge->mLevel = GetHpGaugeLevel(gauge, gauge->mShownHp - 1);
        copyColors = TRUE;
    }
    if (gauge->mHpStepTimer != 0) {
        gauge->mHpStepTimer--;
    } else {
        // Stay marked as dropping while any point is still animating its loss.
        if (gauge->mDropping != FALSE) {
            gauge->mDropping = FALSE;
            for (i = 0; i < HP_GAUGE_POINT_COUNT; i++) {
                if (gauge->mPointObjs[i] != NULL) {
                    if ((u8) (gauge->mPointObjs[i]->mState + 252) <= 1) {
                        gauge->mDropping = TRUE;
                        break;
                    }
                }
            }
        }
        // HP moves one point at a time, faster going down than up.
        if (gauge->mHp != gauge->mShownHp) {
            if (gauge->mShownHp == -1) {
                gauge->mShownHp = gauge->mHp;
                gauge->mLevel = GetHpGaugeLevel(gauge, gauge->mShownHp - 1);
                if (parked == FALSE) {
                    RefreshHpGaugePoints(gauge, gauge->mShownHp, gauge->mShownHp, TRUE);
                }
                copyColors = TRUE;
            } else {
                prevHp = gauge->mShownHp;
                if (gauge->mHp > gauge->mShownHp) {
                    gauge->mShownHp = gauge->mShownHp + 1;
                    gauge->mHpStepTimer = 6;
                } else {
                    gauge->mShownHp = gauge->mShownHp - 1;
                    if (gauge->mHp != gauge->mShownHp) {
                        gauge->mDropping = TRUE;
                    }
                    gauge->mHpStepTimer = 3;
                }
                if (parked == FALSE) {
                    RefreshHpGaugePoints(gauge, prevHp, gauge->mShownHp, TRUE);
                }
                copyColors = TRUE;
                // Falling to a low level starts its warning sound after a short delay.
                if (gauge->mShownHp > 1) {
                    prevLevel = gauge->mLevel;
                    gauge->mLevel = GetHpGaugeLevel(gauge, gauge->mShownHp - 1);
                    if (gauge->mLevel < prevLevel) {
                        if (gauge->mLevel == HP_LEVEL_LOW) {
                            gauge->mLevelFgmTimer = 45;
                            gauge->mLevelFgmId = SE_ALEART01;
                        } else if (gauge->mLevel == HP_LEVEL_LOWEST) {
                            gauge->mLevelFgmTimer = 45;
                            gauge->mLevelFgmId = SE_ALEART02;
                        }
                    }
                }
            }
        }
    }
    UpdateHpGaugeColors(gauge, gauge->mShownHp, copyColors);
    if (gauge->mLevelFgmTimer != 0) {
        gauge->mLevelFgmTimer--;
        if (gauge->mLevelFgmTimer == 0 && gauge->mHp != 0) {
            gauge->mFgmHandle.Play(gauge->mLevelFgmId);
        }
    }
    if (redraw != FALSE || gauge->mPartnerGaugeMax != gauge->mPrevPartnerGaugeMax ||
        gauge->mPartnerGauge != gauge->mPrevPartnerGauge ||
        gauge->mPartnerGaugeFraction != gauge->mPrevPartnerGaugeFraction) {
        gauge->mPrevPartnerGaugeMax = gauge->mPartnerGaugeMax;
        gauge->mPrevPartnerGauge = gauge->mPartnerGauge;
        gauge->mPrevPartnerGaugeFraction = gauge->mPartnerGaugeFraction;
        if (parked == FALSE) {
            RefreshHpGaugePartner(gauge, gauge->mPartnerGauge);
        }
    }
    // Slide up and left out of the way, all or part, and back.
    switch (gauge->mSlideState) {
        case HP_GAUGE_SLIDE_NONE:
            gauge->mSlideY = 0;
            gauge->mSlideX = gauge->mSlideY;
            break;
        case HP_GAUGE_SLIDE_OUT:
            if (gauge->mSlideY > -36) {
                gauge->mSlideY -= 3;
                gauge->mSlideX -= 3;
            } else {
                gauge->mSlideY = -36;
                gauge->mSlideX = -36;
                gauge->mSlideState = HP_GAUGE_SLIDE_HOLD;
            }
            break;
        case HP_GAUGE_SLIDE_PART_OUT:
            if (gauge->mSlideY > -21) {
                gauge->mSlideY -= 3;
                gauge->mSlideX -= 3;
            } else {
                gauge->mSlideY = -21;
                gauge->mSlideX = -21;
                gauge->mSlideState = HP_GAUGE_SLIDE_HOLD;
            }
            break;
        case HP_GAUGE_SLIDE_BACK:
            if (gauge->mSlideY < 0) {
                gauge->mSlideY += 3;
                gauge->mSlideX += 3;
            } else {
                gauge->mSlideY = 0;
                gauge->mSlideX = 0;
                gauge->mSlideState = HP_GAUGE_SLIDE_NONE;
            }
            break;
        case HP_GAUGE_SLIDE_HOLD:
            break;
    }
    UpdateHpGaugePositions(gauge);
}

void SetHpGaugeHpNow(InfoHpGauge *gauge, s32 hitPoints, s32 hpMax) {
    BOOL parked = TRUE;

    if (gauge->mBaseObj != NULL) {
        parked = IsObjParked(gauge->mBaseObj);
    }
    SetHpGaugeHp(gauge, hitPoints);
    SetHpGaugeHpMax(gauge, hpMax);
    gauge->mShownHp = gauge->mHp;
    if (parked == FALSE) {
        RefreshHpMaxDigits(gauge);
        RefreshHpGaugePoints(gauge, gauge->mShownHp, gauge->mShownHp, TRUE);
    }
    UpdateHpGaugeColors(gauge, gauge->mShownHp, TRUE);
}

void SetHpGaugeHp(InfoHpGauge *gauge, s32 hitPoints) {
    if (hitPoints > HP_GAUGE_HP_MAX) {
        hitPoints = HP_GAUGE_HP_MAX;
    }
    if (hitPoints < 0) {
        hitPoints = 0;
    }
    gauge->mHp = hitPoints;
}

void SetHpGaugeHpMax(InfoHpGauge *gauge, s32 hpMax) {
    if (hpMax > HP_GAUGE_HP_MAX) {
        hpMax = HP_GAUGE_HP_MAX;
    }
    if (hpMax < 0) {
        hpMax = 0;
    }
    gauge->mHpMax = hpMax;
}

void DecrementHpGaugeHp(InfoHpGauge *gauge) {
    if (gauge->mHp > 0) {
        gauge->mHp--;
    }
}

void SetHpGaugePartnerValue(InfoHpGauge *gauge, u32 value) {
    if (value > PARTNER_GAUGE_SEGMENT_COUNT) {
        value = PARTNER_GAUGE_SEGMENT_COUNT;
    }
    gauge->mPartnerGauge = value;
}

void SetHpGaugePartnerFraction(InfoHpGauge *gauge, u32 fraction) {
    if (fraction > 100) {
        fraction = 100;
    }
    gauge->mPartnerGaugeFraction = (u8) fraction;
}

void SetHpGaugePartnerMax(InfoHpGauge *gauge, u32 max) {
    if (max > PARTNER_GAUGE_SEGMENT_COUNT) {
        max = PARTNER_GAUGE_SEGMENT_COUNT;
    }
    gauge->mPartnerGaugeMax = max;
}

void StartHpGaugePartnerHop(InfoHpGauge *gauge, s32 segment) {
    s32 i;

    gauge->mPartnerGaugeHopMask |= 1 << segment;
    gauge->mPartnerGaugeTimers[segment] = 120;
    for (i = 0; i < PARTNER_GAUGE_SEGMENT_COUNT; i++) {
        if (gauge->mPartnerGaugeObjs[i] != NULL) {
            SetObjParked(gauge->mPartnerGaugeObjs[i], TRUE);
        }
    }
}

void AddHpGaugePartnerFraction(InfoHpGauge *gauge, s32 amount) {
    s32 i;
    s32 carry;

    gauge->mPartnerGaugeFraction += amount;
    gauge->mUnk_118 += 50;
    if (gauge->mPartnerGaugeFraction < 0) {
        gauge->mPartnerGauge += gauge->mPartnerGaugeFraction / 100 - 1;
        gauge->mPartnerGaugeFraction = gauge->mPartnerGaugeFraction % 100 + 100;
        if (gauge->mPartnerGauge < 0) {
            gauge->mPartnerGauge = 0;
            gauge->mPartnerGaugeFraction = 0;
        }
    } else if (gauge->mPartnerGaugeFraction >= 100) {
        carry = gauge->mPartnerGaugeFraction / 100;
        gauge->mPartnerGaugeFraction %= 100;
        for (i = 0; i < carry; i++) {
            if (gauge->mPartnerGauge + 1 > gauge->mPartnerGaugeMax) {
                gauge->mPartnerGauge = gauge->mPartnerGaugeMax;
                gauge->mPartnerGaugeFraction = 0;
                break;
            }
            gauge->mPartnerGaugeFlashMask |= 1 << gauge->mPartnerGauge;
            gauge->mPartnerGaugeTimers[gauge->mPartnerGauge] = 60;
            gauge->mPartnerGauge++;
        }
    } else if (gauge->mPartnerGauge >= gauge->mPartnerGaugeMax) {
        gauge->mPartnerGaugeFraction = 0;
    }
}

void SetHpGaugeParked(InfoHpGauge *view, BOOL parked) {
    u32 index;
    if (view->mBaseObj != NULL) {
        SetObjParked(view->mBaseObj, parked);
        SetObjParked(view->mDiskObj, parked);
        if (parked != FALSE) {
            for (index = 0; index < 2; index++) {
                SetObjParked(view->mHpDigitObjs[index], TRUE);
            }
            for (index = 0; index < 2; index++) {
                SetObjParked(view->mHpMaxDigitObjs[index], TRUE);
            }
            for (index = 0; index < HP_GAUGE_POINT_COUNT; index++) {
                SetObjParked(view->mPointBaseObjs[index], TRUE);
                SetObjParked(view->mPointObjs[index], TRUE);
            }
            for (index = 0; index < PARTNER_GAUGE_SEGMENT_COUNT; index++) {
                SetObjParked(view->mPartnerGaugeObjs[index], TRUE);
            }
            SetObjParked(view->mEffectObj, TRUE);
        } else {
            RefreshHpGaugePoints(view, view->mHp, view->mHp, FALSE);
            UpdateHpGaugeColors(view, view->mHp, TRUE);
            RefreshHpGaugePartner(view, view->mPartnerGauge);
            RefreshHpMaxDigits(view);
        }
    }
}

BOOL IsHpGaugeParked(InfoHpGauge *gauge) {
    if (gauge->mBaseObj != NULL) {
        return IsObjParked(gauge->mBaseObj);
    }
    return TRUE;
}

// Fills and empties the gauge's points to show the HP, one bar at a time.
void RefreshHpGaugePoints(InfoHpGauge *view, u16 prevHitPoints, u16 hitPoints, BOOL gradual) {
    u16 barHp = hitPoints;
    s32 count;
    u32 i;
    u32 topIndex;
    s32 zero = 0;
    s32 baseParked = 0;
    s32 pointParked = 0;
    s32 topPointAnim = 0;

    count = view->mHpMax;
    if (count > HP_GAUGE_POINT_COUNT) {
        count = HP_GAUGE_POINT_COUNT;
    }
    // Past one bar only the remainder shows, and a full bar when there is none.
    if (hitPoints >= HP_GAUGE_POINT_COUNT) {
        barHp = hitPoints % HP_GAUGE_POINT_COUNT;
        if (barHp == 0) {
            barHp = HP_GAUGE_POINT_COUNT;
        }
        // Passing into the next or previous bar first resets the points.
        if (prevHitPoints / HP_GAUGE_POINT_COUNT == hitPoints / HP_GAUGE_POINT_COUNT) {
            if (prevHitPoints < hitPoints && barHp == 1) {
                for (i = 0; i < count; i++) {
                    EmptyHpPoint(view->mPointObjs[i], zero, zero);
                }
            }
            if (prevHitPoints > hitPoints && barHp == HP_GAUGE_POINT_COUNT) {
                EmptyHpPoint(view->mPointObjs[0], FALSE, FALSE);
                for (i = 1; i < count; i++) {
                    FillHpPoint(view->mPointObjs[i], 3, FALSE);
                }
            }
        }
    }
    i = 0;
    topIndex = barHp - 1;
    for (; i < count; i++) {
        SetObjParked(view->mPointBaseObjs[i], baseParked);
        SetObjParked(view->mPointObjs[i], pointParked);
        if (i >= barHp) {
            EmptyHpPoint(view->mPointObjs[i], view->mDropping, gradual);
        } else if (i == topIndex) {
            FillHpPoint(view->mPointObjs[i], topPointAnim, gradual);
        } else {
            FillHpPoint(view->mPointObjs[i], 3, gradual);
        }
    }
    for (; i < HP_GAUGE_POINT_COUNT; i++) {
        SetObjParked(view->mPointBaseObjs[i], TRUE);
        SetObjParked(view->mPointObjs[i], TRUE);
    }
    SetObjAnim(view->mHpDigitObjs[0], hitPoints / 10 + 1);
    SetObjAnim(view->mHpDigitObjs[1], hitPoints % 10 + 1);
}

static inline s32 GetPointPaletteAddress(InfoHpGauge *view) {
    return (s32) view->mPointDesc->mPalette->mColors;
}

// Sets the HP points' colors for the HP level and steps their color cycle.
void UpdateHpGaugeColors(InfoHpGauge *view, u16 hitPoints, s32 copy) {
    s32 colorSource;
    s32 secondSource;
    s32 paletteBase;
    s32 level;
    s32 barOffset;
    s32 colorFrame;

    if (view->mPointObjs[0] == NULL) {
        return;
    }
    if (hitPoints != 0) {
        level = GetHpGaugeLevel(view, hitPoints - 1);
    } else {
        level = GetHpGaugeLevel(view, 0);
    }
    if (level == HP_LEVEL_FIRST_BAR) {
        paletteBase = GetPointPaletteAddress(view);
        colorSource = paletteBase + 2;
        secondSource = paletteBase + 18;
    } else if (level == 3) {
        paletteBase = GetPointPaletteAddress(view);
        colorSource = paletteBase + 194;
        secondSource = paletteBase + 2;
    } else if (level >= 4) {
        barOffset = (level - 4) * 64;
        paletteBase = GetPointPaletteAddress(view);
        colorSource = paletteBase + 0x102 + barOffset;
        secondSource = paletteBase + 194 + barOffset;
    } else if (level == HP_LEVEL_LOW) {
        paletteBase = GetPointPaletteAddress(view);
        colorSource = paletteBase + 50;
        secondSource = paletteBase + 18;
    } else {
        paletteBase = GetPointPaletteAddress(view);
        colorSource = paletteBase + 34;
        secondSource = paletteBase + 18;
    }
    if (copy != FALSE) {
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_OBJ_PALETTE, colorSource,
                                       view->mPointObjs[0]->mPaletteVram->mEntry->mBlock->mStart + 50, 14);
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_OBJ_PALETTE, secondSource,
                                       view->mPointObjs[0]->mPaletteVram->mEntry->mBlock->mStart + 18, 14);
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_OBJ_PALETTE, GetPointPaletteAddress(view) + 162,
                                       view->mPointObjs[0]->mPaletteVram->mEntry->mBlock->mStart + 34, 14);
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_OBJ_PALETTE, GetPointPaletteAddress(view) + 242,
                                       view->mPointObjs[0]->mPaletteVram->mEntry->mBlock->mStart + 66, 14);
    }
    if (view->mDropping != FALSE) {
        view->mColorFrames = 0;
    }
    // Each level changes color on its own frames and has its own cycle length.
    if (view->mColorFrames >= gHpGaugeColorFrames[level][3]) {
        view->mColorFrames = 0;
    } else {
        colorFrame = view->mColorFrames;
        if (colorFrame == 0) {
            copy = TRUE;
        } else if (view->mColorFrames == gHpGaugeColorFrames[level][0]) {
            if (level >= 3) {
                colorSource += 16;
            } else {
                colorSource += 64;
            }
            copy = TRUE;
        } else if (colorFrame == gHpGaugeColorFrames[level][1]) {
            if (level >= 3) {
                colorSource += 32;
            } else {
                colorSource += 128;
            }
            copy = TRUE;
        } else if (colorFrame == gHpGaugeColorFrames[level][2]) {
            if (level >= 3) {
                colorSource += 16;
            } else {
                colorSource += 64;
            }
            copy = TRUE;
        }
        view->mColorFrames++;
    }
    if (copy != FALSE) {
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_OBJ_PALETTE, colorSource,
                                       view->mPointObjs[0]->mPaletteVram->mEntry->mBlock->mStart + 2, 14);
    }
}

u8 GetHpGaugeLevel(InfoHpGauge *view, u16 index) {
    s32 half;
    if (index >= HP_GAUGE_POINT_COUNT) {
        return index / HP_GAUGE_POINT_COUNT + HP_LEVEL_FIRST_BAR;
    }
    half = view->mHpMax;
    if (half > HP_GAUGE_POINT_COUNT) {
        half = 8;
    } else {
        half = half - (half >> 1);
    }
    if (index > half) {
        return HP_LEVEL_FIRST_BAR;
    }
    if (index > half - (half >> 1)) {
        return HP_LEVEL_LOW;
    }
    return HP_LEVEL_LOWEST;
}

static signed char gPartnerGaugeSegmentAnims[20] = {0, 4, 8, 12, 0, 4, 8, 12, 1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15};

// mPartnerGaugeFlashMask overrides a segment; else it is filled, split at the fraction, or empty.
void RefreshHpGaugePartner(InfoHpGauge *view, u16 filledCount) {
    u32 filledSize;
    u32 destPalette;
    u32 filledSource;
    u32 restSize;
    u32 restDest;
    u32 restSource;
    s32 filledColors = view->mPartnerGaugeFraction / 10 + 1;
    s32 boostPalette = (s32) view->mBoostDesc->mPalette->mColors;
    destPalette = view->mPartnerGaugeObjs[0]->mPaletteVram->mEntry->mBlock->mStart;
    s32 i = view->mPartnerGaugeMax - 1;
    filledSize = filledColors * 2;
    filledSource = boostPalette;
    filledSource = filledSource + 0x20;
    restSize = (16 - filledColors) * 2;
    restDest = destPalette + filledSize;
    restSource = boostPalette + 0x40 + filledSize;
    s32 row;

    for (; i >= 0; i--) {
        row = i * 4;
        SetObjParked(view->mPartnerGaugeObjs[i], FALSE);
        if ((view->mPartnerGaugeFlashMask & (1 << i)) != 0) {
            SetObjAnim(view->mPartnerGaugeObjs[i], (gPartnerGaugeSegmentAnims + row)[3]);
        } else if (i < filledCount) {
            SetObjAnim(view->mPartnerGaugeObjs[i], (gPartnerGaugeSegmentAnims + row)[1]);
        } else if (i == filledCount) {
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_OBJ_PALETTE, filledSource, destPalette, filledSize);
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_OBJ_PALETTE, restSource, restDest, restSize);
            SetObjAnim(view->mPartnerGaugeObjs[i], gPartnerGaugeSegmentAnims[row]);
        } else {
            SetObjAnim(view->mPartnerGaugeObjs[i], (gPartnerGaugeSegmentAnims + row)[2]);
        }
    }
    for (; i >= 0; i--) {
        SetObjParked(view->mPartnerGaugeObjs[i], FALSE);
    }
}

void RefreshHpMaxDigits(InfoHpGauge *view) {
    view->mPrevHpMax = view->mHpMax;
    SetObjAnim(view->mHpMaxDigitObjs[0], view->mHpMax / 10 + 11);
    SetObjAnim(view->mHpMaxDigitObjs[1], view->mHpMax % 10 + 11);
}

inline InfoHpGaugeObj::~InfoHpGaugeObj() {}

void SetHpGaugeEffectVisible(InfoHpGauge *gauge, BOOL visible) {
    gauge->mEffectVisible = visible;
    if (gauge->mEffectObj != NULL) {
        if (gauge->mEffectVisible != FALSE) {
            SetObjParked(gauge->mEffectObj, FALSE);
        } else {
            SetObjParked(gauge->mEffectObj, TRUE);
        }
    }
}
