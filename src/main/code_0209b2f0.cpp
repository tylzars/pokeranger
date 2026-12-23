#include "main/code_0209b2f0.h"
#include "main/code_02003260.h"
#include "main/code_02002e00.h"
#include "main/code_02007bc4.h"
#include "main/code_020148d4.h"
#include "main/code_0209b054.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_0202cb30.h"
#include "main/code_0202c42c.h"
#include "main/code_0204307c.h"
#include "main/code_020147d4.h"
#include "main/code_02058828.h"
#include "main/code_0206fd84.h"
#include "main/code_0201c21c.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "types.h"
#include "main/code_02098a3c.h"
#include "main/code_02053a20.h"
#include "main/code_02007818.h"
#include "main/code_02047210.h"
#include "main/code_02059db8.h"
#include "main/code_02096248.h"
#include "main/code_02097f4c.h"
#include "main/code_0209b0fc.h"
#include "main/code_0201dba4.h"
#include "main/code_020a8bb4.h"
#include "main/code_020a6d18.h"
#include "main/code_02097e70.h"
#include "main/code_02002708.h"
#include "main/code_0209abc0.h"
#include "main/code_020a410c.h"
#include "main/code_020a5584.h"
#include "code_020c80ec.h"
#include "main/code_0209af3c.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "main/code_02002e6c.h"
#include "main/code_0206549c.h"
#include "main/code_020a2fb4.h"
#include "main/code_0201a654.h"
#include "main/code_02003e88.h"
#include "main/code_020b44a0.h"
#include "main/code_0201f150.h"

struct Unk020eef24 {
    /* 00 */ const char *mUnk_00;
    /* 04 */ const char *mUnk_04;
};

ScriptMgr *data_020f475c;

static char data_020ee45c[] = "mission/param_arena.dat";
static char data_020ee474[] = "mission/param_quest.dat";
static char data_020ee48c[] = "mission/script_arena.dat";
static char data_020ee4a8[] = "mission/script_quest.dat";
static char data_020ee5dc[] = "mission/param_m011m012.dat";
static char data_020ee5a4[] = "mission/param_m008m009.dat";
static char data_020ee588[] = "mission/param_m007m008.dat";
static char data_020ee5f8[] = "mission/param_m012m013.dat";
static char data_020ee534[] = "mission/param_m004m005.dat";
static char data_020ee668[] = "mission/param_m018m020.dat";
static char data_020ee56c[] = "mission/param_m006m007.dat";
static char data_020ee614[] = "mission/param_m013m014.dat";
static char data_020ee630[] = "mission/param_m014m016.dat";
static char data_020ee4e0[] = "mission/param_m001m002.dat";
static char data_020ee4c4[] = "mission/param_m000m001.dat";
static char data_020ee64c[] = "mission/param_m016m018.dat";
static char data_020ee5c0[] = "mission/param_m010m011.dat";
static char data_020ee4fc[] = "mission/param_m002m003.dat";
static char data_020ee518[] = "mission/param_m003m004.dat";
static char data_020ee550[] = "mission/param_m005m006.dat";
static char data_020ee764[] = "mission/script_m008m009.dat";
static char data_020ee710[] = "mission/script_m005m006.dat";
static char data_020ee79c[] = "mission/script_m011m012.dat";
static char data_020ee6a0[] = "mission/script_m001m002.dat";
static char data_020ee7b8[] = "mission/script_m012m013.dat";
static char data_020ee6bc[] = "mission/script_m002m003.dat";
static char data_020ee7d4[] = "mission/script_m013m014.dat";
static char data_020ee7f0[] = "mission/script_m014m016.dat";
static char data_020ee80c[] = "mission/script_m016m018.dat";
static char data_020ee780[] = "mission/script_m010m011.dat";
static char data_020ee6d8[] = "mission/script_m003m004.dat";
static char data_020ee748[] = "mission/script_m007m008.dat";
static char data_020ee684[] = "mission/script_m000m001.dat";
static char data_020ee828[] = "mission/script_m018m020.dat";
static char data_020ee72c[] = "mission/script_m006m007.dat";
static char data_020ee6f4[] = "mission/script_m004m005.dat";
static char data_020ee884[] = "mission/param_mission002.dat";
static char data_020eea44[] = "mission/param_mission016.dat";
static char data_020ee8a4[] = "mission/param_mission003.dat";
static char data_020ee8c4[] = "mission/param_mission004.dat";
static char data_020ee8e4[] = "mission/param_mission005.dat";
static char data_020ee904[] = "mission/param_mission006.dat";
static char data_020ee924[] = "mission/param_mission007.dat";
static char data_020ee944[] = "mission/param_mission008.dat";
static char data_020ee964[] = "mission/param_mission009.dat";
static char data_020ee984[] = "mission/param_mission010.dat";
static char data_020ee9a4[] = "mission/param_mission011.dat";
static char data_020ee9c4[] = "mission/param_mission012.dat";
static char data_020ee9e4[] = "mission/param_mission013.dat";
static char data_020eea04[] = "mission/param_mission014.dat";
static char data_020eea24[] = "mission/param_mission015.dat";
static char data_020eea64[] = "mission/param_mission017.dat";
static char data_020eea84[] = "mission/param_mission018.dat";
static char data_020eeaa4[] = "mission/param_mission019.dat";
static char data_020eeac4[] = "mission/param_mission020.dat";
static char data_020eeae4[] = "mission/param_mission021.dat";
static char data_020eeb04[] = "mission/param_mission022.dat";
static char data_020eeb24[] = "mission/param_mission023.dat";
static char data_020eeb44[] = "mission/param_mission024.dat";
static char data_020eeb64[] = "mission/param_rangertest.dat";
static char data_020eeb84[] = "mission/param_rangerbase.dat";
static char data_020ee844[] = "mission/param_mission100.dat";
static char data_020ee864[] = "mission/param_mission001.dat";
static char data_020eebc4[] = "mission/script_mission001.dat";
static char data_020eebe4[] = "mission/script_mission002.dat";
static char data_020eec44[] = "mission/script_mission005.dat";
static char data_020eec64[] = "mission/script_mission006.dat";
static char data_020eeca4[] = "mission/script_mission008.dat";
static char data_020eecc4[] = "mission/script_mission009.dat";
static char data_020eed44[] = "mission/script_mission013.dat";
static char data_020eed64[] = "mission/script_mission014.dat";
static char data_020eeda4[] = "mission/script_mission016.dat";
static char data_020eedc4[] = "mission/script_mission017.dat";
static char data_020eee24[] = "mission/script_mission020.dat";
static char data_020eee44[] = "mission/script_mission021.dat";
static char data_020eee84[] = "mission/script_mission023.dat";
static char data_020eeea4[] = "mission/script_mission024.dat";
static char data_020eeba4[] = "mission/script_mission100.dat";
static char data_020eec04[] = "mission/script_mission003.dat";
static char data_020eec84[] = "mission/script_mission007.dat";
static char data_020eece4[] = "mission/script_mission010.dat";
static char data_020eed84[] = "mission/script_mission015.dat";
static char data_020eede4[] = "mission/script_mission018.dat";
static char data_020eee64[] = "mission/script_mission022.dat";
static char data_020eeec4[] = "mission/script_rangertest.dat";
static char data_020eec24[] = "mission/script_mission004.dat";
static char data_020eed04[] = "mission/script_mission011.dat";
static char data_020eee04[] = "mission/script_mission019.dat";
static char data_020eeee4[] = "mission/script_rangerbase.dat";
static char data_020eed24[] = "mission/script_mission012.dat";
static s32 data_020eef04[8] = {0x0, 0xc91, 0x1922, 0x25b3, 0x3244, -0x25b3, -0x1922, -0xc91};

