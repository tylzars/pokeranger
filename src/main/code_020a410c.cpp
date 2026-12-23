#include "main/code_020a410c.h"
#include "main/code_020db7a8.h"
#include "main/code_020a5584.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b2bb8.h"
#include "main/code_020148d4.h"
#include "main/code_02007818.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_020b46fc.h"
#include "main/code_02020478.h"
#include "main/code_020a5c54.h"
#include "main/code_020346f0.h"
#include "code_020be190.h"
#include "code_020bd20c.h"
#include "code_020c6950.h"
#include "main/code_020027b8.h"
#include "main/code_020147d4.h"
#include "main/code_0201a654.h"
#include "main/code_0200f410.h"
#include "main/code_0201c424.h"
#include "main/code_0201dba4.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"
#include "main/code_020021e8.h"
#include "main/code_02003260.h"
#include "main/code_0201a2bc.h"
#include "main/code_0201a5c8.h"
#include "main/code_0201e754.h"
#include "main/code_0201f150.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_0206facc.h"
#include "main/code_0206fd84.h"
#include "main/code_02092d04.h"
#include "main/code_02097f4c.h"
#include "main/code_0209b054.h"
#include "main/code_0209b0fc.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0209af3c.h"
#include "main/code_02007bc4.h"
#include "main/code_02097e70.h"
#include "main/code_02098a3c.h"
#include "main/code_020a2fb4.h"
#include "main/code_02002708.h"
#include "main/code_020029a8.h"
#include "main/code_0201a104.h"
#include "main/code_0209abc0.h"
#include "main/code_0209b2f0.h"
#include "main/code_020d93b4.h"

#pragma thumb on

s32 GetSpeciesNo(s32 pokemonId) {
    return gPokemonDataTable->mEntries[pokemonId].mRecord->mSpeciesNo;
}

s32 GetListYakumonoIndex(s32 listIndex) {
    return gYakumonoCsv->mYakumonoList[listIndex].mEntry->mYakumonoIndex;
}

void StartPartyMapColorFade(s32 party, s32 color, s32 frames) {
    Unk02003260A *leader = GetMemberCharacter(&gGameData->mParties[party], 0);
    switch (color) {
        case 0:
            func_0204fad4(leader->mUnk_2f8, 0, frames, 0);
            break;
        case 1:
            func_0204fad4(leader->mUnk_2f8, 0, frames, 0xffff);
            break;
        case 2:
            func_0204fad4(leader->mUnk_2f8, 1, frames, 0xffff);
            break;
    }
}

void RequestScriptMode(s32 request, s32 party) {
    switch (request) {
        case 0:
            func_0201f158(data_020f18c8, data_020f18d4);
            break;
        case 1:
            func_0201f158(data_020f18c8, data_020f18f4);
            break;
        case 2:
            func_0201f158(data_020f18c8, data_020f18ec);
            break;
        case 3:
            func_0201f158(data_020f18c8, data_020f18e0);
            break;
        case 4:
            data_020f18c8->vfunc_99(party);
            break;
    }
}

s32 GetScriptPlayStat(s32 stat) {
    s32 result;
    switch (stat) {
        case 0:
            result = 0;
            break;
        case 1:
            result = (s32) (GetStat64(gPlayStats, 0x13000000) / 60);
            break;
        case 2: {
            s64 total = GetSignedStat64(gPlayStats, 0x14000000);
            result = (s32) (total / 0x4000);
            if (total > 0 && result == 0) {
                result = 1;
            }
            break;
        }
        case 3: {
            s64 total = GetSignedStat64(gPlayStats, 0x14000001);
            result = (s32) (total / 0x4000);
            if (total > 0 && result == 0) {
                result = 1;
            }
            break;
        }
        case 4:
            result = GetStat(gPlayStats, 0x11200014);
            break;
        case 5:
            result = GetStat(gPlayStats, 0x11200015);
            break;
    }
    return result;
}

