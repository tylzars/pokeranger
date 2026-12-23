#pragma once

#include "types.h"
#include "main/code_020b20e8.h"
#include "main/code_020af21c.h"
#include "main/code_0200140c.h"
#include "main/code_02029284.h"
#include "main/code_02000b88.h"
#include "main/code_02000dd8.h"

// Pen state a demo command writes each frame
#define DEMO_PEN_DOWN 0
#define DEMO_PEN_UP 1
#define DEMO_PEN_HIDDEN 2

class Com;

struct Unk020aef18H {
    Unk020aef18H(Com **a) : mUnk_00(a) {}
    bool operator==(const Unk020aef18H &a) const {
        return mUnk_00 == a.mUnk_00;
    }
    bool operator!=(const Unk020aef18H &a) const {
        return !(*this == a);
    }
    Com *&operator*() const {
        return *mUnk_00;
    }
    Unk020aef18H &operator++() {
        ++mUnk_00;
        return *this;
    }

    /* 00 */ Com **mUnk_00;
};

struct Unk020aef18D {
    Unk020aef18D() {}
    Unk020aef18D(const Unk020aef18H &a, void *b = 0) : mUnk_00(a.mUnk_00) {}
    Unk020aef18D &operator=(const Unk020aef18D &a) {
        mUnk_00 = a.mUnk_00;
        return *this;
    }

    /* 00 */ Com **mUnk_00;
};

struct PtrTable : Unk020ac358C<Com *> {
    PtrTable() {}
    ~PtrTable() {}
    void AddCom(Com *const &item) {
        Unk020ac358C<Com *>::AddCom(item);
    }
    Unk020aef18H GetPtrTableBegin() {
        return Unk020aef18H(mUnk_00);
    }
    Unk020aef18H GetPtrTableEnd() {
        return Unk020aef18H(mUnk_00 + mUnk_04);
    }
    void ReservePtrTable(u32 a) {
        if (a > mUnk_08) {
            func_t2(a);
        }
    }
};

class DemoPenScript;

class DemoPenHandle {
public:
    DemoPenHandle();
    ~DemoPenHandle();
    BOOL IsDemoPenHandleFinished();
    void StartDemoPenHandle(s32 demoId);
    void UpdateDemoPenHandle();
    static void *operator new(unsigned long a, void *b) {
        return b;
    }

    /* 00 */ DemoPenScript *mScript;
};

void AddGlideDemo(void *pen, PtrTable *list);
void AddTapAndLiftDemo(void *pen, PtrTable *list);
void AddHoldDemo(void *pen, PtrTable *list);
void AddArcDemo(void *pen, PtrTable *list);
void AddTapDemo(void *pen, PtrTable *list);
void AddDoctor48Demo(void *pen, PtrTable *list);
void AddDoctor20Demo(void *pen, PtrTable *list);
void AddHeroineDemo(void *pen, PtrTable *list);
void AddHayateDemo(void *pen, PtrTable *list);