static Unk020eef24 data_020eef24[45] = {
    {data_020eeba4, data_020ee844}, {data_020eebc4, data_020ee864}, {data_020eebe4, data_020ee884},
    {data_020eec04, data_020ee8a4}, {data_020eec24, data_020ee8c4}, {data_020eec44, data_020ee8e4},
    {data_020eec64, data_020ee904}, {data_020eec84, data_020ee924}, {data_020eeca4, data_020ee944},
    {data_020eecc4, data_020ee964}, {data_020eece4, data_020ee984}, {data_020eed04, data_020ee9a4},
    {data_020eed24, data_020ee9c4}, {data_020eed44, data_020ee9e4}, {data_020eed64, data_020eea04},
    {data_020eed84, data_020eea24}, {data_020eeda4, data_020eea44}, {data_020eedc4, data_020eea64},
    {data_020eede4, data_020eea84}, {data_020eee04, data_020eeaa4}, {data_020eee24, data_020eeac4},
    {data_020eee44, data_020eeae4}, {data_020eee64, data_020eeb04}, {data_020eee84, data_020eeb24},
    {data_020eeea4, data_020eeb44}, {data_020eeec4, data_020eeb64}, {data_020ee48c, data_020ee45c},
    {data_020eeee4, data_020eeb84}, {data_020ee684, data_020ee4c4}, {data_020ee6a0, data_020ee4e0},
    {data_020ee6bc, data_020ee4fc}, {data_020ee6d8, data_020ee518}, {data_020ee6f4, data_020ee534},
    {data_020ee710, data_020ee550}, {data_020ee72c, data_020ee56c}, {data_020ee748, data_020ee588},
    {data_020ee764, data_020ee5a4}, {data_020ee780, data_020ee5c0}, {data_020ee79c, data_020ee5dc},
    {data_020ee7b8, data_020ee5f8}, {data_020ee7d4, data_020ee614}, {data_020ee7f0, data_020ee630},
    {data_020ee80c, data_020ee64c}, {data_020ee828, data_020ee668}, {data_020ee4a8, data_020ee474},
};

