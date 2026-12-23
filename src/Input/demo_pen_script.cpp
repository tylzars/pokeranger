#include "Input/demo_pen_script.h"
#include "Runtime/array_template_methods.h"
#include "Memory/heap_setting_exchange.h"
#include "Memory/new_and_delete.h"
#include "Runtime/memory_clear.h"
#include "Memory/heap_swap.h"
#include "Input/input_key_getters.h"
#include "Sprite/obj_park.h"
#include "Sprite/obj_set_desc.h"
#include "Sprite/obj_position_and_draw_settings.h"
#include "Math/vector_arithmetic.h"
#include "Message/menu_font_load.h"
#include "Message/text_printer.h"
#include "Effect/effect_alive_test.h"
#include "Effect/effect_handle.h"
#include "Effect/effect_scale_alpha_and_flags.h"
#include "Effect/effect_spawn.h"
#include "Character/character_handle_queries.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Character/character_handle_set.h"
#include "program_exit_and_flush_all.h"
#include "memory_copy_fill_and_search.h"
#include "formatted_print_to_buffer_and_stream.h"
#include "Map/map.h"
#include "Memory/heap_exp_and_heap_mgr.h"
#include "Menu/hp_gauge.h"
#include "Sprite/billboard_pool_alloc.h"
#include "types.h"
#include "Character/character_mgr.h"
#include "Character/character_handle_struct.h"
#include "Script/script_threads.h"
#include "Math/sin_cos.h"
#include "fixed_divide_and_square_root.h"
#include "fixed_arctangent.h"
#include "Input/input_mgr_and_random_player_id.h"

static s32 gDemoPenDebugFrames;
static s32 gDemoPenScriptFrames;

#pragma thumb off

inline HSN::HeapExpBuf::HeapExpBuf(u32 size)
    : std::auto_ptr<u8>(static_cast<u8 *>(AllocBlock(size))), HeapExp((u32 *) get(), size) {}

#pragma thumb on

inline HSN::HeapExpBuf::~HeapExpBuf() {}

template <class T> T ComputeLinearBlend(T startValue, T endValue, s32 ratio) {
    T delta = endValue - startValue;
    return startValue + MUL_FIXED12_ROUNDED(delta, ratio);
}

class DemoPen : public ObjBase {
public:
    DemoPen() : ObjBase(0, 0) {
        Vec3 position;
        LoadDataFile("demo/pen.dat");
        mStandDesc = FindDesc("standObjDesc");
        SetObjDesc(this, mStandDesc, 0, TRUE);
        SetVec(&position, 64, 64, 0x800);
        SetObjPositionVec(this, &position);
    }
    void AddHayateDemo(PtrTable *list);
    void AddHeroineDemo(PtrTable *list);
    void AddDoctor20Demo(PtrTable *list);
    void AddDoctor48Demo(PtrTable *list);
    void AddTapDemo(PtrTable *list);
    void AddArcDemo(PtrTable *list);
    void AddHoldDemo(PtrTable *list);
    void AddTapAndLiftDemo(PtrTable *list);
    void AddGlideDemo(PtrTable *list);

    /* 50 */ u8 *mStandDesc;
};

class Com {
public:
    Com(s32 frameCount) : mFrameCount(frameCount) {}
    virtual BOOL AdvancePen(u32 step, Vec3 *point) = 0;

    /* 04 */ s32 mFrameCount;
};

class ComDebug : public Com {
public:
    ComDebug(s32 frameCount, const char *const &label) : Com(frameCount), mLabel(label) {}
    virtual BOOL AdvancePen(u32 step, Vec3 *point) {
        gDemoPenDebugFrames = gDemoPenScriptFrames;
        return TRUE;
    }
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }

    /* 08 */ const char *mLabel;
};

class ComWait : public Com {
public:
    ComWait(s32 frameCount, s32 penState) : Com(frameCount), mPenState(penState) {}
    virtual BOOL AdvancePen(u32 step, Vec3 *point) {
        point->z = mPenState;
        if (step >= mFrameCount) {
            return TRUE;
        }
        return FALSE;
    }
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }

    /* 08 */ s32 mPenState;
};

