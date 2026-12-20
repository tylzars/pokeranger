#include "code_020cff94.h"
#include "code_020cf668.h"
#include "card_rom_backup_access.h"
#include "code_020d058c.h"
#include "code_020c5b4c.h"
#include "code_020cf694.h"
#include "code_020c615c.h"
#include "thread_scheduler_2.h"
#include "card_backup_identify_and_requests.h"

void func_020c63a4(u16 *queue);
void func_020c6418(u16 *queue);
extern CARDiCommon gAccessState;

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void MI_StopDma(u32 dmaNo);
void func_020cf8dc(void (*a)(void *b));
void *OS_GetDTCMAddress(void);
void IC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_StoreRange(const void *startAddr, u32 nBytes);
void DC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_WaitWriteBufferEmpty(void);
void OS_SetIrqFunction(u32 intrBit, void (*function)(u32));
void MIi_CardDmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size);

// non-matching: size: 4 bytes larger; the load at +0xe0 in the first loop: ldr r0, [r1, #0xe0] after mov r1, r6 vs ldr
// r0, [r6, #0xe0]
void func_020cff94(u32 a, u32 b, u8 *c, u32 d, void (*e)(void *a), void *f, s32 g) {
    CARDiCommon *r = &gAccessState;
    Unk020f90a0 *k = &data_020f90a0;
    u32 h;

    CARD_CheckEnabled();
    h = OS_DisableInterrupts();
    while (r->mFlag & 4) {
        func_020c6418(&r->mBusyQ);
    }
    r->mFlag |= 4;
    r->mCallback = e;
    r->mCallbackArg = f;
    OS_RestoreInterrupts(h);
    r->mDma = a;
    r->mSrc = (u8 *) (b + data_020f9080);
    r->mDst = c;
    r->mLen = d;
    if (a <= 3) {
        MI_StopDma(a);
    }
    if (func_020d0260(k) != 0) {
        if (g == 0) {
            func_020cff04();
        }
        return;
    }
    if (g != 0) {
        func_020cf8dc(func_020d00bc);
        return;
    }
    r->mCurTh = data_020f699c.mUnk_08;
    func_020d00bc(r);
}

// non-matching: size: 12 bytes larger; the address of the member at +0xdc: pool word vs add r0, r7, #0xdc; the update
// of +0xe0: load into r2 through a copy of r7 vs r7 used directly
void func_020d00bc(void *a) {
    Unk020f90a0 *k = &data_020f90a0;
    CARDiCommon *r;
    void (*b)(void *a);
    void *c;
    u32 d;

    if (func_020d058c(k) != 0) {
        ((void (*)(Unk020f90a0 *)) k->mUnk_00)(k);
    }
    r = &gAccessState;
    r->mCmd->mUnk_00 = 0;
    b = r->mCallback;
    c = r->mCallbackArg;
    d = OS_DisableInterrupts();
    r->mFlag = r->mFlag & ~0xc;
    func_020c63a4(&r->mBusyQ);
    if (r->mFlag & 0x10) {
        OS_WakeupThreadDirect(&r->mThread);
    }
    OS_RestoreInterrupts(d);
    if (b != 0) {
        b(c);
    }
}

// non-matching: size: 4 bytes smaller; the word at +0x1c: one load reused after the compare vs three loads at +0x18,
// +0x1c, +0x20 after the compare
void func_020d0160(Unk020f90a0 *a) {
    CARDiCommon *r = &gAccessState;
    u32 *d;
    u32 *b = a->mUnk_20;
    u32 c;
    u32 e;
    u32 f;
    u32 g;
    u32 h;
    u32 i;
    u32 j;

    c = -512;
    while (1) {
        e = (u32) r->mSrc;
        f = e & c;
        if (f != e || (((u32) (d = (u32 *) r->mDst)) & 3) != 0 || r->mLen < 0x200) {
            d = b;
            a->mUnk_08 = f;
        }
        CARDi_SetRomOp((f >> 8) | 0xb7000000, f << 24);
        reg_MI_MCCNT1 = a->mUnk_04;
        g = 0;
        do {
            e = reg_MI_MCCNT1;
            if (e & 0x800000) {
                f = reg_MI_MCD1;
                if (g < 0x200) {
                    d[g] = f;
                    g++;
                }
            }
        } while (e & 0x80000000);
        if (d == (u32 *) r->mDst) {
            h = (u32) r->mSrc + 0x200;
            i = (u32) r->mDst + 0x200;
            j = r->mLen - 0x200;
            r->mSrc = (u8 *) h;
            r->mDst = (u8 *) i;
            r->mLen = j;
            if (j == 0) {
                return;
            }
        } else if (func_020d058c(a) == 0) {
            return;
        }
    }
}