s32 ScriptThread::func_0209c824(s32 b) {
    switch (mUnk_34[mStackTop--]) {
        case 0: {
            s32 x = mUnk_34[mStackTop--];
            (&gMessageTextMgr->mNumber1)[mUnk_34[mStackTop--]] = x;
            break;
        }
        case 6: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = mUnk_34[mStackTop--];
            (&gMessageTextMgr->mPokemonId1)[y] = func_020a5570(x);
            break;
        }
        case 7: {
            s32 x = mUnk_34[mStackTop--];
            (&gMessageTextMgr->mYakumonoId1)[mUnk_34[mStackTop--]] = x;
            break;
        }
        case 8: {
            s32 x = mUnk_34[mStackTop--];
            (&gMessageTextMgr->mPokemonId3)[mUnk_34[mStackTop--]] = x;
            break;
        }
        case 1: {
            s32 r6 = mUnk_34[mStackTop--];
            s32 s = mUnk_34[mStackTop--];
            s32 r7 = mUnk_34[mStackTop--];
            if (b == 0) {
                Unk02003260A *o = func_02003758(gCharacterMgr, r7);
                if (o != 0) {
                    o->mUnk_418 &= 0xfffffc1f;
                    o->mUnk_418 |= 0x100;
                    MessageWindow *u = mMessageWindow;
                    if (u != 0) {
                        delete u;
                    }
                    mMessageWindow = ShowCharacterMessage(1, r7, (s << 16) | r6);
                    if ((mUnk_198 | mUnk_19c) != 0) {
                        mMessageWindow->func_02099b80(mUnk_19c, mUnk_198);
                        mUnk_198 = 0;
                        mUnk_19c = 0;
                    }
                }
                return 1;
            }
            u8 f = mMessageWindow->mUnk_4d;
            if ((f & 2) <= 0 && (f & 8) <= 0) {
                return 1;
            }
            return 3;
        }
        case 2: {
            s32 r6 = mUnk_34[mStackTop--];
            s32 r7 = mUnk_34[mStackTop--];
            if (b == 0) {
                MessageWindow *u = mMessageWindow;
                if (u != 0) {
                    delete u;
                }
                mMessageWindow = ShowCharacterMessage(2, 0, (r7 << 16) | r6);
                if ((mUnk_198 | mUnk_19c) != 0) {
                    mMessageWindow->func_02099b80(mUnk_19c, mUnk_198);
                    mUnk_198 = 0;
                    mUnk_19c = 0;
                }
                return 1;
            }
            u8 f = mMessageWindow->mUnk_4d;
            if ((f & 2) <= 0 && (f & 8) <= 0) {
                return 1;
            }
            return 3;
        }
        case 3:
            if (func_020708b0(data_020f4724) == 1) {
                return 1;
            }
            break;
        case 4: {
            s32 x = mUnk_34[mStackTop--];
            UnkStruct_020f18c8 *g = data_020f18c8;
            g->vfunc_103(func_02003758(gCharacterMgr, x));
            break;
        }
        case 5: {
            s32 x = mUnk_34[mStackTop--];
            if (b == 0) {
                if (mMessageWindow != 0) {
                    mMessageWindow->func_02099df4(x);
                }
                return 1;
            }
            u8 f = mMessageWindow->mUnk_4d;
            if ((f & 2) <= 0 && (f & 8) <= 0) {
                return 1;
            }
            break;
        }
        case 9:
            mUnk_19c = mUnk_34[mStackTop--];
            mUnk_198 = mUnk_34[mStackTop--];
            break;
    }
    return 3;
}

