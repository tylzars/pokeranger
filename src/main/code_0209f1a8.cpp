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

s32 ScriptThread::ScriptStartCharacterApproach(s32) {
    s32 secondId = mStack[mStackTop--];
    Unk02003260A *first = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    Unk02003260A *second = FindCharacter(gCharacterMgr, secondId);
    if (first != NULL && second != NULL) {
        first->vfunc_4c((s32) second, 0);
        first->vfunc_58();
    }
    return 3;
}

// Shows one of two messages for a character and waits until the window is done.
s32 ScriptThread::ScriptShowCharacterMessage(s32 isWaiting) {
    s32 useAltText = mStack[mStackTop--];
    s32 textId = mStack[mStackTop--];
    s32 altTextId = mStack[mStackTop--];
    s32 speakerId = mStack[mStackTop--];
    if (isWaiting == 0) {
        Unk02003260A *speaker = FindCharacter(gCharacterMgr, speakerId);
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
            if ((mMessageWidth | mMessageLines) != 0) {
                mMessageWindow->func_02099b80(mMessageLines, mMessageWidth);
                mMessageWidth = 0;
                mMessageLines = 0;
            }
            if (mMessagePosition == 0) {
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

s32 ScriptThread::ScriptExecIdleAndDelayedScript(s32) {
    s32 operation = mStack[mStackTop--];
    switch (operation) {
        case 0: {
            s32 x = mStack[mStackTop--];
            s32 y = mStack[mStackTop--];
            s32 v = x != 0;
            data_020f18c8->vfunc_70(mPartyIndex, mStack[mStackTop--], y, v);
            mStack[++mStackTop] = 0;
            break;
        }

        case 1: {
            s32 v = data_020f18c8->vfunc_71(mPartyIndex) != 0 ? 1 : 0;
            mStack[++mStackTop] = v;
            break;
        }

        case 2: {
            s32 x = mStack[mStackTop--];
            s32 y = mStack[mStackTop--];
            data_020f18c8->vfunc_72(mPartyIndex, y, x);
            mStack[++mStackTop] = 0;
            break;
        }

        case 3: {
            s32 v = data_020f18c8->vfunc_73(mPartyIndex) != 0 ? 1 : 0;
            mStack[++mStackTop] = v;
            break;
        }
    }

    return 3;
}

s32 ScriptThread::ScriptGetCaptureResult(s32) {
    s32 operation = mStack[mStackTop--];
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
            s32 x = mStack[mStackTop--];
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
            s32 x = mStack[mStackTop--];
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
    mStack[++mStackTop] = result;
    return 3;
}

s32 ScriptThread::ScriptExecCapture(s32) {
    s32 operation = mStack[mStackTop--];
    switch (operation) {
        case 0: {
            s32 v = AddPokemonEntryOrReset(gScriptMgr, mStack[mStackTop--]);
            mStack[++mStackTop] = v;
            break;
        }
        case 1: {
            s32 x = mStack[mStackTop--];
            s32 y = mStack[mStackTop--];
            RequestListedCapture(gScriptMgr, mPartyIndex, y, x);
            mStack[++mStackTop] = 0;
            break;
        }
        case 2:
            gScriptMgr->mCaptureFlags |= mStack[mStackTop--];
            ++mStackTop;
            mStack[mStackTop] = 0;
            break;
        case 3: {
            s32 v = AddSpeciesEntry(gScriptMgr, mStack[mStackTop--]);
            mStack[++mStackTop] = v;
            break;
        }
        case 4: {
            s32 x = mStack[mStackTop--];
            gScriptMgr->mUnk_458 = x;
            ++mStackTop;
            mStack[mStackTop] = 0;
            break;
        }
        case 5: {
            Unk02003260A *p = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
            if (p != NULL) {
                gScriptMgr->mUnk_460 = p->vfunc_30();
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 6: {
            s32 x = mStack[mStackTop--];
            gScriptMgr->mUnk_464 = x;
            ++mStackTop;
            mStack[mStackTop] = 0;
            break;
        }
        case 7: {
            s32 x = mStack[mStackTop--];
            gScriptMgr->mUnk_468 = x;
            ++mStackTop;
            mStack[mStackTop] = 0;
            break;
        }
        case 8: {
            s32 x = mStack[mStackTop--];
            data_020f18c8->vfunc_75(mPartyIndex, x);
            mStack[++mStackTop] = 0;
            break;
        }
        case 9: {
            s32 x = mStack[mStackTop--];
            gScriptMgr->mUnk_45c = x;
            ++mStackTop;
            mStack[mStackTop] = 0;
            break;
        }
    }
    return 3;
}

s32 ScriptThread::ScriptSetMessagePosition(s32) {
    mMessagePosition = mStack[mStackTop--];
    return 3;
}

s32 ScriptThread::ScriptExecCharacterScript(s32) {
    s32 operation = mStack[mStackTop--];
    s32 value = mStack[mStackTop--];
    s32 lookupId = mStack[mStackTop--];
    switch (operation) {
        case 0: {
            s32 x = FindYakumono(gCharacterMgr, lookupId);
            if (x != -1) {
                Unk02003260A *p = FindCharacter(gCharacterMgr, x);
                if (p != NULL) {
                    p->vfunc_c0(value);
                }
            }
            break;
        }
        case 1: {
            Unk02003260A *p = FindCharacter(gCharacterMgr, lookupId);
            if (p != NULL) {
                if (p->vfunc_08() == 5) {
                    p->vfunc_c0(value);
                }
            }
            break;
        }
        case 2: {
            Unk02003260A *p = FindCharacter(gCharacterMgr, lookupId);
            if (p != NULL) {
                p->mUnk_46c = value;
            }
            break;
        }
        case 3: {
            Unk02003260A *p = FindCharacter(gCharacterMgr, lookupId);
            if (p != NULL) {
                RemoveCharacterScript(gCharacterMgr, p);
            }
            break;
        }
        case 4: {
            Unk02003260A *p = FindCharacter(gCharacterMgr, lookupId);
            if (p != NULL) {
                SetCharacterScript(gCharacterMgr, p, CHARACTER_SCRIPT_WAIT);
            }
            break;
        }
        case 5: {
            Unk02003260A *p = FindCharacter(gCharacterMgr, lookupId);
            if (p != NULL) {
                SetCharacterScript(gCharacterMgr, p, value);
            }
            break;
        }
    }
    return 3;
}

#pragma thumb off
