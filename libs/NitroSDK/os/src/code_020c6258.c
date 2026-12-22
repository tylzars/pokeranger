#include "code_020c6258.h"
#include "code_020c615c.h"
#include "code_020c64f4.h"
#include "code_020c677c.h"
#include "code_020c6d00.h"
#include "code_020c6d70.h"
#include "code_020c80ec.h"
#include "interrupt_control_4.h"

static u32 data_020f6998;
static Unk020f6994 *data_020f6994;
static Unk020f699cB data_020f698c;
static u32 data_020f6990;
Unk020f699c data_020f699c;
static OSThread data_020f6a84;
OSThread data_020f69f0;
static u32 data_020f6b18[50];

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void ThreadInitContext(OSThread *a, void (*b)(void *), u8 *c);
void func_020c87c4(u32 data, void *destp, u32 size);
extern char SDK_SYS_STACKSIZE[];
extern char SDK_IRQ_STACKSIZE[];

void func_020c65fc(void) {
    s32 i;
    u8 *a;
    s32 c;
    u8 *b;

    if (data_020f6990 != 0) {
        return;
    }
    data_020f6990 = 1;
    for (i = 0; i < 16; i++) {
        data_020f699c.mUnk_14[i] = 0;
    }
    data_020f6994 = (Unk020f6994 *) &data_020f699c.mUnk_08;
    data_020f6a84.mPriority = 16;
    data_020f6a84.mId = 0;
    data_020f6a84.mState = 1;
    data_020f6a84.mNext = 0;
    data_020f6a84.mProfiler = 0;
    data_020f699c.mUnk_14[0] = &data_020f6a84;
    data_020f699c.mUnk_0c = &data_020f6a84;
    data_020f699c.mUnk_08 = &data_020f6a84;
    c = (s32) SDK_SYS_STACKSIZE;
    if (c <= 0) {
        a = (u8 *) (0x027c0060 - c);
    } else {
        a = (u8 *) ((u32) data_027c0000 + 0x3f80 - (u32) SDK_IRQ_STACKSIZE - c);
    }
    b = (u8 *) ((u32) data_027c0000 + 0x3f80 - (u32) SDK_IRQ_STACKSIZE);
    data_020f6a84.mStackTop = b;
    data_020f6a84.mStackBottom = a;
    data_020f6a84.mStackWarningOffset = 0;
    *(u32 *) (b - 4) = 0xfddb597d;
    *(u32 *) data_020f6a84.mStackBottom = 0x7bf9dd5b;
    data_020f6a84.mUnk_90 = 0;
    data_020f699c.mUnk_02 = 16;
    data_020f699c.mUnk_00 = 0;
    data_020f699c.mUnk_04 = 0;
    *(u32 *) 0x027fffa0 = (u32) &data_020f699c;
    func_020c6170(0);
    func_020c64f4(&data_020f69f0, (void (*)(void *)) func_020c615c, 0, data_020f6b18 + 50, 200, 31);
    data_020f69f0.mPriority = 32;
    data_020f69f0.mState = 1;
}

void func_020c64f4(OSThread *a, void (*b)(void *), void *c, void *dv, u32 e, u32 f) {
    u32 s = OS_DisableInterrupts();
    s32 i = func_020c682c();
    u8 *d = (u8 *) dv;
    u8 *p;
    volatile u32 z;

    if (i < 0) {
        OS_RestoreInterrupts(s);
        return;
    }
    a->mPriority = f;
    a->mId = i;
    a->mState = 0;
    a->mProfiler = 0;
    data_020f699c.mUnk_14[i] = a;
    func_020c67c4(a);
    a->mStackTop = d;
    p = d - e;
    a->mStackBottom = p;
    a->mStackWarningOffset = 0;
    *(u32 *) (a->mStackTop - 4) = 0xfddb597d;
    *(u32 *) a->mStackBottom = 0x7bf9dd5b;
    a->mUnk_90 = 0;
    ThreadInitContext(a, b, d - 4);
    a->mR0 = (u32) c;
    a->mLr = func_020c64d8;
    z = 0;
    func_020c87c4(z, p + 4, e - 8);
    a->mQueue = 0;
    a->mMutexQueue.mHead = 0;
    a->mMutexQueue.mTail = 0;
    OS_RestoreInterrupts(s);
}

void func_020c64d8(void) {
    OS_DisableInterrupts();
    func_020c6480();
}

void func_020c6480(void) {
    OSThread *t = data_020f6994->mUnk_00;

    func_020c6de4(t);
    func_020c677c(t);
    data_020f699c.mUnk_14[t->mId] = 0;
    t->mState = 2;
    func_020c63a4(&t->mUnk_90);
    func_020c6258();
    func_020c80ec();
}

void func_020c6418(u16 *a) {
    u32 s = OS_DisableInterrupts();
    OSThread *t = data_020f6994->mUnk_00;

    if (a != 0) {
        *a |= (u16) (1 << t->mId);
    }
    t->mState = 0;
    func_020c6258();
    OS_RestoreInterrupts(s);
}

void func_020c63a4(u16 *a) {
    u32 s = OS_DisableInterrupts();
    u32 m = *a;

    if (m != 0) {
        OSThread *p = data_020f699c.mUnk_0c;

        while (p != 0) {
            if (m & (1 << p->mId)) {
                p->mState = 1;
            }
            p = p->mNext;
        }
        *a = 0;
        func_020c6258();
    }
    OS_RestoreInterrupts(s);
}

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

void OS_WakeupThreadDirect(OSThread *thread) {
    u32 b = OS_DisableInterrupts();

    thread->mState = 1;
    func_020c6258();
    OS_RestoreInterrupts(b);
}

OSThread *func_020c6344(void) {
    OSThread *t;

    for (t = data_020f699c.mUnk_0c; t != 0 && t->mState != 1; t = t->mNext) {
    }
    return t;
}

u32 OS_GetProcMode(void);
u32 OS_SaveContext(OSThread *thread);
void OS_LoadContext(OSThread *thread);

void func_020c6258(void) {
    OSThread *a;
    OSThread *b;
    Unk020f699c *p = &data_020f699c;

    if (data_020f6998 != 0) {
        return;
    }
    if (p->mUnk_04 != 0 || OS_GetProcMode() == 0x12) {
        p->mUnk_00 = 1;
        return;
    }
    a = data_020f6994->mUnk_00;
    b = func_020c6344();
    if (a == b) {
        return;
    }
    if (b == 0) {
        return;
    }
    if (a->mState != 2) {
        if (OS_SaveContext(a) != 0) {
            return;
        }
    }
    if (data_020f698c != 0) {
        data_020f698c(a, b);
    }
    if (p->mUnk_10 != 0) {
        p->mUnk_10(a, b);
    }
    data_020f699c.mUnk_08 = b;
    OS_LoadContext(b);
}