s32 ScriptThread::func_0209c508(s32) {
    switch (mUnk_34[mStackTop--]) {
        case 0:
            mUnk_34[++mStackTop] =
                func_020190bc(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex]);
            break;
        case 1: {
            s32 k = mStackTop;
            mStackTop--;
            mUnk_34[++mStackTop] =
                gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mTrialClearFlags[mUnk_34[k]] !=
                        0
                    ? 1
                    : 0;
            break;
        }
        case 2:
            mUnk_34[++mStackTop] =
                func_020190ac(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex]);
            break;
        case 4:
            mUnk_34[++mStackTop] = data_020f18c8->vfunc_65(mPartyIndex);
            break;
        case 3: {
            Unk020346f0G v1;
            v1.mUnk_00 = mPartyIndex;
            v1.mUnk_08 = mUnk_34[mStackTop--] != 0 ? 1 : 0;
            v1.mUnk_04 = mUnk_34[mStackTop--];
            v1.mUnk_09 = OFFSET_PTR(Unk020f4fbcB, gTrialData->mUnk_0c, v1.mUnk_04 * 40)->mUseEndEffect != 0 ? 1 : 0;
            v1.mUnk_0a = 0;
            mUnk_34[++mStackTop] = data_020f18c8->vfunc_55(&v1);
            break;
        }
        case 5: {
            Unk020346f0F *q = data_020f18c8->vfunc_56(mPartyIndex);
            if (q->mUnk_00 != 0) {
                mUnk_34[++mStackTop] = 1;
            } else if (q->mUnk_01 != 0) {
                mUnk_34[++mStackTop] = 2;
            } else {
                mUnk_34[++mStackTop] = 0;
            }
            break;
        }
        case 6:
            if (data_020f18c8->vfunc_65(mPartyIndex) != 0) {
                return 1;
            }
            mUnk_34[++mStackTop] = 0;
            break;
        case 7:
            func_020709c4(data_020f4724, mUnk_34[mStackTop--]);
            mUnk_34[++mStackTop] = 0;
            break;
        case 8:
            func_02070950(data_020f4724);
            mUnk_34[++mStackTop] = 0;
            break;
        case 9: {
            Unk020346f0F *q = data_020f18c8->vfunc_56(mPartyIndex);
            switch (mUnk_34[mStackTop--]) {
                case 0:
                    if (q->mUnk_02 == 0) {
                        mUnk_34[++mStackTop] = 0;
                    } else if (q->mUnk_01 != 0) {
                        mUnk_34[++mStackTop] = 2;
                    } else if (q->mUnk_00 != 0) {
                        mUnk_34[++mStackTop] = 1;
                    } else {
                        mUnk_34[++mStackTop] = 3;
                    }
                    break;
                case 1: {
                    s32 t = q->mUnk_04;
                    mUnk_34[++mStackTop] = t;
                    break;
                }
                case 2: {
                    s32 t = q->mUnk_08;
                    mUnk_34[++mStackTop] = t;
                    break;
                }
                case 3: {
                    s32 t = q->mUnk_0c;
                    mUnk_34[++mStackTop] = t;
                    break;
                }
            }
            break;
        }
    }
    return 3;
}

s32 ScriptThread::func_0209c4d4(s32) {
    s32 x = mUnk_34[mStackTop--];
    s32 y = mUnk_34[mStackTop--];
    data_020f18c8->vfunc_2(y, x);
    return 3;
}

s32 ScriptThread::func_0209c498(s32) {
    s32 x = mUnk_34[mStackTop--];
    mStackTop--;
    mStackTop--;
    data_020f18c8->vfunc_19(mPartyIndex, x);
    return 3;
}

s32 ScriptThread::func_0209c41c(s32) {
    s32 r5 = mUnk_34[mStackTop--];
    s32 r6 = mUnk_34[mStackTop--];
    s32 r7 = mUnk_34[mStackTop--];
    Unk02003260A *o = func_02003758(gCharacterMgr, mUnk_34[mStackTop--]);
    Vec3 w;
    w = GetMapPointPosition(data_020f475c, r7);
    w.y = r5 << 9;
    if (o != 0) {
        o->vfunc_e4(&w, r6);
    }
    return 3;
}

s32 ScriptThread::func_0209c18c(s32) {
    Map *r6 = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mUnk_2f8;
    s32 k = mUnk_34[mStackTop--];
    s32 n = 0;
    s32 i;
    switch (k) {
        case 0: {
            Unk020346f0F *q = data_020f18c8->vfunc_57(mPartyIndex);
            if (q != 0) {
                {
                    s32 t = q->mUnk_00;
                    mUnk_34[++mStackTop] = t;
                }
            } else {
                mUnk_34[++mStackTop] = n;
            }
            break;
        }
        case 1: {
            Unk020346f0F *q = data_020f18c8->vfunc_57(mPartyIndex);
            if (q != 0) {
                {
                    s32 t = q->mUnk_04;
                    mUnk_34[++mStackTop] = t;
                }
            } else {
                mUnk_34[++mStackTop] = n;
            }
            break;
        }
        case 2:
            if (r6->mUnk_1a38 != 0) {
                for (i = 0; i < 214; i++) {
                    r6->mUnk_1a38[i] = r6->mUnk_1a38 != 0 ? ((r6->mUnk_1a38[i] & 1) > 0 ? 1 : 0) : 0;
                }
            }
            for (i = 0; i < 214; i++) {
                u8 *t = r6->mUnk_1a38;
                s32 f = t != 0 ? ((t[i] & 1) > 0 ? 1 : 0) : 0;
                if (f != 0) {
                    n++;
                }
            }
            mUnk_34[++mStackTop] = n;
            break;
        case 3: {
            u8 *t2 = (u8 *) AllocBlock(214);
            func_020d342c(t2, n, 214);
            for (i = 0; i < 214; i++) {
                s32 f = r6->mUnk_1a38 != 0 ? ((r6->mUnk_1a38[i] & 1) > 0 ? 1 : 0) : 0;
                if (f != 0) {
                    t2[i] = 1;
                    n++;
                }
            }
            for (i = 0; i < 214; i++) {
                if (t2[i] != 0) {
                    s32 f = r6->mUnk_1a38 != 0 ? (r6->mUnk_1a38[i] >> 1) : 0;
                    if (f != 0) {
                        n--;
                    }
                }
            }
            mUnk_34[++mStackTop] = n;
            ::operator delete(t2);
            break;
        }
        case 4:
            data_020f18c8->vfunc_20(mPartyIndex);
            mUnk_34[++mStackTop] = n;
            break;
        case 5: {
            Unk020346f0F *q = data_020f18c8->vfunc_57(mPartyIndex);
            if (q != 0) {
                {
                    s32 t = q->mUnk_01;
                    mUnk_34[++mStackTop] = t;
                }
            } else {
                mUnk_34[++mStackTop] = n;
            }
            break;
        }
        case 6: {
            Unk020346f0F *q = data_020f18c8->vfunc_57(mPartyIndex);
            if (q != 0) {
                {
                    s32 t = q->mUnk_02;
                    mUnk_34[++mStackTop] = t;
                }
            } else {
                mUnk_34[++mStackTop] = n;
            }
            break;
        }
        case 7: {
            Unk020346f0F *q = data_020f18c8->vfunc_57(mPartyIndex);
            if (q != 0) {
                {
                    s32 t = q->mUnk_08;
                    mUnk_34[++mStackTop] = t;
                }
            } else {
                mUnk_34[++mStackTop] = n;
            }
            break;
        }
    }
    return 3;
}

