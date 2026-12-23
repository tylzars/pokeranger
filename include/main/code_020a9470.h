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

struct ComIterator {
    ComIterator(Com **a) : mPosition(a) {}
    bool operator==(const ComIterator &a) const {
        return mPosition == a.mPosition;
    }
    bool operator!=(const ComIterator &a) const {
        return !(*this == a);
    }
    Com *&operator*() const {
        return *mPosition;
    }
    ComIterator &operator++() {
        ++mPosition;
        return *this;
    }

    /* 00 */ Com **mPosition;
};

struct ComPosition {
    ComPosition() {}
    ComPosition(const ComIterator &a, void *b = 0) : mPosition(a.mPosition) {}
    ComPosition &operator=(const ComPosition &a) {
        mPosition = a.mPosition;
        return *this;
    }

    /* 00 */ Com **mPosition;
};

struct PtrTable : OuterComArray<Com *> {
    PtrTable() {}
    ~PtrTable() {}
    void AddCom(Com *const &item) {
        OuterComArray<Com *>::AddCom(item);
    }
    ComIterator GetPtrTableBegin() {
        return ComIterator(mItems);
    }
    ComIterator GetPtrTableEnd() {
        return ComIterator(mItems + mCount);
    }
    void ReservePtrTable(u32 a) {
        if (a > mCapacity) {
            Reallocate(a);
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
    static void *operator new(unsigned long size, void *place) {
        return place;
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
