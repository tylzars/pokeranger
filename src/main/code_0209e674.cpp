#include "main/code_0209e674.h"
#include "main/code_020621d8.h"
#include "main/code_02067a20.h"
#include "main/code_020148d4.h"
#include "main/code_02003260.h"
#include "main/code_02001650.h"
#include "main/code_020147d4.h"
#include "main/code_0205f778.h"
#include "main/code_02066e28.h"
#include "main/code_0206fd84.h"
#include "main/code_020346f0.h"
#include "main/code_02098a3c.h"
#include "types.h"
#include "main/code_0209b0fc.h"
#include "main/code_020b20b0.h"
#include "main/code_020b2bd4.h"
#include "main/code_02007bc4.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_0206facc.h"
#include "main/code_02092d04.h"
#include "main/code_0201a654.h"
#include "main/code_0209af3c.h"
#include "main/code_02097e70.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"
#include "main/code_02002708.h"
#include "main/code_0209abc0.h"
#include "main/code_020a410c.h"
#include "main/code_020a5584.h"

#pragma thumb on

s32 ScriptThread::func_0209e674(s32 b) {
    switch (mStack[mStackTop--]) {
        case 0: {
            s32 v = gGameData->mParties[mPartyIndex].mMemberCount;
            mStack[++mStackTop] = v;
            break;
        }
        case 30: {
            u32 x = mStack[mStackTop--];
            mStackTop--;
            Party *p = &gGameData->mParties[mPartyIndex];
            if (x > p->mMemberCount) {
                mStack[++mStackTop] = -1;
                break;
            }
            mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, GetMemberCharacter(p, x));
            break;
        }
        case 1: {
            s32 x = mStack[mStackTop--];
            s32 y = GetSpeciesNo(x);
            SetZukanEntrySeen(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], y);
            func_020709e4(data_020f4724, 6, x, y, 0);
            mStack[++mStackTop] = 0;
            break;
        }
        case 38: {
            s32 v = GetSpeciesNo(mStack[mStackTop--]);
            SetZukanEntrySeen(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], v);
            mStack[++mStackTop] = 0;
            break;
        }
        case 2: {
            s32 v = GetSpeciesNo(mStack[mStackTop--]);
            SetZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], v);
            mStack[++mStackTop] = 0;
            break;
        }
        case 36: {
            s32 v = GetSpeciesNo(mStack[mStackTop--]);
            ClearZukanEntry(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], v);
            mStack[++mStackTop] = 0;
            break;
        }
        case 3: {
            s32 v = GetListYakumonoIndex(mStack[mStackTop--]);
            func_02019214(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], v);
            mStack[++mStackTop] = 0;
            break;
        }
        case 4: {
            s32 v = GetListYakumonoIndex(mStack[mStackTop--]);
            func_02019210(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], v);
            mStack[++mStackTop] = 0;
            break;
        }
        case 5: {
            s32 v = 24 - gGameData->mParties[mPartyIndex].mMemberCount;
            mStack[++mStackTop] = v;
            break;
        }
        case 6: {
            s32 v = gMissionData->mUnk_000;
            if (v >= 0x1000) {
                s32 t = v - 0x1000;
                if (t < 0) {
                    t = 0;
                }
                v = gMissionData->mScenarioList[t].mUnk_2a;
            }
            mStack[++mStackTop] = v;
            break;
        }
        case 7: {
            s32 v = GetSpeciesNo(mStack[mStackTop--]);
            mStack[++mStackTop] =
                IsZukanEntrySeenOnly(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], v);
            break;
        }
        case 8: {
            s32 v = GetSpeciesNo(mStack[mStackTop--]);
            mStack[++mStackTop] =
                IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], v);
            break;
        }
        case 9: {
            s32 v = GetListYakumonoIndex(mStack[mStackTop--]);
            mStack[++mStackTop] =
                IsYakumonoEntrySeen(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], v);
            break;
        }
        case 10: {
            s32 v = GetListYakumonoIndex(mStack[mStackTop--]);
            mStack[++mStackTop] =
                IsYakumonoReactionSeen(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], v);
            break;
        }
        case 11:
            mStack[++mStackTop] = 0;
            break;
        case 12:
            if (gScriptMgr->mUnk_2c == 0) {
                gScriptMgr->mUnk_2c = RandomBelow(&gMapMgr->mUnk_04, 0x00010000);
            }
            {
                s32 v = gScriptMgr->mUnk_2c;
                mStack[++mStackTop] = v;
            }
            break;
        case 13:
            mStack[++mStackTop] = 19;
            break;
        case 14: {
            s32 n = 0;
            s32 i = 0;
            for (; i < 214; i++) {
                if (IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], i) !=
                    0) {
                    n++;
                }
            }
            mStack[++mStackTop] = n;
            break;
        }
        case 15: {
            s32 n = 0;
            s32 i = 0;
            for (; i < 214; i++) {
                if (IsYakumonoReactionSeen(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex],
                                           i) != 0) {
                    n++;
                }
            }
            mStack[++mStackTop] = n;
            break;
        }
        case 16:
            mStack[++mStackTop] = GetScriptPlayStat(mStack[mStackTop--]);
            break;
        case 17:
            mUnk_164 = mStack[mStackTop--];
            mStack[++mStackTop] = 0;
            break;
        case 18: {
            s32 v = GetScriptParam(mScriptMgr, mUnk_164 + mStack[mStackTop--]);
            mStack[++mStackTop] = v;
            break;
        }
        case 19:
            data_020f18c8->vfunc_74(mPartyIndex, mStack[mStackTop--]);
            mStack[++mStackTop] = 0;
            break;
        case 20:
            data_020f18c8->vfunc_96(0, 0);
            mStack[++mStackTop] = 0;
        case 21:
            if (data_020f18c8->vfunc_97() == 0) {
                return 1;
            }
            mStack[++mStackTop] = 0;
            break;
        case 42:
            data_020f18c8->vfunc_96(0, mStack[mStackTop--]);
            mStack[++mStackTop] = 0;
            break;
        case 22: {
            Unk02003260A *o = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
            if (o != 0) {
                PolygonEffectRef r;
                SpawnRepeatingParticleEffect(&r, gPolygonEffectMgr, o, mStack[mStackTop--]);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 23:
            RequestScriptMode(mStack[mStackTop--], mPartyIndex);
            mStack[++mStackTop] = 0;
            break;
        case 24:
            data_020f18c8->vfunc_100(mStack[mStackTop--]);
            mStack[++mStackTop] = 0;
            break;
        case 25: {
            s32 x = mStack[mStackTop--];
            if (b == 0) {
                SetDemoPenEnabled(gInputMgr, 1);
                StartDemoPen(gInputMgr, x);
                return 1;
            }
            if (IsDemoPenFinished(gInputMgr) == 0) {
                return 1;
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 26:
            SetDemoPenEnabled(gInputMgr, 0);
            mStack[++mStackTop] = 0;
            break;
        case 27:
            data_020f18c8->vfunc_101(mStack[mStackTop--] != 0 ? 1 : 0);
            mStack[++mStackTop] = 0;
            break;
        case 28:
            data_020f18c8->vfunc_105(mStack[mStackTop--] != 0 ? 1 : 0);
            mStack[++mStackTop] = 0;
            break;
        case 29: {
            s32 x = mStack[mStackTop--];
            mStack[++mStackTop] = 0;
            if (b == 0) {
                MessageWindow *p = mMessageWindow;
                if (p != 0) {
                    if (p != 0) {
                        p->~MessageWindow();
                        ::operator delete(p);
                    }
                }
                mMessageWindow = ShowCharacterMessage(2, 0, x);
                s32 c = mMessageLines;
                s32 d = mMessageWidth;
                if ((d | c) != 0) {
                    mMessageWindow->func_02099b80(c, d);
                    mMessageWidth = 0;
                    mMessageLines = 0;
                }
                data_020f18c8->vfunc_96(0, 0);
                return 1;
            }
            if (data_020f18c8->vfunc_97() == 0) {
                break;
            }
            return 1;
        }
        case 31:
            data_020f18c8->vfunc_106(mStack[mStackTop--] != 0 ? 1 : 0);
            mStack[++mStackTop] = 0;
            break;
        case 32: {
            Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
            MenuMgr *t = data_020f4724;
            func_02070c4c(t, o->vfunc_2c());
            mStack[++mStackTop] = 0;
            break;
        }
        case 33:
            func_02070950(data_020f4724);
            mStack[++mStackTop] = 0;
            break;
        case 34:
            data_020f18c8->vfunc_36(mPartyIndex, mStack[mStackTop--] != 0 ? 1 : 0);
            mStack[++mStackTop] = 0;
            break;
        case 35: {
            if (b == 0) {
                func_02070aac(data_020f4724, 17, 128, 96, 0);
                return 1;
            }
            s32 v = data_020f4724->mUnk_09c != 0 ? data_020f4724->mUnk_09c->func_v19() : -1;
            if (v == -1) {
                return 1;
            }
            mStack[++mStackTop] = v;
            return 3;
        }
        case 37: {
            SetMenuStatus(&gGameData->mParties[mPartyIndex]);
            s32 v = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mPartnerGaugeMax - 1;
            MenuMgr *t = data_020f4724;
            if (v >= 0) {
                StartHpGaugePartnerHop(OFFSET_PTR(InfoHpGauge, t, 0xb4), v);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 39: {
            s32 x = mStack[mStackTop--];
            if (x == 1) {
                func_02070aac(data_020f4724, 2, 128, 96, 0);
            } else {
                func_02070950(data_020f4724);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 40: {
            s32 x = mStack[mStackTop--];
            if (x == 0) {
                ClearStampState(gGameData);
            } else if (x == 1) {
                SetStampDate(gGameData);
            } else if (x == 2) {
                SetStampSent(gGameData);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 41:
            if (IsStampUndated(gGameData) != 0) {
                mStack[++mStackTop] = 0;
                break;
            }
            if (IsStampDated(gGameData) != 0) {
                mStack[++mStackTop] = 1;
                break;
            }
            if (IsStampSent(gGameData) != 0) {
                mStack[++mStackTop] = 2;
                break;
            }
            mStack[++mStackTop] = -1;
            break;
        default:
            mStack[++mStackTop] = 0;
            break;
    }
    return 3;
}

#pragma thumb off