class ComLinear : public Com {
public:
    ComLinear(s32 frameCount, s32 penState, s32 endX, s32 endY)
        : Com(frameCount), mPenState(penState), mEndX(endX), mEndY(endY) {}
    virtual BOOL AdvancePen(u32 step, Vec3 *point);
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }

    /* 08 */ s32 mPenState;
    /* 0c */ s32 mStartX;
    /* 10 */ s32 mStartY;
    /* 14 */ s32 mEndX;
    /* 18 */ s32 mEndY;
};

class ComArc : public Com {
public:
    ComArc(s32 frameCount, s32 penState, s32 centerX, s32 centerY, s32 innerRadius, s32 innerSweep, s32 outerSweep)
        : Com(frameCount), mPenState(penState), mCenterX(centerX), mCenterY(centerY), mInnerRadius(innerRadius),
          mInnerSweep(innerSweep), mOuterSweep(outerSweep) {}
    virtual BOOL AdvancePen(u32 step, Vec3 *point);
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }

    /* 08 */ s32 mPenState;
    /* 0c */ s32 mCenterX;
    /* 10 */ s32 mCenterY;
    /* 14 */ s32 mInnerRadius;
    /* 18 */ s32 mStartDistance;
    /* 1c */ s32 mStartAngle;
    /* 20 */ s32 mInnerSweep;
    /* 24 */ s32 mOuterSweep;
};

struct DemoPenPoint : public Vec3 {
    DemoPenPoint() {
        x = 0;
        y = 0;
        z = DEMO_PEN_HIDDEN;
    }
};

struct ComDeleter {
    void operator()(Com *com) const {
        delete com;
    }

    /* 00 */ s8 mUnk_00;
};

template <class T, class F> inline F RunCallbackOnRange(T first, T end, F func) {
    for (; first != end; ++first) {
        func(*first);
    }
    return func;
}

// Plays a demonstration of pen input: runs its commands in order and moves the pen.
class DemoPenScript {
public:
    DemoPenScript() : mScriptFrames(0), mCommandFrames(0), mHeap(0x800) {
        mCommands.ReservePtrTable(0x80);
        mCurrentCommand = mCommands.GetPtrTableEnd();
        SetObjParked(&mPen, TRUE);
    }
    ~DemoPenScript() {
        RunCallbackOnRange(mCommands.GetPtrTableBegin(), mCommands.GetPtrTableEnd(), ComDeleter());
    }
    void StartDemoPenScript(s32 demoId);
    void UpdateDemoPenScript();
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }

    /* 00 */ DemoPen mPen;
    /* 54 */ s32 mScriptFrames;
    /* 58 */ s32 mCommandFrames;
    /* 5c */ DemoPenPoint mPoint;
    /* 68 */ HSN::HeapExpBuf mHeap;
    /* a0 */ PtrTable mCommands;
    /* ac */ ComPosition mCurrentCommand;
};

void DemoPenScript::UpdateDemoPenScript() {
    ComPosition *current;
    Com **command;
    Com **end;
    InputMgr *inputMgr;
    s32 keys;
    s32 penDown;
    s32 posY;
    if (mCurrentCommand.mPosition == mCommands.mItems + mCommands.mCount) {
        return;
    }
    gDemoPenScriptFrames = mScriptFrames;
    current = &mCurrentCommand;
    for (;;) {
        command = mCurrentCommand.mPosition;
        if ((*command)->AdvancePen(mCommandFrames++, &mPoint) == FALSE) {
            break;
        }
        end = mCommands.mItems + mCommands.mCount;
        current->mPosition++;
        if (mCurrentCommand.mPosition == end) {
            return;
        }
        mCommandFrames = 0;
    }
    mScriptFrames++;
    keys = mPoint.z == DEMO_PEN_DOWN ? KEY_TOUCH : 0;
    posY = mPoint.y;
    inputMgr = gInputMgr;
    inputMgr->mDemoPenInput[0] = mPoint.x;
    inputMgr->mDemoPenInput[1] = posY;
    inputMgr->mDemoPenInput[2] = keys;
    SetObjPosition(&mPen, gInputMgr->mCaptureLineInput.mTouchX, gInputMgr->mCaptureLineInput.mTouchY);
    penDown = (GetHeldKeys(&gInputMgr->mCaptureLineInput) & KEY_TOUCH) != 0 ? 1 : 0;
    SetObjAnim(&mPen, penDown);
    SetObjParked(&mPen, mPoint.z == DEMO_PEN_HIDDEN ? 1 : 0);
}