// The three kind tests cannot all hold for one value
void func_020a5320(s32 party, s32 enable) {
    s32 memberCount = gGameData->mParties[party].mMemberCount;
    s32 i;
    for (i = 0; i < memberCount; i++) {
        Unk02003260A *member = GetMemberCharacter(&gGameData->mParties[party], i);
        if (member != NULL && member->vfunc_08() == 2 && member->vfunc_08() == 1 && member->vfunc_08() == 4) {
            if (enable != 0) {
                member->mUnk_2bf |= COLLISION_FLAG_SOLID;
            } else {
                member->mUnk_2bf &= ~COLLISION_FLAG_SOLID;
            }
        }
    }
}

// Eighth turns 0..8 to a signed angle
s32 GetEighthTurnHeading(s32 eighth) {
    if (eighth <= 4) {
        return eighth * 0xc91;
    }
    return (8 - eighth) * -0xc91;
}

void ExecScriptThreadWrapper(ScriptThread *thread) {
    ExecScriptThread(thread);
}

// A command that does not return 3 is rewound by its two bytes and run again on the next call
void ExecScriptThread(ScriptThread *thread) {
    s32 step = thread->mUnk_10;
    while (thread->mWaitTimer == 0) {
        u8 opcode = *thread->mPc++;
        if (opcode != SCRIPT_OPCODE_COMMAND) {
            (thread->*gScriptOpcodeTable[opcode - SCRIPT_OPCODE_BASE])();
        } else {
            s32 stackTop = thread->mStackTop;
            step = CallScriptCommand(thread, step);
            if (step == 3) {
                step = 0;
            } else {
                thread->mPc = thread->mPc - 2;
                thread->mStackTop = stackTop;
                break;
            }
        }
    }
    thread->mUnk_10 = step;
    if (thread->mWaitTimer != 0) {
        thread->mWaitTimer--;
    }
}

void ScriptThread::ScriptAllocLocals() {
    s32 frameBase = mFrameBase;
    mUnk_fc[++mCallStackTop] = frameBase;
    mFrameBase = mFrameBase - *mPc++;
}

void ScriptThread::ScriptReturn() {
    mFrameBase = mUnk_fc[mCallStackTop--];
    if (mCallStackTop != -1) {
        mCodeSize = mUnk_fc[mCallStackTop--];
        mCode = (u8 *) mUnk_fc[mCallStackTop--];
        mPc = (u8 *) mUnk_fc[mCallStackTop--];
    } else {
        mWaitTimer = 1;
    }
}

void ScriptThread::ScriptPushByte() {
    s32 value = *mPc++;
    if (value >= 0x80) {
        value -= 0x100;
    }
    mStack[++mStackTop] = value;
}

void ScriptThread::ScriptPushHalf() {
    s32 value = ReadScriptHalf(this);
    if (value >= 0x8000) {
        value -= 0x10000;
    }
    mStack[++mStackTop] = value;
}

void ScriptThread::ScriptPushWord() {
    s32 value = ReadScriptWord(this);
    mStack[++mStackTop] = value;
}

void ScriptThread::ScriptPushLocal() {
    s32 value = mUnk_84[mFrameBase + *mPc++];
    mStack[++mStackTop] = value;
}

void ScriptThread::ScriptPop() {
    mStackTop--;
}

void ScriptThread::ScriptPopToLocal() {
    s32 value = mStack[mStackTop--];
    mUnk_84[mFrameBase + *mPc++] = value;
}

u32 ReadScriptByte(ScriptThread *thread) {
    return *thread->mPc++;
}

u32 ReadScriptHalf(ScriptThread *thread) {
    u32 value = *thread->mPc++;
    value |= *thread->mPc++ << 8;
    return value;
}

u32 ReadScriptWord(ScriptThread *thread) {
    u32 value = *thread->mPc++;
    value |= *thread->mPc++ << 8;
    value |= *thread->mPc++ << 16;
    value |= *thread->mPc++ << 24;
    return value;
}

void ScriptThread::ScriptCountDownOrJump() {
    s32 count = mStack[mStackTop--];
    if (count > 0) {
        mStackTop = mStackTop + 1;
        mStack[mStackTop] = count - 1;
        mPc = mPc + 4;
    } else {
        mPc = (u8 *) ReadScriptWord(this);
    }
}

void ScriptThread::ScriptJumpToEnd() {
    mPc = mCode + mCodeSize - 2;
}

void ScriptThread::ScriptJump() {
    mPc = (u8 *) ReadScriptWord(this);
}