s32 ScriptThread::func_0209c094(s32) {
    s32 k = mUnk_34[mStackTop--];
    s32 n = 0;
    s32 i;
    switch (k) {
        case 0:
            for (i = 0x200015; n == 0 && i < 0x200033; i++) {
                if (GetVariable(gMissionState, i) == 1) {
                    n = i;
                }
            }
            mUnk_34[++mStackTop] = i;
            break;
        case 1: {
            s32 r4 =
                CountObtainedItemsOfKind(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], 3);
            for (i = 0x200015; i < 0x200033; i++) {
                if (GetVariable(gMissionState, i) == 2) {
                    r4++;
                }
            }
            mUnk_34[++mStackTop] = r4;
            break;
        }
        case 2:
            for (i = 0x200015; i < 0x200033; i++) {
                if (GetVariable(gMissionState, i) == 1) {
                    SetVariable(gMissionState, i, 2);
                    n++;
                }
            }
            mUnk_34[++mStackTop] = n;
            break;
    }
    return 3;
}

s32 func_0209c084(s32 a) {
    return data_020eef04[a & 7];
}

s32 ScriptThread::func_0209bc7c(s32) {
    Unk02040018S v1;
    s32 x = mUnk_34[mStackTop--];
    if (x == 5) {
        UnkStruct_02007bc4 *p = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
        v1.mUnk_00 = mUnk_34[mStackTop--];
        v1.mUnk_08 = 0;
        v1.mUnk_0c = *p->vfunc_130();
        v1.mUnk_24 = 0;
        v1.mUnk_26 = -1;
        v1.mUnk_2c = 0;
        v1.mUnk_04 = 1;
        v1.mUnk_28 = mPartyIndex;
        v1.mUnk_2a = 0;
        Unk02003260A *o = (Unk02003260A *) new (func_020038b0(gCharacterMgr)) Pokemon(&v1, p->mUnk_2f8);
        func_02002e00(gCharacterMgr, o);
        mUnk_34[++mStackTop] = func_02003810(gCharacterMgr, o);
        o->mUnk_418 |= 0x80000;
        o->mUnk_478 = 0;
        return 3;
    }
    Unk02003260A *o;
    if (x <= 8) {
        o = func_02003758(gCharacterMgr, mUnk_34[mStackTop--]);
        if (o == 0) {
            mUnk_34[++mStackTop] = 0;
            return 3;
        }
        if (o->vfunc_08() != 3 && o->vfunc_08() != 4) {
            mUnk_34[++mStackTop] = 0;
            return 3;
        }
    }
    {
        switch (x) {
            case 0:
                ((Pokemon *) o)->StartState18Ahead(func_0209c084(mUnk_34[mStackTop--] & 7));
                mUnk_34[++mStackTop] = 0;
                break;
            case 1:
                ((Pokemon *) o)->SetState15();
                mUnk_34[++mStackTop] = 0;
                break;
            case 2:
                o->vfunc_f0();
                mUnk_34[++mStackTop] = 0;
                break;
            case 3:
                o->vfunc_f4();
                mUnk_34[++mStackTop] = 0;
                break;
            case 4:
                mUnk_34[++mStackTop] = ((Pokemon *) o)->IsNotInState15To18();
                break;
            case 6: {
                UnkStruct_02007bc4 *p = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
                v1.mUnk_00 = o->vfunc_10();
                v1.mUnk_08 = 0;
                v1.mUnk_0c = *o->vfunc_130();
                v1.mUnk_24 = o->vfunc_2c();
                v1.mUnk_26 = o->vfunc_28();
                v1.mUnk_2c = 0;
                v1.mUnk_04 = 1;
                v1.mUnk_28 = mPartyIndex;
                v1.mUnk_2a = 0;
                u16 v2 = o->mUnk_478;
                if (o != 0) {
                    o->vfunc_04();
                }
                o = (Unk02003260A *) new (func_020038b0(gCharacterMgr)) Pokemon(&v1, p->mUnk_2f8);
                func_02002e00(gCharacterMgr, o);
                mUnk_34[++mStackTop] = func_02003810(gCharacterMgr, o);
                o->mUnk_418 |= 0x80000;
                o->mUnk_478 = v2;
                if (v1.mUnk_26 != -1) {
                    MapSpawnMgr *q = p->mUnk_2f8->mUnk_19e4;
                    if (q != 0) {
                        SetSpawnSlotCharacter(q, o, o->vfunc_28());
                    }
                }
                break;
            }
            case 7:
                ((Pokemon *) o)->StartIndexedAction(mUnk_34[mStackTop--]);
                mUnk_34[++mStackTop] = 0;
                break;
            case 8:
                mUnk_34[++mStackTop] = ((Pokemon *) o)->IsInSteeredState();
                break;
            case 9:
                StartFollowerRunsToPosition(&gGameData->mParties[mPartyIndex], 0);
                mUnk_34[++mStackTop] = 0;
                break;
            case 10:
                ReturnRecalledFollowers(&gGameData->mParties[mPartyIndex]);
                mUnk_34[++mStackTop] = 0;
                break;
            case 11:
                if (AreFollowerControlsDone(&gGameData->mParties[mPartyIndex]) == 0) {
                    return 1;
                }
                mUnk_34[++mStackTop] = 0;
                break;
            case 12: {
                s32 t = mUnk_34[mStackTop--];
                RecallFollowers(&gGameData->mParties[mPartyIndex], t != 0 ? 1 : 0);
                mUnk_34[++mStackTop] = 0;
                break;
            }
        }
    }
    return 3;
}