void DemoPenScript::StartDemoPenScript(s32 demoId) {
    RunCallbackOnRange(mCommands.GetPtrTableBegin(), mCommands.GetPtrTableEnd(), ComDeleter());
    mCommands.Clear();
    HeapSwap heapScope(&mHeap);
    mCommandFrames = 0;
    mScriptFrames = mCommandFrames;
    mCurrentCommand.mPosition = mCommands.mItems;
    switch (demoId) {
        case 0:
            mPen.AddHayateDemo(&mCommands);
            break;
        case 1:
            mPen.AddHeroineDemo(&mCommands);
            break;
        case 10:
            mPen.AddDoctor20Demo(&mCommands);
            break;
        case 11:
            mPen.AddDoctor48Demo(&mCommands);
            break;
        case 21:
            mPen.AddTapDemo(&mCommands);
            break;
        case 22:
            mPen.AddArcDemo(&mCommands);
            break;
        case 23:
            mPen.AddHoldDemo(&mCommands);
            break;
        case 24:
            mPen.AddTapAndLiftDemo(&mCommands);
            break;
        case 25:
            mPen.AddGlideDemo(&mCommands);
            break;
    }
}

DemoPenHandle::DemoPenHandle() {
    HeapSettingsScope heapScope;
    mScript = new DemoPenScript;
}

DemoPenHandle::~DemoPenHandle() {
    delete mScript;
}

void DemoPenHandle::UpdateDemoPenHandle() {
    mScript->UpdateDemoPenScript();
}

void DemoPenHandle::StartDemoPenHandle(s32 demoId) {
    mScript->StartDemoPenScript(demoId);
}

BOOL DemoPenHandle::IsDemoPenHandleFinished() {
    if (mScript->mCurrentCommand.mPosition == mScript->mCommands.mItems + mScript->mCommands.mCount) {
        return TRUE;
    }
    return FALSE;
}

BOOL ComLinear::AdvancePen(u32 step, Vec3 *point) {
    s32 ratio;
    if (step == 0) {
        mStartX = point->x;
        mStartY = point->y;
    } else {
        ratio = DivideFixed(step << 12, mFrameCount << 12);
        point->x = ComputeLinearBlend(mStartX, mEndX, ratio);
        point->y = ComputeLinearBlend(mStartY, mEndY, ratio);
    }
    point->z = mPenState;
    if (step >= mFrameCount) {
        return TRUE;
    }
    return FALSE;
}

// Step 0 records the start radius and angle; later steps move along two sweeps around the centre.
BOOL ComArc::AdvancePen(u32 step, Vec3 *point) {
    s32 offsetX;
    s32 offsetY;
    s64 ratio;
    s32 angle;
    s32 tableAngle;
    s32 cosine;
    s32 sine;
    if (step == 0) {
        offsetX = TO_FIXED12(point->x - mCenterX);
        offsetY = TO_FIXED12(point->y - mCenterY);
        mStartDistance =
            FROM_FIXED12(FX_Sqrt(MUL_FIXED12_ROUNDED(offsetX, offsetX) + MUL_FIXED12_ROUNDED(offsetY, offsetY)));
        mStartAngle = FX_Atan2Idx(offsetY, offsetX) >> 4;
    } else {
        ratio = DivideFixed(step << 12, mFrameCount << 12);
        angle = mStartAngle + MUL_FIXED12_ROUNDED(mInnerSweep, ratio);
        tableAngle = ((angle << 4) & 0xffff) >> 4;
        cosine = gSinCosTable[tableAngle * 2 + 1];
        sine = gSinCosTable[tableAngle * 2];
        point->x = mCenterX + MUL_FIXED12_ROUNDED(cosine, mInnerRadius);
        point->y = mCenterY + MUL_FIXED12_ROUNDED(sine, mInnerRadius);
        angle = mStartAngle + MUL_FIXED12_ROUNDED(mOuterSweep, ratio);
        tableAngle = ((angle << 4) & 0xffff) >> 4;
        cosine = gSinCosTable[tableAngle * 2 + 1];
        sine = gSinCosTable[tableAngle * 2];
        point->x += MUL_FIXED12_ROUNDED(cosine, mStartDistance - mInnerRadius);
        point->y += MUL_FIXED12_ROUNDED(sine, mStartDistance - mInnerRadius);
    }
    point->z = mPenState;
    if (step >= mFrameCount) {
        return TRUE;
    }
    return FALSE;
}

