#include "main/code_0209f1a8.h"
#include "main/code_02003260.h"
#include "main/code_02002708.h"
#include "main/code_02002770.h"
#include "main/code_02098a3c.h"
#include "types.h"
#include "main/code_020346f0.h"
#include "main/code_02002e6c.h"
#include "main/code_02047210.h"
#include "main/code_02007bc4.h"
#include "main/code_02097e70.h"
#include "main/code_0209abc0.h"

#pragma thumb on

s32 ScriptThread::func_0209f828(s32) {
    s32 secondId = mUnk_34[mStackTop--];
    Unk02003260A *first = func_02003758(data_020f1884, mUnk_34[mStackTop--]);
    Unk02003260A *second = func_02003758(data_020f1884, secondId);
    if (first != NULL && second != NULL) {
        first->vfunc_4c((s32) second, 0);
        first->vfunc_58();
    }
    return 3;
}

// Shows one of two messages for a character and waits until the window is done.
s32 ScriptThread::ScriptShowCharacterMessage(s32 isWaiting) {
    s32 useAltText = mUnk_34[mStackTop--];
    s32 textId = mUnk_34[mStackTop--];
    s32 altTextId = mUnk_34[mStackTop--];
    s32 speakerId = mUnk_34[mStackTop--];
    if (isWaiting == 0) {
        Unk02003260A *speaker = func_02003758(data_020f1884, speakerId);
        if (speaker != NULL) {
            speaker->mUnk_418 &= 0xfffffc1f;
            speaker->mUnk_418 |= 0x100;
            MessageWindow *oldWindow = mMessageWindow;
            if (oldWindow != NULL) {
                delete oldWindow;
            }
            if (useAltText != 0) {
                mMessageWindow = ShowCharacterMessage(1, speakerId, altTextId);
            } else {
                mMessageWindow = ShowCharacterMessage(1, speakerId, textId);
            }
            if ((mUnk_198 | mUnk_19c) != 0) {
                mMessageWindow->func_02099b80(mUnk_19c, mUnk_198);
                mUnk_198 = 0;
                mUnk_19c = 0;
            }
            if (mUnk_194 == 0) {
                MessageWindow *window = mMessageWindow;
                window->mUnk_51 = 2;
                window->mUnk_52 = 1;
            }
        }
        return 1;
    }
    u8 windowBits = mMessageWindow->mUnk_4d;
    if ((windowBits & 2) <= 0 && (windowBits & 8) <= 0) {
        return 1;
    }
    return 3;
}

s32 ScriptThread::func_0209f5d4(s32) {
    s32 operation = mUnk_34[mStackTop--];
    switch (operation) {
        case 0: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = mUnk_34[mStackTop--];
            s32 v = x != 0;
            data_020f18c8->vfunc_70(mPartyIndex, mUnk_34[mStackTop--], y, v);
            mUnk_34[++mStackTop] = 0;
            break;
        }

        case 1: {
            s32 v = data_020f18c8->vfunc_71(mPartyIndex) != 0 ? 1 : 0;
            mUnk_34[++mStackTop] = v;
            break;
        }

        case 2: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = mUnk_34[mStackTop--];
            data_020f18c8->vfunc_72(mPartyIndex, y, x);
            mUnk_34[++mStackTop] = 0;
            break;
        }

        case 3: {
            s32 v = data_020f18c8->vfunc_73(mPartyIndex) != 0 ? 1 : 0;
            mUnk_34[++mStackTop] = v;
            break;
        }
    }

    return 3;
}

s32 ScriptThread::func_0209f4f0(s32) {
    s32 operation = mUnk_34[mStackTop--];
    Unk020346f0H *record = data_020f18c8->vfunc_54(0);
    s32 result = 0;
    switch (operation) {
        case 0:
            result = record->mUnk_06;
            break;
        case 1:
            result = record->mUnk_08;
            break;
        case 2:
            result = record->mUnk_0a;
            break;
        case 3: {
            s32 x = mUnk_34[mStackTop--];
            s32 i = 0;
            s32 n = record->mUnk_06;
            for (; i < n; i++) {
                if (x == record->mUnk_10[i].mUnk_00) {
                    result++;
                }
            }
            break;
        }
        case 4: {
            s32 n;
            s32 i = 0;
            n = record->mUnk_06;
            for (; i < n; i++) {
                if (record->mUnk_10[i].mUnk_04 != 0) {
                    result++;
                }
            }
            break;
        }
        case 5: {
            s32 n;
            s32 x = mUnk_34[mStackTop--];
            s32 i = 0;
            n = record->mUnk_06;
            for (; i < n; i++) {
                if (record->mUnk_10[i].mUnk_04 != 0) {
                    if (x == record->mUnk_10[i].mUnk_00) {
                        result++;
                    }
                }
            }
            break;
        }
        case 6:
            result = record->mUnk_0c;
            break;
    }
    mUnk_34[++mStackTop] = result;
    return 3;
}