void ScriptThread::ScriptJumpIfZero() {
    s32 value = mStack[mStackTop--];
    if (value == 0) {
        mPc = (u8 *) ReadScriptWord(this);
    } else {
        mPc = mPc + 4;
    }
}

void ScriptThread::ScriptPushSwitch() {
    s32 value = mStack[mStackTop--];
    mUnk_140[++mSwitchStackTop] = value << 1;
}

// The switch entry is the value times 2, bit 0 set once a case matched
void ScriptThread::ScriptCaseByte() {
    s32 caseValue = ReadScriptByte(this);
    s32 entry = mUnk_140[mSwitchStackTop];
    if ((entry & 1) == 0) {
        if (caseValue == entry >> 1) {
            mStack[++mStackTop] = 1;
            mUnk_140[mSwitchStackTop] |= 1;
            return;
        }
        mStack[++mStackTop] = 0;
        return;
    }
    mStack[++mStackTop] = 1;
}

void ScriptThread::ScriptCaseHalf() {
    s32 caseValue = ReadScriptHalf(this);
    s32 entry = mUnk_140[mSwitchStackTop];
    if ((entry & 1) == 0) {
        if (caseValue == entry >> 1) {
            mStack[++mStackTop] = 1;
            mUnk_140[mSwitchStackTop] |= 1;
            return;
        }
        mStack[++mStackTop] = 0;
        return;
    }
    mStack[++mStackTop] = 1;
}

void ScriptThread::ScriptCaseWord() {
    s32 caseValue = ReadScriptWord(this);
    s32 entry = mUnk_140[mSwitchStackTop];
    if ((entry & 1) == 0) {
        if (caseValue == entry >> 1) {
            mStack[++mStackTop] = 1;
            mUnk_140[mSwitchStackTop] |= 1;
            return;
        }
        mStack[++mStackTop] = 0;
        return;
    }
    mStack[++mStackTop] = 1;
}

void ScriptThread::ScriptPopSwitch() {
    mSwitchStackTop--;
}

void ScriptThread::ScriptCall() {
    s32 returnPos = (s32) mPc + 4;
    mUnk_fc[++mCallStackTop] = returnPos;
    s32 codeStart = (s32) mCode;
    mUnk_fc[++mCallStackTop] = codeStart;
    s32 codeSize = mCodeSize;
    mUnk_fc[++mCallStackTop] = codeSize;
    mCode = (u8 *) ReadScriptWord(this);
    mPc = mCode;
    mCodeSize = ReadScriptWord(this) + 4;
}

void ScriptThread::NopScriptOpcode8C() {}

void ScriptThread::NopScriptOpcode8F() {}

void ScriptThread::NopScriptOpcode90() {}

void ScriptThread::NopScriptOpcode8E() {}

void ScriptThread::NopScriptOpcode95() {}

void ScriptThread::NopScriptOpcode96() {}

void ScriptThread::NopScriptOpcode97() {}

void ScriptThread::NopScriptOpcode98() {}

void ScriptThread::NopScriptOpcode91() {}

s32 CallScriptCommand(ScriptThread *thread, s32 step) {
    return (thread->*gScriptCommandTable[*thread->mPc++])(step);
}

s32 ScriptThread::ScriptAdd(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first + second;
    return 3;
}

s32 ScriptThread::ScriptSubtract(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first - second;
    return 3;
}

s32 ScriptThread::ScriptMultiply(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first * second;
    return 3;
}

s32 ScriptThread::ScriptDivide(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first / second;
    return 3;
}

s32 ScriptThread::ScriptModulo(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first % second;
    return 3;
}

s32 ScriptThread::ScriptBitAnd(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first & second;
    return 3;
}

s32 ScriptThread::ScriptBitOr(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first | second;
    return 3;
}

s32 ScriptThread::ScriptBitXor(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first ^ second;
    return 3;
}

s32 ScriptThread::ScriptLogicalAnd(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    s32 result = (first != 0 && second != 0) ? 1 : 0;
    mStack[++mStackTop] = result;
    return 3;
}

s32 ScriptThread::ScriptLogicalOr(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    s32 result = (first != 0 || second != 0) ? 1 : 0;
    mStack[++mStackTop] = result;
    return 3;
}