void DemoPen::AddHayateDemo(PtrTable *list) {
    HeapSettingsScope heapScope;
    list->AddCom(new ComWait(60, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "HAYATE_30"));
    list->AddCom(new ComLinear(60, DEMO_PEN_HIDDEN, 40, 112));
    list->AddCom(new ComWait(60, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(60, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComDebug(0, "HAYATE_31"));
    list->AddCom(new ComLinear(20, DEMO_PEN_DOWN, 64, 64));
    list->AddCom(new ComArc(60, DEMO_PEN_DOWN, 128, 96, 0, 0, 2000));
    list->AddCom(new ComDebug(0, "HAYATE_32"));
    list->AddCom(new ComArc(64, DEMO_PEN_DOWN, 128, 96, 0, 0, 2500));
    list->AddCom(new ComDebug(0, "HAYATE_33"));
    list->AddCom(new ComArc(116, DEMO_PEN_DOWN, 128, 96, 10, 1000, 9500));
    list->AddCom(new ComDebug(0, "HAYATE_34"));
    list->AddCom(new ComArc(10, DEMO_PEN_DOWN, 128, 96, 0, 0, 100));
    list->AddCom(new ComWait(120, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(180, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "HAYATE_35"));
    list->AddCom(new ComLinear(30, DEMO_PEN_HIDDEN, 64, 96));
    list->AddCom(new ComWait(60, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComArc(60, DEMO_PEN_DOWN, 128, 96, 0, 0, 1024));
    list->AddCom(new ComDebug(0, "HAYATE_36"));
    list->AddCom(new ComWait(60, DEMO_PEN_DOWN));
    list->AddCom(new ComLinear(60, DEMO_PEN_UP, 128, 64));
    list->AddCom(new ComArc(60, DEMO_PEN_DOWN, 64, 64, 0, 0, 1024));
    list->AddCom(new ComWait(60, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "HAYATE_37"));
    list->AddCom(new ComWait(30, DEMO_PEN_HIDDEN));
    list->AddCom(new ComLinear(30, DEMO_PEN_UP, 128, 160));
    list->AddCom(new ComArc(60, DEMO_PEN_DOWN, 128, 96, 0, 0, 1024));
    list->AddCom(new ComWait(20, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(10, DEMO_PEN_UP));
    list->AddCom(new ComDebug(0, "HAYATE_38"));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComLinear(30, DEMO_PEN_UP, 192, 96));
    list->AddCom(new ComArc(60, DEMO_PEN_DOWN, 128, 96, 0, 0, 1024));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "HAYATE_39"));
    list->AddCom(new ComLinear(60, DEMO_PEN_HIDDEN, 64, 120));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComLinear(15, DEMO_PEN_DOWN, 64, 96));
    list->AddCom(new ComArc(225, DEMO_PEN_DOWN, 128, 96, 10, 1000, 26800));
    list->AddCom(new ComDebug(0, "HAYATE_41"));
    list->AddCom(new ComWait(60, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(60, DEMO_PEN_UP));
    list->AddCom(new ComWait(90, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "HAYATE_42"));
}

void DemoPen::AddHeroineDemo(PtrTable *list) {
    list->AddCom(new ComWait(60, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "HIROINE_HIRO_04"));
    list->AddCom(new ComWait(90, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "HIROINE_HIRO_05"));
    list->AddCom(new ComLinear(10, DEMO_PEN_HIDDEN, 140, 140));
    list->AddCom(new ComWait(60, DEMO_PEN_UP));
    list->AddCom(new ComWait(60, DEMO_PEN_DOWN));
    list->AddCom(new ComArc(300, DEMO_PEN_DOWN, 128, 76, 10, 1000, 32000));
    list->AddCom(new ComDebug(0, "HIROINE_HIRO_06"));
    list->AddCom(new ComWait(60, DEMO_PEN_DOWN));
    list->AddCom(new ComDebug(0, "HIRONE_HIRO_09"));
    list->AddCom(new ComLinear(60, DEMO_PEN_UP, 245, 180));
    list->AddCom(new ComWait(60, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "HEROINE_HERO_07"));
    list->AddCom(new ComLinear(60, DEMO_PEN_HIDDEN, 64, 64));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComLinear(60, DEMO_PEN_UP, 96, 88));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "HEROINE_HERO_08"));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComLinear(40, DEMO_PEN_UP, 128, 32));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_HIDDEN));
}