s32 ScriptThread::func_0209bb10(s32) {
    Vec3 v;
    Vec3 u;
    Vec3 w;
    s32 q;
    s32 k;
    k = mUnk_34[mStackTop--];
    q = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mUnk_2f8->mUnk_04;
    switch (k) {
        case 0: {
            Vec3 *t = func_02003758(gCharacterMgr, mUnk_34[mStackTop--])->vfunc_130();
            v.x = t->x;
            v.y = t->y;
            v.z = t->z;
            Vec3 *p = func_02003758(gCharacterMgr, mUnk_34[mStackTop--])->vfunc_130();
            s32 x = (p->x - v.x) / 2;
            s32 z = (p->z - v.z) / 2;
            mUnk_34[++mStackTop] = func_0209af74(data_020f475c, v, x >> 9, z >> 9, q, mUnk_34[74]);
            break;
        }
        case 1: {
            u = GetMapPointPosition(data_020f475c, mUnk_34[mStackTop--]);
            v.x = u.x;
            v.y = u.y;
            v.z = u.z;
            w = GetMapPointPosition(data_020f475c, mUnk_34[mStackTop--]);
            s32 x = (w.x - v.x) / 2;
            s32 z = (w.z - v.z) / 2;
            mUnk_34[++mStackTop] = func_0209af74(data_020f475c, v, x >> 9, z >> 9, q, mUnk_34[74]);
            break;
        }
    }
    return 3;
}

s32 func_0209ba74(ScriptMgr *a, s32 b) {
    s32 i;
    if (b != -1) {
        if (func_02003758(gCharacterMgr, b) != 0) {
            for (i = 0; i < 8; i++) {
                s32 v = a->mUnk_434[i];
                if (b == v) {
                    return 0;
                }
                if (v == -1) {
                    a->mUnk_434[i] = b;
                    return 1;
                }
            }
        }
    } else {
        for (i = 0; i < 8; i++) {
            a->mUnk_434[i] = -1;
        }
        a->mUnk_454 = 0;
        a->mUnk_458 = 0;
        a->mUnk_45c = 0;
        a->mUnk_460 = 0;
        a->mUnk_464 = 0;
        a->mUnk_468 = -1;
        return 1;
    }
    return 0;
}

s32 func_0209ba30(ScriptMgr *a, s32 b) {
    s32 i;
    if (b <= 0 || b >= 236) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        if (a->mUnk_434[i] == -1) {
            a->mUnk_434[i] = b | 0xff000000;
            return 1;
        }
    }
    return 0;
}