s32 ScriptThread::ScriptGreaterOrEqual(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = first >= second ? 1 : 0;
    return 3;
}

s32 ScriptThread::ScriptLessOrEqual(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = first <= second ? 1 : 0;
    return 3;
}

s32 ScriptThread::ScriptEqual(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = first == second ? 1 : 0;
    return 3;
}

s32 ScriptThread::ScriptNotEqual(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = first != second ? 1 : 0;
    return 3;
}

s32 ScriptThread::ScriptGreater(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = first > second ? 1 : 0;
    return 3;
}

s32 ScriptThread::ScriptLess(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = first < second ? 1 : 0;
    return 3;
}

s32 ScriptThread::ScriptShiftLeft(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first << second;
    return 3;
}

s32 ScriptThread::ScriptShiftRight(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first >> second;
    return 3;
}

s32 ScriptThread::ScriptNegate(s32) {
    s32 value = mStack[mStackTop--];
    mStack[++mStackTop] = -value;
    return 3;
}

s32 ScriptThread::ScriptLogicalNot(s32) {
    s32 value = mStack[mStackTop--];
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = value == 0 ? 1 : 0;
    return 3;
}

s32 ScriptThread::ScriptBitNot(s32) {
    s32 value = mStack[mStackTop--];
    mStack[++mStackTop] = ~value;
    return 3;
}

s32 ScriptThread::ScriptSetThreadScript(s32) {
    JumpThreadToScript(this, mStack[mStackTop--]);
    return 3;
}

s32 ScriptThread::ScriptStartThread(s32) {
    s32 scriptId = mStack[mStackTop--];
    Unk02003260A *owner = IsCharacterHandleValid(&mOwner) != 0 ? mOwner.mCharacter : 0;
    mStack[++mStackTop] = StartPartyScriptThread(mScriptMgr, scriptId, mPartyIndex, owner);
    return 3;
}

s32 ScriptThread::ScriptWaitForThread(s32) {
    if (IsScriptThreadFinished(mScriptMgr, mStack[mStackTop--]) != 0) {
        return 3;
    }
    return 1;
}

s32 ScriptThread::ScriptWait(s32) {
    mWaitTimer = mStack[mStackTop--];
    return 3;
}

s32 ScriptThread::ScriptRaiseAllPriorityLimits(s32) {
    ((ModeMgr *) data_020f18c8)->func_0201e834(1);
    return 3;
}

// Puts every player's touch priority limit back to 3.
s32 ScriptThread::ScriptRestoreAllPriorityLimits(s32) {
    ((ModeMgr *) data_020f18c8)->func_0201e834(0);
    return 3;
}

s32 ScriptThread::ScriptSetFreezeFlag4(s32) {
    data_020f18c8->vfunc_49(1);
    return 3;
}

s32 ScriptThread::ScriptClearFreezeFlag4(s32) {
    data_020f18c8->vfunc_49(0);
    return 3;
}

s32 ScriptThread::NopScriptCommand1D(s32) {
    return 3;
}

s32 ScriptThread::NopScriptCommand1E(s32) {
    return 3;
}

s32 ScriptThread::NopScriptCommand1F(s32) {
    return 3;
}

s32 ScriptThread::NopScriptCommand20(s32) {
    return 3;
}

s32 ScriptThread::NopScriptCommand21(s32) {
    return 3;
}

s32 ScriptThread::NopScriptCommand22(s32) {
    return 3;
}

s32 ScriptThread::NopScriptCommand23(s32) {
    return 3;
}