void DemoPen::AddDoctor20Demo(PtrTable *list) {
    list->AddCom(new ComWait(60, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "DOCTOR_20"));
    list->AddCom(new ComLinear(120, DEMO_PEN_HIDDEN, 64, 180));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComLinear(60, DEMO_PEN_UP, 245, 180));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(60, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComDebug(0, "DOCTOR_21"));
    list->AddCom(new ComLinear(60, DEMO_PEN_HIDDEN, 64, 64));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComLinear(40, DEMO_PEN_UP, 96, 88));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(60, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComLinear(60, DEMO_PEN_UP, 160, 88));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(60, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComLinear(40, DEMO_PEN_UP, 128, 88));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(60, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "DOCTOR_22"));
    list->AddCom(new ComLinear(30, DEMO_PEN_HIDDEN, 128, 88));
    list->AddCom(new ComWait(20, DEMO_PEN_UP));
    list->AddCom(new ComLinear(40, DEMO_PEN_UP, 160, 88));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(60, DEMO_PEN_UP));
    list->AddCom(new ComDebug(0, "DOCTOR_23"));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComLinear(60, DEMO_PEN_UP, 128, 32));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_HIDDEN));
    list->AddCom(new ComLinear(30, DEMO_PEN_HIDDEN, 192, 96));
    list->AddCom(new ComWait(20, DEMO_PEN_UP));
    list->AddCom(new ComWait(20, DEMO_PEN_DOWN));
    list->AddCom(new ComArc(20, DEMO_PEN_DOWN, 128, 96, 0, 0, 1024));
    list->AddCom(new ComWait(20, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(20, DEMO_PEN_UP));
    list->AddCom(new ComLinear(40, DEMO_PEN_UP, 64, 96));
    list->AddCom(new ComWait(20, DEMO_PEN_UP));
    list->AddCom(new ComWait(20, DEMO_PEN_DOWN));
    list->AddCom(new ComLinear(10, DEMO_PEN_DOWN, 128, 125));
    list->AddCom(new ComWait(20, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(20, DEMO_PEN_UP));
    list->AddCom(new ComDebug(0, "DOCTOR_24"));
    list->AddCom(new ComWait(20, DEMO_PEN_UP));
    list->AddCom(new ComLinear(30, DEMO_PEN_UP, 192, 96));
    list->AddCom(new ComWait(20, DEMO_PEN_UP));
    list->AddCom(new ComWait(20, DEMO_PEN_DOWN));
    list->AddCom(new ComArc(30, DEMO_PEN_DOWN, 128, 0, 0, 0, 512));
    list->AddCom(new ComDebug(0, "DOCTOR_25"));
    list->AddCom(new ComArc(30, DEMO_PEN_DOWN, 128, 0, 0, 0, 512));
    list->AddCom(new ComWait(90, DEMO_PEN_DOWN));
    list->AddCom(new ComDebug(0, "DOCTOR_26"));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComLinear(30, DEMO_PEN_UP, 64, 96));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComArc(120, DEMO_PEN_DOWN, 128, 96, 10, 100, 10000));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(120, DEMO_PEN_HIDDEN));
}