// non-matching: size: 4 bytes larger; the two flag values in the range test: r1 and r3 vs r3 and r1
u32 func_020d0260(Unk020f90a0 *a) {
    CARDiCommon *r = &gAccessState;
    u32 e = (u32) r->mDst;
    u32 f = r->mLen;
    u32 b = 0;
    u32 c = 0;
    u32 d = 0;
    u32 g;
    u32 h;
    u32 i;
    u32 j;

    if ((e & 3) == 0 && r->mDma <= 3) {
        g = (u32) OS_GetDTCMAddress();
        h = e + f;
        i = 1;
        j = b;
        if (h > 0x01ff8000) {
            if (e < 0x2000000) {
                j = 1;
            }
        }
        if (j == 0) {
            if (g >= h || g + 0x4000 <= e) {
                i = 0;
            }
        }
        if (i == 0) {
            d = 1;
        }
    }
    if (d != 0) {
        if ((((u32) r->mSrc | f) & 0x1ff) == 0) {
            c = 1;
        }
    }
    if (c != 0 && f != 0) {
        b = 1;
    }
    a->mUnk_04 = (*(u32 *) 0x027ffe60 & ~0x7000000) | 0xa1000000;
    if (b != 0) {
        j = OS_DisableInterrupts();
        IC_InvalidateRange((void *) e, f);
        if ((e & 0x1f) != 0) {
            e -= e & 0x1f;
            DC_StoreRange((void *) e, 0x20);
            DC_StoreRange((void *) (e + f), 0x20);
            f += 0x20;
        }
        DC_InvalidateRange((void *) e, f);
        DC_WaitWriteBufferEmpty();
        OS_SetIrqFunction(0x80000, (void (*)(u32)) func_020d03bc);
        OS_ResetRequestIrqMask(0x80000);
        OS_EnableIrqMask(0x80000);
        OS_RestoreInterrupts(j);
        func_020d0494();
    }
    return b;
}

// non-matching: size: 12 bytes larger; the address of the member at +0xdc: pool word vs add r0, r7, #0xdc; the update
// of +0xe0: load into r2 through a copy of r7 vs r7 used directly
void func_020d03bc(void) {
    CARDiCommon *r;
    void (*a)(void *a);
    void *b;
    u32 c;

    MI_StopDma(gAccessState.mDma);
    gAccessState.mSrc += 0x200;
    gAccessState.mDst += 0x200;
    gAccessState.mLen -= 0x200;
    if (gAccessState.mLen == 0) {
        OS_DisableIrqMask(0x80000);
        OS_ResetRequestIrqMask(0x80000);
        r = &gAccessState;
        r->mCmd->mUnk_00 = 0;
        a = r->mCallback;
        b = r->mCallbackArg;
        c = OS_DisableInterrupts();
        r->mFlag = r->mFlag & ~0xc;
        func_020c63a4(&r->mBusyQ);
        if (r->mFlag & 0x10) {
            OS_WakeupThreadDirect(&r->mThread);
        }
        OS_RestoreInterrupts(c);
        if (a != 0) {
            a(b);
        }
    } else {
        func_020d0494();
    }
}

// non-matching: size: 12 bytes larger; the base address: pool word at each use vs kept in r4; the frame: stmfd {lr}
// plus sub sp, #4 vs push {r4, lr}
void func_020d0494(void) {
    CARDiCommon *r = &gAccessState;
    u32 a;

    MIi_CardDmaCopy32(r->mDma, (void *) 0x04100010, r->mDst, 0x200);
    a = (u32) r->mSrc;
    CARDi_SetRomOp((a >> 8) | 0xb7000000, a << 24);
    reg_MI_MCCNT1 = data_020f90a0.mUnk_04;
}