s32 ScriptThread::func_0209f2c4(s32) {
    s32 operation = mUnk_34[mStackTop--];
    switch (operation) {
        case 0: {
            s32 v = func_0209ba74(data_020f475c, mUnk_34[mStackTop--]);
            mUnk_34[++mStackTop] = v;
            break;
        }
        case 1: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = mUnk_34[mStackTop--];
            func_0209b7a8(data_020f475c, mPartyIndex, y, x);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 2:
            data_020f475c->mUnk_454 |= mUnk_34[mStackTop--];
            ++mStackTop;
            mUnk_34[mStackTop] = 0;
            break;
        case 3: {
            s32 v = func_0209ba30(data_020f475c, mUnk_34[mStackTop--]);
            mUnk_34[++mStackTop] = v;
            break;
        }
        case 4: {
            s32 x = mUnk_34[mStackTop--];
            data_020f475c->mUnk_458 = x;
            ++mStackTop;
            mUnk_34[mStackTop] = 0;
            break;
        }
        case 5: {
            Unk02003260A *p = func_02003758(data_020f1884, mUnk_34[mStackTop--]);
            if (p != NULL) {
                data_020f475c->mUnk_460 = p->vfunc_30();
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 6: {
            s32 x = mUnk_34[mStackTop--];
            data_020f475c->mUnk_464 = x;
            ++mStackTop;
            mUnk_34[mStackTop] = 0;
            break;
        }
        case 7: {
            s32 x = mUnk_34[mStackTop--];
            data_020f475c->mUnk_468 = x;
            ++mStackTop;
            mUnk_34[mStackTop] = 0;
            break;
        }
        case 8: {
            s32 x = mUnk_34[mStackTop--];
            data_020f18c8->vfunc_75(mPartyIndex, x);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 9: {
            s32 x = mUnk_34[mStackTop--];
            data_020f475c->mUnk_45c = x;
            ++mStackTop;
            mUnk_34[mStackTop] = 0;
            break;
        }
    }
    return 3;
}

s32 ScriptThread::func_0209f2ac(s32) {
    mUnk_194 = mUnk_34[mStackTop--];
    return 3;
}

s32 ScriptThread::func_0209f1a8(s32) {
    s32 operation = mUnk_34[mStackTop--];
    s32 value = mUnk_34[mStackTop--];
    s32 lookupId = mUnk_34[mStackTop--];
    switch (operation) {
        case 0: {
            s32 x = func_0200345c(data_020f1884, lookupId);
            if (x != -1) {
                Unk02003260A *p = func_02003758(data_020f1884, x);
                if (p != NULL) {
                    p->vfunc_c0(value);
                }
            }
            break;
        }
        case 1: {
            Unk02003260A *p = func_02003758(data_020f1884, lookupId);
            if (p != NULL) {
                if (p->vfunc_08() == 5) {
                    p->vfunc_c0(value);
                }
            }
            break;
        }
        case 2: {
            Unk02003260A *p = func_02003758(data_020f1884, lookupId);
            if (p != NULL) {
                p->mUnk_46c = value;
            }
            break;
        }
        case 3: {
            Unk02003260A *p = func_02003758(data_020f1884, lookupId);
            if (p != NULL) {
                RemoveCharacterScript(data_020f1884, p);
            }
            break;
        }
        case 4: {
            Unk02003260A *p = func_02003758(data_020f1884, lookupId);
            if (p != NULL) {
                SetCharacterScript(data_020f1884, p, CHARACTER_SCRIPT_WAIT);
            }
            break;
        }
        case 5: {
            Unk02003260A *p = func_02003758(data_020f1884, lookupId);
            if (p != NULL) {
                SetCharacterScript(data_020f1884, p, value);
            }
            break;
        }
    }
    return 3;
}

#pragma thumb off
