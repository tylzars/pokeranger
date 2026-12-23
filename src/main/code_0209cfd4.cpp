#include "main/code_0201c424.h"
#include "main/code_0209cfd4.h"
#include "main/code_0200f410.h"
#include "main/code_02006e80.h"
#include "main/code_020148d4.h"
#include "main/code_02007bc4.h"
#include "main/code_02003260.h"
#include "main/code_0209b054.h"
#include "main/code_020346f0.h"
#include "main/code_020d93b4.h"
#include "main/code_0206fd84.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_020147d4.h"
#include "main/code_0209af3c.h"
#include "main/code_02001afc.h"
#include "main/code_02002708.h"
#include "main/code_02002e00.h"

#pragma thumb on

s32 ScriptThread::func_0209cfd4(s32 b) {
    Vec3 v;
    Unk0209cfd4C d;
    Unk02003260E e;
    switch (mUnk_34[mStackTop--]) {
        case 0: {
            Unk02003260A *o = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
            if (o != 0) {
                if (o->vfunc_08() == 1 || o->vfunc_08() == 2) {
                    ((UnkStruct_02007bc4 *) o)->func_02008308(0);
                }
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 1: {
            s32 x = mUnk_34[mStackTop--];
            UnkStruct_02007bc4 *q = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
            v = GetMapPointPosition(gScriptMgr, x);
            q->vfunc_128(&v);
            mUnk_34[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, q);
            break;
        }
        case 2: {
            s32 x = mUnk_34[mStackTop--];
            u32 y = mUnk_34[mStackTop--];
            CharacterMgr *g = gCharacterMgr;
            Unk02003260A *o = FindCharacter(g, FindKind2Character(g, y));
            if (o == 0) {
                v = GetMapPointPosition(gScriptMgr, x);
                o = FindCharacter(gCharacterMgr, SpawnKind2Character(gCharacterMgr, y, &v));
                func_02002e00(gCharacterMgr, o);
            }
            v = GetMapPointPosition(gScriptMgr, x);
            o->vfunc_128(&v);
            mUnk_34[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, o);
            break;
        }
        case 3: {
            s32 t = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mRank;
            mUnk_34[++mStackTop] = t;
            break;
        }
        case 4: {
            s32 v = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mRank;
            s32 x = mUnk_34[mStackTop--];
            PlayerRecord *r = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            r->mRank = x;
            RefreshLevelStats(r);
            SyncStatusVariables(r);
            func_02070878(data_020f4724,
                          gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mHpMax);
            mUnk_34[++mStackTop] = v;
            break;
        }
        case 5: {
            s32 v = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mRank;
            s32 n = v + mUnk_34[mStackTop--];
            PlayerRecord *r = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            r->mRank = n;
            RefreshLevelStats(r);
            SyncStatusVariables(r);
            func_02070878(data_020f4724,
                          gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mHpMax);
            mUnk_34[++mStackTop] = n;
            break;
        }
        case 6:
            GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->vfunc_3c(46);
            mUnk_34[++mStackTop] = 0;
            break;
        case 7:
            GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->vfunc_3c(49);
            mUnk_34[++mStackTop] = 0;
            break;
        case 8:
            GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->vfunc_3c(48);
            mUnk_34[++mStackTop] = 0;
            break;
        case 9:
            GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->vfunc_3c(50);
            mUnk_34[++mStackTop] = 0;
            break;
        case 10: {
            s32 x = mUnk_34[mStackTop--];
            if (b == 0) {
                data_020f18c8->vfunc_60(mPartyIndex, x != 0 ? 1 : 0);
                return 1;
            }
            if (data_020f18c8->vfunc_63(mPartyIndex) == 0) {
                return 1;
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 11: {
            s32 x = mUnk_34[mStackTop--];
            v = *GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->vfunc_130();
            s32 y = mUnk_34[mStackTop--];
            MissionState *s = gMissionState;
            s->mUnk_2c = x;
            s->mUnk_34.x = v.x;
            s->mUnk_34.y = v.y;
            s->mUnk_34.z = v.z;
            s->mUnk_30 = y;
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 12:
            gMissionState->mUnk_2c = 0;
            mUnk_34[++mStackTop] = 0;
            break;
        case 13: {
            Unk02003260A *o = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
            if (o != 0) {
                MoveMemberToIndex(&gGameData->mParties[mPartyIndex], o, mUnk_34[mStackTop--]);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 14: {
            s32 x = mUnk_34[mStackTop--];
            data_020f18c8->vfunc_62(mPartyIndex, x);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 15: {
            v = GetMapPointPosition(gScriptMgr, mUnk_34[mStackTop--]);
            d.mUnk_04 = 2;
            d.mUnk_08 = 2;
            __clear(&e, 12);
            d.mUnk_0c = e;
            d.mUnk_00 = -1;
            d.mUnk_28 = mUnk_34[mStackTop--];
            d.mUnk_2a = -1;
            d.mUnk_2c = -1;
            d.mUnk_18 = v;
            d.mUnk_24 = 0;
            Unk02003260A *o = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr))
                Player((Unk02003260D *) &d, GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mUnk_2f8);
            mUnk_34[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, o);
            break;
        }
        case 16: {
            Unk02003260A *o = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
            if (o != 0) {
                ((UnkStruct_02007bc4 *) o)->func_02008364(o->vfunc_130(), 0, 0);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 17: {
            Unk02003260A *o = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
            if (o != 0) {
                ((UnkStruct_02007bc4 *) o)->func_02008618(FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]));
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 18: {
            s32 t = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mLevel;
            mUnk_34[++mStackTop] = t;
            break;
        }
        case 19: {
            s32 x = mStackTop--;
            PlayerRecord *r = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            r->mLevel = mUnk_34[x];
            RefreshLevelStats(r);
            SyncStatusVariables(r);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 20: {
            s32 t = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mExperience;
            mUnk_34[++mStackTop] = t;
            break;
        }
        case 21:
            mUnk_34[++mStackTop] =
                GetNextLevelExperience(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex]);
            break;
        case 22: {
            s32 x = mUnk_34[mStackTop--];
            if (x != -1) {
                Unk02003260A *o = FindCharacter(gCharacterMgr, x);
                if (o != 0) {
                    if (mUnk_34[mStackTop--] != 0) {
                        o->mUnk_2bf = o->mUnk_2bf | COLLISION_FLAG_SOLID;
                    } else {
                        o->mUnk_2bf = o->mUnk_2bf & ~COLLISION_FLAG_SOLID;
                    }
                }
            } else {
                func_020a5320(mPartyIndex, mUnk_34[mStackTop--]);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 23: {
            Unk02003260A *o = FindCharacter(gCharacterMgr, mUnk_34[mStackTop--]);
            if (o != 0) {
                ((UnkStruct_02007bc4 *) o)->func_02008298(mUnk_34[mStackTop--] != 0 ? 1 : 0);
            } else {
                mStackTop = mStackTop - 1;
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 24: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = mUnk_34[mStackTop--];
            if (y == -1) {
                y = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mHpMax;
            }
            data_020f18c8->vfunc_108(mPartyIndex, y, x != 0 ? 1 : 0);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 25:
            if (data_020f18c8->vfunc_109(mPartyIndex) == 0) {
                return 1;
            }
            mUnk_34[++mStackTop] = 0;
            break;
    }
    return 3;
}

#pragma thumb off