void func_0209b7a8(ScriptMgr *a, s32 b, s32 c, s32 d) {
    s32 n = 0;
    s32 i;
    for (i = 0; i < 8; i++) {
        n += a->mUnk_434[i] != -1 ? 1 : 0;
    }
    if (n == 0) {
        return;
    }
    UnkStruct_02007bc4 *p = GetMemberCharacter(&gGameData->mParties[b], 0);
    UnkStruct_02053f40 *t = data_020f18c8->vfunc_94(b);
    UnkStruct_020f18c8 *g = data_020f18c8;
    Unk02053e88A v = func_02053dd0(t, p->mUnk_2f8);
    UnkStruct_0201f3d0 e = g->vfunc_50(&v, 0);
    e.mPartyIndex = b;
    e.mPokemonCount = n;
    e.mUnk_14 = a->mUnk_458;
    e.mUnk_1c = a->mUnk_45c;
    e.mUnk_18 = a->mUnk_460;
    e.mUnk_20 = a->mUnk_464;
    if (a->mUnk_468 == -1) {
        if (p->vfunc_10() == 1) {
            e.mUnk_24 = 0;
        }
        if (p->vfunc_10() == 2) {
            e.mUnk_24 = 1;
        }
    } else {
        e.mUnk_24 = a->mUnk_468;
    }
    if (c != 0) {
        e.mUnk_02 = c;
    }
    if (d == -1) {
        d = 0x91003;
    }
    e.mUnk_20 = d;
    if ((a->mUnk_454 & 1) != 0) {
        e.mUnk_26 = 1;
    }
    if ((a->mUnk_454 & 2) != 0) {
        e.mUnk_27 = 1;
    }
    if ((a->mUnk_454 & 4) != 0) {
        e.mUnk_28 = 1;
    }
    if ((a->mUnk_454 & 8) != 0) {
        e.mUnk_2a = 1;
    }
    if ((a->mUnk_454 & 16) != 0) {
        e.mUnk_2c = 1;
    }
    if ((a->mUnk_454 & 128) != 0) {
        e.mUnk_29 = 1;
    }
    if ((a->mUnk_454 & 32) != 0) {
        e.mUnk_2d = 0;
        e.mUnk_2e = 0;
    }
    for (i = 0; i < n; i++) {
        s32 r = a->mUnk_434[i];
        if ((r & 0xff000000) == 0) {
            Unk02003260A *o = func_02003758(gCharacterMgr, r);
            e.mPokemon.mUnk_00[i].mUnk_00 = o->vfunc_10();
            e.mPokemon.mUnk_00[i].mUnk_09 = 1;
            SetCharacterHandle(&e.mPokemon.mUnk_00[i].mUnk_0c, o);
            e.mPokemon.mUnk_00[i].mUnk_04 = o->vfunc_138();
            e.mPokemon.mUnk_00[i].mUnk_08 = (o->mUnk_418 & 0x1000000) != 0 ? 1 : 0;
        } else {
            e.mPokemon.mUnk_00[i].mUnk_00 = r & 0xffffff;
            e.mPokemon.mUnk_00[i].mUnk_09 = 0;
            SetCharacterHandle(&e.mPokemon.mUnk_00[i].mUnk_0c, 0);
            e.mPokemon.mUnk_00[i].mUnk_04 = 0x3244;
            e.mPokemon.mUnk_00[i].mUnk_08 = 0;
        }
    }
    data_020f18c8->vfunc_53(&e);
    func_0209ba74(a, -1);
}

inline MapFgmHandle::MapFgmHandle() {
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 127;
}

inline MapFgmHandle::~MapFgmHandle() {
    RemoveMapFgmHandleFromList(this);
}

void func_0209b7a0(ScriptThread *a) {
    func_020a52fc(a);
}

void func_0209b788(ScriptThread *a, Unk02003260A *b) {
    SetCharacterHandle(&a->mOwner, b);
    func_020a52fc(a);
}

s32 func_0209b770(ScriptThread *a) {
    if (a->mPc == a->mCode && a->mWaitTimer == 0) {
        return 1;
    }
    return 0;
}

s32 func_0209b758(ScriptThread *a) {
    if ((u32) a->mPc >= (u32) a->mCode + a->mCodeSize - 1) {
        return 1;
    }
    return 0;
}

void func_0209b748(ScriptThread *a, s32 b) {
    SetThreadScript(a->mScriptMgr, a, b);
}