s32 ScriptThread::ScriptShowSpeakerMessage(s32 step) {
    s32 messageId = mStack[mStackTop--];
    s32 characterId = mStack[mStackTop--];
    if (step == 0) {
        Unk02003260A *character = FindCharacter(gCharacterMgr, characterId);
        if (character != NULL) {
            character->mUnk_418 &= 0xfffffc1f;
            character->mUnk_418 |= 0x100;
            MessageWindow *oldWindow = mMessageWindow;
            if (oldWindow != NULL) {
                if (oldWindow != NULL) {
                    oldWindow->~MessageWindow();
                    ::operator delete(oldWindow);
                }
            }
            mMessageWindow = ShowCharacterMessage(1, characterId, messageId);
            s32 lineCount = mMessageLines;
            s32 windowWidth = mMessageWidth;
            if ((windowWidth | lineCount) != 0) {
                mMessageWindow->func_02099b80(lineCount, windowWidth);
                mMessageWidth = 0;
                mMessageLines = 0;
            }
            if (mMessagePosition == 0) {
                MessageWindow *window = mMessageWindow;
                window->mUnk_51 = 2;
                window->mUnk_52 = 1;
            }
            mMessagePosition = 0xff;
        }
        return 1;
    }
    if ((mMessageWindow->mUnk_4d & 2) <= 0 && (mMessageWindow->mUnk_4d & 8) <= 0) {
        return 1;
    }
    return 3;
}

s32 ScriptThread::ScriptCloseMessage(s32 step) {
    MessageWindow *window = mMessageWindow;
    if (window != NULL) {
        if (step == 0) {
            window->mUnk_4d |= 7;
            func_020026c0(gCharacterMgr, 0);
            return 1;
        }
        mMessageWindow = 0;
        return 3;
    }
    if (step == 0) {
        CloseMessageWindow(6);
        func_020026c0(gCharacterMgr, 0);
        return 1;
    }
    if (IsMessageWindowClosed(6) != 0) {
        return 3;
    }
    return 1;
}

s32 ScriptThread::ScriptShowMessage(s32 step) {
    s32 messageId = mStack[mStackTop--];
    if (step == 0) {
        MessageWindow *oldWindow = mMessageWindow;
        if (oldWindow != NULL) {
            if (oldWindow != NULL) {
                oldWindow->~MessageWindow();
                ::operator delete(oldWindow);
            }
        }
        mMessageWindow = ShowCharacterMessage(2, 0, messageId);
        s32 lineCount = mMessageLines;
        s32 windowWidth = mMessageWidth;
        if ((windowWidth | lineCount) != 0) {
            mMessageWindow->func_02099b80(lineCount, windowWidth);
            mMessageWidth = 0;
            mMessageLines = 0;
        }
        if (mMessagePosition == 0) {
            MessageWindow *window = mMessageWindow;
            window->mUnk_51 = 2;
            window->mUnk_52 = 1;
        }
        return 1;
    }
    if ((mMessageWindow->mUnk_4d & 2) <= 0 && (mMessageWindow->mUnk_4d & 8) <= 0) {
        return 1;
    }
    return 3;
}

s32 ScriptThread::ScriptCloseOwnMessage(s32 step) {
    if (step == 0) {
        mMessageWindow->mUnk_4d |= 7;
        mMessageWindow = 0;
        func_020026c0(gCharacterMgr, 0);
        return 1;
    }
    return 3;
}

s32 ScriptThread::ScriptChooseFromMenu(s32 step) {
    if (step == 0) {
        func_02070aac(data_020f4724, 7, 128, 96, 0);
        return 1;
    }
    MenuBase *menu = data_020f4724->mUnk_09c;
    s32 choice = menu != NULL ? menu->func_v19() : -1;
    if (choice == -1) {
        return 1;
    }
    mStack[++mStackTop] = choice;
    return 3;
}

s32 ScriptThread::ScriptSetCaptureEndScript(s32) {
    s32 flag = mStack[mStackTop--];
    s32 valueIndex = mStackTop--;
    data_020f18c8->vfunc_68(mPartyIndex, mStack[valueIndex], flag != 0 ? 1 : 0);
    return 3;
}

s32 ScriptThread::ScriptClearCaptureEndScript(s32) {
    data_020f18c8->vfunc_68(mPartyIndex, 0, 0);
    return 3;
}

s32 ScriptThread::ScriptSetEnabledFlag1(s32) {
    data_020f18c8->vfunc_46(1);
    return 3;
}

s32 ScriptThread::ScriptClearEnabledFlag1(s32) {
    data_020f18c8->vfunc_46(0);
    return 3;
}

s32 ScriptThread::ScriptCountCapturedPokemon(s32) {
    Unk020346f0H *entries = data_020f18c8->vfunc_54(0);
    s32 count = 0;
    s32 i;
    for (i = 0; i < entries->mUnk_06; i++) {
        if (entries->mUnk_10[i].mUnk_04 != 0) {
            count++;
        }
    }
    mStack[++mStackTop] = count;
    return 3;
}