void DemoPen::AddDoctor48Demo(PtrTable *list) {
    list->AddCom(new ComLinear(60, DEMO_PEN_HIDDEN, 64, 180));
    list->AddCom(new ComDebug(0, "DOCTOR_48"));
    list->AddCom(new ComWait(10, DEMO_PEN_HIDDEN));
    list->AddCom(new ComWait(50, DEMO_PEN_UP));
    list->AddCom(new ComLinear(60, DEMO_PEN_UP, 245, 180));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "DOCTOR_49"));
    list->AddCom(new ComLinear(30, DEMO_PEN_HIDDEN, 128, 96));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComLinear(60, DEMO_PEN_UP, 160, 88));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComLinear(40, DEMO_PEN_UP, 128, 32));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(30, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "DOCTOR_50"));
    list->AddCom(new ComLinear(30, DEMO_PEN_HIDDEN, 64, 96));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(10, DEMO_PEN_DOWN));
    list->AddCom(new ComDebug(0, "DOCTOR_51"));
    list->AddCom(new ComWait(50, DEMO_PEN_DOWN));
    list->AddCom(new ComDebug(0, "DOCTOR_52"));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(90, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "DOCTOR_53"));
    list->AddCom(new ComLinear(30, DEMO_PEN_UP, 32, 96));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComArc(100, DEMO_PEN_DOWN, 96, 96, 20, -200, 10000));
    list->AddCom(new ComDebug(0, "DOCTOR_54"));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(120, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "DOCTOR_55"));
    list->AddCom(new ComLinear(30, DEMO_PEN_HIDDEN, 28, 96));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(60, DEMO_PEN_DOWN));
    list->AddCom(new ComDebug(0, "DOCTOR_56"));
    list->AddCom(new ComLinear(90, DEMO_PEN_DOWN, 60, 96));
    list->AddCom(new ComWait(30, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "DOCTOR_57"));
    list->AddCom(new ComLinear(30, DEMO_PEN_HIDDEN, 192, 96));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(60, DEMO_PEN_DOWN));
    list->AddCom(new ComDebug(0, "DOCTOR_58"));
    list->AddCom(new ComWait(180, DEMO_PEN_DOWN));
    list->AddCom(new ComDebug(0, "DOCTOR_59"));
    list->AddCom(new ComWait(40, DEMO_PEN_DOWN));
    list->AddCom(new ComLinear(2, DEMO_PEN_DOWN, 172, 76));
    list->AddCom(new ComLinear(2, DEMO_PEN_UP, 172, 76));
    list->AddCom(new ComWait(20, DEMO_PEN_UP));
    list->AddCom(new ComLinear(30, DEMO_PEN_UP, 192, 96));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(60, DEMO_PEN_DOWN));
    list->AddCom(new ComLinear(2, DEMO_PEN_DOWN, 172, 96));
    list->AddCom(new ComLinear(2, DEMO_PEN_UP, 172, 96));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(240, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "DOCTOR_61"));
    list->AddCom(new ComWait(60, DEMO_PEN_HIDDEN));
    list->AddCom(new ComDebug(0, "DOCTOR_62"));
}

void DemoPen::AddTapDemo(PtrTable *list) {
    list->AddCom(new ComLinear(1, DEMO_PEN_HIDDEN, 107, 116));
    list->AddCom(new ComWait(59, DEMO_PEN_UP));
    list->AddCom(new ComWait(60, DEMO_PEN_DOWN));
}

void DemoPen::AddArcDemo(PtrTable *list) {
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComArc(40, DEMO_PEN_DOWN, 50, 70, 0, 0, -850));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
}

void DemoPen::AddHoldDemo(PtrTable *list) {
    list->AddCom(new ComLinear(1, DEMO_PEN_DOWN, 104, 25));
    list->AddCom(new ComWait(119, DEMO_PEN_DOWN));
}

void DemoPen::AddTapAndLiftDemo(PtrTable *list) {
    list->AddCom(new ComLinear(30, DEMO_PEN_HIDDEN, 104, 25));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
    list->AddCom(new ComWait(60, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
}

void DemoPen::AddGlideDemo(PtrTable *list) {
    list->AddCom(new ComLinear(1, DEMO_PEN_UP, 104, 25));
    list->AddCom(new ComLinear(59, DEMO_PEN_UP, 54, 100));
    list->AddCom(new ComWait(30, DEMO_PEN_DOWN));
    list->AddCom(new ComWait(30, DEMO_PEN_UP));
}