static inline s32 func_0209b45c_inline(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

ScriptMgr *func_0209b45c(ScriptMgr *a, s32 b, s32 c) {
    CompressibleFile f;
    DataFile g;
    DataFile h;
    DataFile k;
    DataFile l;
    const char *r4;
    const char *r6;
    s32 v;
    u32 n;
    void *q;
    s32 i;
    s32 j;
    s32 m;
    ScriptThread *e;
    a->mScriptData = 0;
    a->mScripts = 0;
    a->mParamData = 0;
    a->mParams = 0;
    a->mScriptCount = 0;
    a->mUnk_2c = 0;
    data_020f475c = a;
    func_0209af58(a);
    v = c;
    if (c > 0) {
        if (c < DELIVERY_MISSION_FIRST_ID || c > DELIVERY_MISSION_LAST_ID) {
            if (c < 0x1000) {
                if (c == 100) {
                    v = 0;
                }
                if (c == 200) {
                    v = 25;
                }
                if (c == 201) {
                    v = 26;
                }
                if (c == 202) {
                    v = 27;
                }
                if (c >= 50 && c < 100) {
                    v = c - 22;
                }
                r4 = data_020eef24[v].mUnk_00;
                r6 = data_020eef24[v].mUnk_04;
            } else {
                r4 = OFFSET_PTR(const char, gMissionData, 0x1a4);
                r6 = OFFSET_PTR(const char, gMissionData, 0x1e4);
            }
            InitFile(&f);
            if (OpenCompressibleFile(&f, r4)) {
                a->mScriptData = AllocBlock((GetFileDataSize(&f) + 4) >> 2 << 2);
                ReadFileData(&f, a->mScriptData, 0);
                DC_FlushRange(a->mScriptData, GetFileDataSize(&f));
                n = GetFileDataSize(&f);
                q = a->mScriptData;
                ClearDataFile(&g);
                LoadDataFileData(&g, q, n);
                a->mScripts = (ScriptRecord **) FindDataFileEntry(&g, "table");
                a->mScriptCount = *(s32 *) a->mScripts;
            }
            if (OpenCompressibleFile(&f, r6)) {
                a->mParamData = AllocBlock((GetFileDataSize(&f) + 4) >> 2 << 2);
                ReadFileData(&f, a->mParamData, 0);
                DC_FlushRange(a->mParamData, GetFileDataSize(&f));
                n = GetFileDataSize(&f);
                q = a->mParamData;
                ClearDataFile(&h);
                LoadDataFileData(&h, q, n);
                a->mParams = (s32 *) FindDataFileEntry(&h, "paramlist");
            }
            if (func_0209b45c_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        } else {
            const void *data = gMissionData->mUnk_14c;
            u32 size = gMissionData->mUnk_158;
            ClearDataFile(&k);
            LoadDataFileData(&k, data, size);
            a->mScripts = (ScriptRecord **) FindDataFileEntry(&k, "table");
            a->mScriptCount = *(s32 *) a->mScripts;
            data = gMissionData->mUnk_150;
            size = gMissionData->mUnk_15c;
            ClearDataFile(&l);
            LoadDataFileData(&l, data, size);
            a->mParams = (s32 *) FindDataFileEntry(&l, "paramlist");
        }
    }
    a->mFirst = 0;
    a->mLast = 0;
    a->mCount = 0;
    a->mFreeThreads.mFirst = 0;
    a->mFreeThreads.mLast = 0;
    a->mFreeThreads.mCount = 0;
    m = 1;
    for (i = 0; i < b; i++) {
        e = new ScriptThread(a, m++);
        AppendListNode(a, &a->mFreeThreads, (ListNode *) e);
    }
    for (j = 0; j < 8; j++) {
        a->mUnk_434[j] = -1;
    }
    a->mUnk_454 = 0;
    a->mUnk_458 = 0;
    a->mUnk_45c = 0;
    a->mUnk_460 = 0;
    a->mUnk_464 = 0;
    a->mUnk_468 = -1;
    return a;
}

ScriptMgr *func_0209b3c8(ScriptMgr *a) {
    ScriptThread *p;
    if (a->mParamData != 0) {
        FreeBlock(a->mParamData);
    }
    if (a->mScriptData != 0) {
        FreeBlock(a->mScriptData);
    }
    while (a->mFirst != 0) {
        p = (ScriptThread *) RemoveLastListNode(a, a);
        if (p != 0) {
            p->mMapFgm.MapFgmHandle::~MapFgmHandle();
            ::operator delete(p);
        }
    }
    while (a->mFreeThreads.mFirst != 0) {
        p = (ScriptThread *) RemoveLastListNode(a, &a->mFreeThreads);
        if (p != 0) {
            p->mMapFgm.MapFgmHandle::~MapFgmHandle();
            ::operator delete(p);
        }
    }
    data_020f475c = 0;
    return a;
}

void func_0209b390(ScriptMgr *a) {
    ScriptThread *p = (ScriptThread *) a->mFirst;
    s32 i;
    for (i = 0; i < a->mCount; i++) {
        if (p->mRunByMgr == 1) {
            func_0209b7a0(p);
        }
        if (func_0209b758(p) != 0) {
            ScriptThread *q = p;
            p = p->mNext;
            StopScriptThread(a, (ListNode *) q);
        } else {
            p = p->mNext;
        }
    }
}

void func_0209b34c(ScriptMgr *a) {
    ScriptThread *p = (ScriptThread *) a->mFirst;
    s32 i;
    for (i = 0; i < a->mCount; i++) {
        if (p->mRunByMgr == 1) {
            if (func_0209b770(p) != 0) {
                func_0209b7a0(p);
            }
        }
        if (func_0209b758(p) != 0) {
            ScriptThread *q = p;
            p = p->mNext;
            StopScriptThread(a, (ListNode *) q);
        } else {
            p = p->mNext;
        }
    }
}

s32 func_0209b2f0(ScriptMgr *a, s32 b, s32 c, Unk02003260A *d) {
    ScriptThread *e = (ScriptThread *) RemoveLastListNode(a, &a->mFreeThreads);
    if (e != 0) {
        e->mPartyIndex = c;
        SetCharacterHandle(&e->mOwner, d);
        e->mRunByMgr = 1;
        SetThreadScript(a, e, b);
        AppendListNode(a, a, (ListNode *) e);
    } else {
        OS_Terminate();
    }
    return e->mThreadNo;
}