s32 ScriptThread::ScriptCountCapturedPokemonOfId(s32) {
    s32 entryId = mStack[mStackTop--];
    Unk020346f0H *entries = data_020f18c8->vfunc_54(0);
    s32 count = 0;
    s32 i;
    for (i = 0; i < entries->mUnk_06; i++) {
        if (entries->mUnk_10[i].mUnk_04 != 0 && entryId == entries->mUnk_10[i].mUnk_00) {
            count++;
        }
    }
    mStack[++mStackTop] = count;
    return 3;
}

s32 ScriptThread::NopScriptCommand2F(s32) {
    return 3;
}

s32 ScriptThread::NopScriptCommand30(s32) {
    return 3;
}

s32 ScriptThread::ScriptWalkToMapPoint(s32) {
    s32 pointId = mStack[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        Vec3 point = GetMapPointPosition(gScriptMgr, pointId);
        SetWalkControl(gCharacterMgr, character, &point);
        character->mUnk_418 = character->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::ScriptRunToMapPoint(s32) {
    s32 pointId = mStack[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        Vec3 point = GetMapPointPosition(gScriptMgr, pointId);
        SetRunControl(gCharacterMgr, character, &point);
        character->mUnk_418 = character->mUnk_418 | 2;
    }
    return 3;
}

// A last point of 0 means the one before the next point at x 0, z 0
s32 ScriptThread::ScriptWalkPoints(s32) {
    Unk02003260A *character;
    s32 last = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    character = (Unk02003260A *) FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        if (last == 0) {
            s32 i;
            for (i = first; last == 0; i++) {
                Vec3 point;
                point = func_02047acc(gMapMgr, i);
                if (point.x == 0 && point.z == 0) {
                    last = i - 1;
                }
            }
        }
        SetWalkPointsControl(gCharacterMgr, character, first, last);
        character->mUnk_418 = character->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::ScriptRunPoints(s32) {
    Unk02003260A *character;
    s32 last = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    character = (Unk02003260A *) FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        if (last == 0) {
            s32 i;
            for (i = first; last == 0; i++) {
                Vec3 point;
                point = func_02047acc(gMapMgr, i);
                if (point.x == 0 && point.z == 0) {
                    last = i - 1;
                }
            }
        }
        SetRunPointsControl(gCharacterMgr, character, first, last);
        character->mUnk_418 = character->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::ScriptTurnToHeading(s32) {
    s32 eighth = mStack[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        CharacterMgr *characterMgr = gCharacterMgr;
        SetTurnControl(characterMgr, character, GetEighthTurnHeading(eighth), 0x6488);
        character->mUnk_418 = character->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::ScriptTurnToCharacter(s32) {
    s32 targetId = mStack[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    Unk02003260A *target = FindCharacter(gCharacterMgr, targetId);
    if (character != NULL && target != NULL) {
        SetTurnToCharacterControl(gCharacterMgr, character, target, 0x6488);
        character->mUnk_418 = character->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::ScriptKeepTurnedToCharacter(s32) {
    s32 targetId = mStack[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    Unk02003260A *target = FindCharacter(gCharacterMgr, targetId);
    if (character != NULL && target != NULL) {
        SetKeepTurnedControl(gCharacterMgr, character, target, 0x6488);
        character->mUnk_418 = character->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::ScriptWalkTowardHeading(s32) {
    s32 eighth = mStack[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        s32 angle = GetEighthTurnHeading(eighth);
        Vec3 offset;
        __clear(&offset, 12);
        s32 sine;
        if (angle >= 0) {
            sine = gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            sine = -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        offset.x = -sine;
        if (angle < 0) {
            angle = -angle;
        }
        offset.z = -gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
        Vec3 position = *character->vfunc_130();
        position.x = position.x + (s32) (((s64) offset.x * 0x2000 + 0x800) >> 12);
        position.z = position.z + (s32) (((s64) offset.z * 0x2000 + 0x800) >> 12);
        SetWalkControl(gCharacterMgr, character, &position);
        character->mUnk_418 = character->mUnk_418 | 2;
    }
    return 3;
}

#pragma thumb off
