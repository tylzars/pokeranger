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

struct ScriptFileNames {
    /* 00 */ const char *mScriptName;
    /* 04 */ const char *mParamName;
};

ScriptMgr *gScriptMgr;

static char gParamArenaDatName[] = "mission/param_arena.dat";
static char gParamQuestDatName[] = "mission/param_quest.dat";
static char gScriptArenaDatName[] = "mission/script_arena.dat";
static char gScriptQuestDatName[] = "mission/script_quest.dat";
static char gParamM011m012DatName[] = "mission/param_m011m012.dat";
static char gParamM008m009DatName[] = "mission/param_m008m009.dat";
static char gParamM007m008DatName[] = "mission/param_m007m008.dat";
static char gParamM012m013DatName[] = "mission/param_m012m013.dat";
static char gParamM004m005DatName[] = "mission/param_m004m005.dat";
static char gParamM018m020DatName[] = "mission/param_m018m020.dat";
static char gParamM006m007DatName[] = "mission/param_m006m007.dat";
static char gParamM013m014DatName[] = "mission/param_m013m014.dat";
static char gParamM014m016DatName[] = "mission/param_m014m016.dat";
static char gParamM001m002DatName[] = "mission/param_m001m002.dat";
static char gParamM000m001DatName[] = "mission/param_m000m001.dat";
static char gParamM016m018DatName[] = "mission/param_m016m018.dat";
static char gParamM010m011DatName[] = "mission/param_m010m011.dat";
static char gParamM002m003DatName[] = "mission/param_m002m003.dat";
static char gParamM003m004DatName[] = "mission/param_m003m004.dat";
static char gParamM005m006DatName[] = "mission/param_m005m006.dat";
static char gScriptM008m009DatName[] = "mission/script_m008m009.dat";
static char gScriptM005m006DatName[] = "mission/script_m005m006.dat";
static char gScriptM011m012DatName[] = "mission/script_m011m012.dat";
static char gScriptM001m002DatName[] = "mission/script_m001m002.dat";
static char gScriptM012m013DatName[] = "mission/script_m012m013.dat";
static char gScriptM002m003DatName[] = "mission/script_m002m003.dat";
static char gScriptM013m014DatName[] = "mission/script_m013m014.dat";
static char gScriptM014m016DatName[] = "mission/script_m014m016.dat";
static char gScriptM016m018DatName[] = "mission/script_m016m018.dat";
static char gScriptM010m011DatName[] = "mission/script_m010m011.dat";
static char gScriptM003m004DatName[] = "mission/script_m003m004.dat";
static char gScriptM007m008DatName[] = "mission/script_m007m008.dat";
static char gScriptM000m001DatName[] = "mission/script_m000m001.dat";
static char gScriptM018m020DatName[] = "mission/script_m018m020.dat";
static char gScriptM006m007DatName[] = "mission/script_m006m007.dat";
static char gScriptM004m005DatName[] = "mission/script_m004m005.dat";
static char gParamMission002DatName[] = "mission/param_mission002.dat";
static char gParamMission016DatName[] = "mission/param_mission016.dat";
static char gParamMission003DatName[] = "mission/param_mission003.dat";
static char gParamMission004DatName[] = "mission/param_mission004.dat";
static char gParamMission005DatName[] = "mission/param_mission005.dat";
static char gParamMission006DatName[] = "mission/param_mission006.dat";
static char gParamMission007DatName[] = "mission/param_mission007.dat";
static char gParamMission008DatName[] = "mission/param_mission008.dat";
static char gParamMission009DatName[] = "mission/param_mission009.dat";
static char gParamMission010DatName[] = "mission/param_mission010.dat";
static char gParamMission011DatName[] = "mission/param_mission011.dat";
static char gParamMission012DatName[] = "mission/param_mission012.dat";
static char gParamMission013DatName[] = "mission/param_mission013.dat";
static char gParamMission014DatName[] = "mission/param_mission014.dat";
static char gParamMission015DatName[] = "mission/param_mission015.dat";
static char gParamMission017DatName[] = "mission/param_mission017.dat";
static char gParamMission018DatName[] = "mission/param_mission018.dat";
static char gParamMission019DatName[] = "mission/param_mission019.dat";
static char gParamMission020DatName[] = "mission/param_mission020.dat";
static char gParamMission021DatName[] = "mission/param_mission021.dat";
static char gParamMission022DatName[] = "mission/param_mission022.dat";
static char gParamMission023DatName[] = "mission/param_mission023.dat";
static char gParamMission024DatName[] = "mission/param_mission024.dat";
static char gParamRangertestDatName[] = "mission/param_rangertest.dat";
static char gParamRangerbaseDatName[] = "mission/param_rangerbase.dat";
static char gParamMission100DatName[] = "mission/param_mission100.dat";
static char gParamMission001DatName[] = "mission/param_mission001.dat";
static char gScriptMission001DatName[] = "mission/script_mission001.dat";
static char gScriptMission002DatName[] = "mission/script_mission002.dat";
static char gScriptMission005DatName[] = "mission/script_mission005.dat";
static char gScriptMission006DatName[] = "mission/script_mission006.dat";
static char gScriptMission008DatName[] = "mission/script_mission008.dat";
static char gScriptMission009DatName[] = "mission/script_mission009.dat";
static char gScriptMission013DatName[] = "mission/script_mission013.dat";
static char gScriptMission014DatName[] = "mission/script_mission014.dat";
static char gScriptMission016DatName[] = "mission/script_mission016.dat";
static char gScriptMission017DatName[] = "mission/script_mission017.dat";
static char gScriptMission020DatName[] = "mission/script_mission020.dat";
static char gScriptMission021DatName[] = "mission/script_mission021.dat";
static char gScriptMission023DatName[] = "mission/script_mission023.dat";
static char gScriptMission024DatName[] = "mission/script_mission024.dat";
static char gScriptMission100DatName[] = "mission/script_mission100.dat";
static char gScriptMission003DatName[] = "mission/script_mission003.dat";
static char gScriptMission007DatName[] = "mission/script_mission007.dat";
static char gScriptMission010DatName[] = "mission/script_mission010.dat";
static char gScriptMission015DatName[] = "mission/script_mission015.dat";
static char gScriptMission018DatName[] = "mission/script_mission018.dat";
static char gScriptMission022DatName[] = "mission/script_mission022.dat";
static char gScriptRangertestDatName[] = "mission/script_rangertest.dat";
static char gScriptMission004DatName[] = "mission/script_mission004.dat";
static char gScriptMission011DatName[] = "mission/script_mission011.dat";
static char gScriptMission019DatName[] = "mission/script_mission019.dat";
static char gScriptRangerbaseDatName[] = "mission/script_rangerbase.dat";
static char gScriptMission012DatName[] = "mission/script_mission012.dat";
static s32 gEightWayHeadings[8] = {0x0, 0xc91, 0x1922, 0x25b3, 0x3244, -0x25b3, -0x1922, -0xc91};

static ScriptFileNames gScriptFileNames[45] = {
    {gScriptMission100DatName, gParamMission100DatName}, {gScriptMission001DatName, gParamMission001DatName},
    {gScriptMission002DatName, gParamMission002DatName}, {gScriptMission003DatName, gParamMission003DatName},
    {gScriptMission004DatName, gParamMission004DatName}, {gScriptMission005DatName, gParamMission005DatName},
    {gScriptMission006DatName, gParamMission006DatName}, {gScriptMission007DatName, gParamMission007DatName},
    {gScriptMission008DatName, gParamMission008DatName}, {gScriptMission009DatName, gParamMission009DatName},
    {gScriptMission010DatName, gParamMission010DatName}, {gScriptMission011DatName, gParamMission011DatName},
    {gScriptMission012DatName, gParamMission012DatName}, {gScriptMission013DatName, gParamMission013DatName},
    {gScriptMission014DatName, gParamMission014DatName}, {gScriptMission015DatName, gParamMission015DatName},
    {gScriptMission016DatName, gParamMission016DatName}, {gScriptMission017DatName, gParamMission017DatName},
    {gScriptMission018DatName, gParamMission018DatName}, {gScriptMission019DatName, gParamMission019DatName},
    {gScriptMission020DatName, gParamMission020DatName}, {gScriptMission021DatName, gParamMission021DatName},
    {gScriptMission022DatName, gParamMission022DatName}, {gScriptMission023DatName, gParamMission023DatName},
    {gScriptMission024DatName, gParamMission024DatName}, {gScriptRangertestDatName, gParamRangertestDatName},
    {gScriptArenaDatName, gParamArenaDatName},           {gScriptRangerbaseDatName, gParamRangerbaseDatName},
    {gScriptM000m001DatName, gParamM000m001DatName},     {gScriptM001m002DatName, gParamM001m002DatName},
    {gScriptM002m003DatName, gParamM002m003DatName},     {gScriptM003m004DatName, gParamM003m004DatName},
    {gScriptM004m005DatName, gParamM004m005DatName},     {gScriptM005m006DatName, gParamM005m006DatName},
    {gScriptM006m007DatName, gParamM006m007DatName},     {gScriptM007m008DatName, gParamM007m008DatName},
    {gScriptM008m009DatName, gParamM008m009DatName},     {gScriptM010m011DatName, gParamM010m011DatName},
    {gScriptM011m012DatName, gParamM011m012DatName},     {gScriptM012m013DatName, gParamM012m013DatName},
    {gScriptM013m014DatName, gParamM013m014DatName},     {gScriptM014m016DatName, gParamM014m016DatName},
    {gScriptM016m018DatName, gParamM016m018DatName},     {gScriptM018m020DatName, gParamM018m020DatName},
    {gScriptQuestDatName, gParamQuestDatName},
};

s32 ScriptThread::ScriptProcessMessage(s32 isWaiting) {
    switch (mStack[mStackTop--]) {
        case 0: {
            s32 x = mStack[mStackTop--];
            (&gMessageTextMgr->mNumber1)[mStack[mStackTop--]] = x;
            break;
        }
        case 6: {
            s32 x = mStack[mStackTop--];
            s32 y = mStack[mStackTop--];
            (&gMessageTextMgr->mPokemonId1)[y] = GetSpeciesNo(x);
            break;
        }
        case 7: {
            s32 x = mStack[mStackTop--];
            (&gMessageTextMgr->mYakumonoId1)[mStack[mStackTop--]] = x;
            break;
        }
        case 8: {
            s32 x = mStack[mStackTop--];
            (&gMessageTextMgr->mPokemonId3)[mStack[mStackTop--]] = x;
            break;
        }
        case 1: {
            s32 textIndex = mStack[mStackTop--];
            s32 textFile = mStack[mStackTop--];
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
                    mMessageWindow = ShowCharacterMessage(1, speakerId, (textFile << 16) | textIndex);
                    if ((mMessageWidth | mMessageLines) != 0) {
                        mMessageWindow->func_02099b80(mMessageLines, mMessageWidth);
                        mMessageWidth = 0;
                        mMessageLines = 0;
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
        case 2: {
            s32 textIndex = mStack[mStackTop--];
            s32 textFile = mStack[mStackTop--];
            if (isWaiting == 0) {
                MessageWindow *oldWindow = mMessageWindow;
                if (oldWindow != NULL) {
                    delete oldWindow;
                }
                mMessageWindow = ShowCharacterMessage(2, 0, (textFile << 16) | textIndex);
                if ((mMessageWidth | mMessageLines) != 0) {
                    mMessageWindow->func_02099b80(mMessageLines, mMessageWidth);
                    mMessageWidth = 0;
                    mMessageLines = 0;
                }
                return 1;
            }
            u8 windowBits = mMessageWindow->mUnk_4d;
            if ((windowBits & 2) <= 0 && (windowBits & 8) <= 0) {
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
            s32 x = mStack[mStackTop--];
            UnkStruct_020f18c8 *modeMgr = data_020f18c8;
            modeMgr->vfunc_103(FindCharacter(gCharacterMgr, x));
            break;
        }
        case 5: {
            s32 x = mStack[mStackTop--];
            if (isWaiting == 0) {
                if (mMessageWindow != NULL) {
                    mMessageWindow->func_02099df4(x);
                }
                return 1;
            }
            u8 windowBits = mMessageWindow->mUnk_4d;
            if ((windowBits & 2) <= 0 && (windowBits & 8) <= 0) {
                return 1;
            }
            break;
        }
        case 9:
            mMessageLines = mStack[mStackTop--];
            mMessageWidth = mStack[mStackTop--];
            break;
    }
    return 3;
}

s32 ScriptThread::ScriptExecTrial(s32) {
    switch (mStack[mStackTop--]) {
        case 0:
            mStack[++mStackTop] =
                GetFirstUnclearedTrial(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex]);
            break;
        case 1: {
            s32 top = mStackTop;
            mStackTop--;
            mStack[++mStackTop] =
                gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mTrialClearFlags[mStack[top]] !=
                        0
                    ? 1
                    : 0;
            break;
        }
        case 2:
            mStack[++mStackTop] =
                GetLeadingClearedTrialCount(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex]);
            break;
        case 4:
            mStack[++mStackTop] = data_020f18c8->vfunc_65(mPartyIndex);
            break;
        case 3: {
            Unk020346f0G request;
            request.mUnk_00 = mPartyIndex;
            request.mUnk_08 = mStack[mStackTop--] != 0 ? 1 : 0;
            request.mUnk_04 = mStack[mStackTop--];
            request.mUnk_09 =
                OFFSET_PTR(TrialTableEntry, gTrialData->mUnk_0c, request.mUnk_04 * 40)->mUseEndEffect != 0 ? 1 : 0;
            request.mUnk_0a = 0;
            mStack[++mStackTop] = data_020f18c8->vfunc_55(&request);
            break;
        }
        case 5: {
            Unk020346f0F *result = data_020f18c8->vfunc_56(mPartyIndex);
            if (result->mUnk_00 != 0) {
                mStack[++mStackTop] = 1;
            } else if (result->mUnk_01 != 0) {
                mStack[++mStackTop] = 2;
            } else {
                mStack[++mStackTop] = 0;
            }
            break;
        }
        case 6:
            if (data_020f18c8->vfunc_65(mPartyIndex) != 0) {
                return 1;
            }
            mStack[++mStackTop] = 0;
            break;
        case 7:
            func_020709c4(data_020f4724, mStack[mStackTop--]);
            mStack[++mStackTop] = 0;
            break;
        case 8:
            func_02070950(data_020f4724);
            mStack[++mStackTop] = 0;
            break;
        case 9: {
            Unk020346f0F *result = data_020f18c8->vfunc_56(mPartyIndex);
            switch (mStack[mStackTop--]) {
                case 0:
                    if (result->mUnk_02 == 0) {
                        mStack[++mStackTop] = 0;
                    } else if (result->mUnk_01 != 0) {
                        mStack[++mStackTop] = 2;
                    } else if (result->mUnk_00 != 0) {
                        mStack[++mStackTop] = 1;
                    } else {
                        mStack[++mStackTop] = 3;
                    }
                    break;
                case 1: {
                    s32 t = result->mUnk_04;
                    mStack[++mStackTop] = t;
                    break;
                }
                case 2: {
                    s32 t = result->mUnk_08;
                    mStack[++mStackTop] = t;
                    break;
                }
                case 3: {
                    s32 t = result->mUnk_0c;
                    mStack[++mStackTop] = t;
                    break;
                }
            }
            break;
        }
    }
    return 3;
}

s32 ScriptThread::ScriptRequestMission(s32) {
    s32 x = mStack[mStackTop--];
    s32 y = mStack[mStackTop--];
    data_020f18c8->vfunc_2(y, x);
    return 3;
}

s32 ScriptThread::ScriptRequestCompe(s32) {
    s32 x = mStack[mStackTop--];
    mStackTop--;
    mStackTop--;
    data_020f18c8->vfunc_19(mPartyIndex, x);
    return 3;
}

s32 ScriptThread::ScriptStartMoveToMapPoint(s32) {
    s32 height = mStack[mStackTop--];
    s32 callCount = mStack[mStackTop--];
    s32 pointId = mStack[mStackTop--];
    Unk02003260A *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    Vec3 position;
    position = GetMapPointPosition(gScriptMgr, pointId);
    position.y = height << 9;
    if (character != NULL) {
        character->vfunc_e4(&position, callCount);
    }
    return 3;
}

s32 ScriptThread::ScriptExecCompe(s32) {
    Map *map = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mUnk_2f8;
    s32 command = mStack[mStackTop--];
    s32 count = 0;
    s32 i;
    switch (command) {
        case 0: {
            Unk020346f0F *q = data_020f18c8->vfunc_57(mPartyIndex);
            if (q != NULL) {
                {
                    s32 t = q->mUnk_00;
                    mStack[++mStackTop] = t;
                }
            } else {
                mStack[++mStackTop] = count;
            }
            break;
        }
        case 1: {
            Unk020346f0F *q = data_020f18c8->vfunc_57(mPartyIndex);
            if (q != NULL) {
                {
                    s32 t = q->mUnk_04;
                    mStack[++mStackTop] = t;
                }
            } else {
                mStack[++mStackTop] = count;
            }
            break;
        }
        case 2:
            if (map->mUnk_1a38 != NULL) {
                for (i = 0; i < 214; i++) {
                    map->mUnk_1a38[i] = map->mUnk_1a38 != NULL ? ((map->mUnk_1a38[i] & 1) > 0 ? 1 : 0) : 0;
                }
            }
            for (i = 0; i < 214; i++) {
                u8 *t = map->mUnk_1a38;
                s32 f = t != NULL ? ((t[i] & 1) > 0 ? 1 : 0) : 0;
                if (f != 0) {
                    count++;
                }
            }
            mStack[++mStackTop] = count;
            break;
        case 3: {
            u8 *t2 = (u8 *) AllocBlock(214);
            func_020d342c(t2, count, 214);
            for (i = 0; i < 214; i++) {
                s32 f = map->mUnk_1a38 != NULL ? ((map->mUnk_1a38[i] & 1) > 0 ? 1 : 0) : 0;
                if (f != 0) {
                    t2[i] = 1;
                    count++;
                }
            }
            for (i = 0; i < 214; i++) {
                if (t2[i] != 0) {
                    s32 f = map->mUnk_1a38 != NULL ? (map->mUnk_1a38[i] >> 1) : 0;
                    if (f != 0) {
                        count--;
                    }
                }
            }
            mStack[++mStackTop] = count;
            ::operator delete(t2);
            break;
        }
        case 4:
            data_020f18c8->vfunc_20(mPartyIndex);
            mStack[++mStackTop] = count;
            break;
        case 5: {
            Unk020346f0F *q = data_020f18c8->vfunc_57(mPartyIndex);
            if (q != NULL) {
                {
                    s32 t = q->mUnk_01;
                    mStack[++mStackTop] = t;
                }
            } else {
                mStack[++mStackTop] = count;
            }
            break;
        }
        case 6: {
            Unk020346f0F *q = data_020f18c8->vfunc_57(mPartyIndex);
            if (q != NULL) {
                {
                    s32 t = q->mUnk_02;
                    mStack[++mStackTop] = t;
                }
            } else {
                mStack[++mStackTop] = count;
            }
            break;
        }
        case 7: {
            Unk020346f0F *q = data_020f18c8->vfunc_57(mPartyIndex);
            if (q != NULL) {
                {
                    s32 t = q->mUnk_08;
                    mStack[++mStackTop] = t;
                }
            } else {
                mStack[++mStackTop] = count;
            }
            break;
        }
    }
    return 3;
}

// Case 2 turns variables 0x200015..0x200032 from 1 to 2; case 1 counts those at 2 as kind 3 items.
s32 ScriptThread::ScriptExecObtainedItems(s32) {
    s32 command = mStack[mStackTop--];
    s32 countOrId = 0;
    s32 i;
    switch (command) {
        case 0:
            for (i = 0x200015; countOrId == 0 && i < 0x200033; i++) {
                if (GetVariable(gMissionState, i) == 1) {
                    countOrId = i;
                }
            }
            mStack[++mStackTop] = i;
            break;
        case 1: {
            s32 r4 =
                CountObtainedItemsOfKind(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], 3);
            for (i = 0x200015; i < 0x200033; i++) {
                if (GetVariable(gMissionState, i) == 2) {
                    r4++;
                }
            }
            mStack[++mStackTop] = r4;
            break;
        }
        case 2:
            for (i = 0x200015; i < 0x200033; i++) {
                if (GetVariable(gMissionState, i) == 1) {
                    SetVariable(gMissionState, i, 2);
                    countOrId++;
                }
            }
            mStack[++mStackTop] = countOrId;
            break;
    }
    return 3;
}

s32 GetEightWayHeading(s32 direction) {
    return gEightWayHeadings[direction & 7];
}

s32 ScriptThread::ScriptProcessCharacter(s32) {
    Unk02040018S request;
    s32 command = mStack[mStackTop--];
    if (command == 5) {
        UnkStruct_02007bc4 *leader = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
        request.mUnk_00 = mStack[mStackTop--];
        request.mUnk_08 = 0;
        request.mUnk_0c = *leader->vfunc_130();
        request.mUnk_24 = 0;
        request.mUnk_26 = -1;
        request.mUnk_2c = 0;
        request.mUnk_04 = 1;
        request.mUnk_28 = mPartyIndex;
        request.mUnk_2a = 0;
        Unk02003260A *character =
            (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&request, leader->mUnk_2f8);
        func_02002e00(gCharacterMgr, character);
        mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, character);
        character->mUnk_418 |= 0x80000;
        character->mUnk_478 = 0;
        return 3;
    }
    Unk02003260A *character;
    if (command <= 8) {
        character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
        if (character == NULL) {
            mStack[++mStackTop] = 0;
            return 3;
        }
        if (character->vfunc_08() != 3 && character->vfunc_08() != 4) {
            mStack[++mStackTop] = 0;
            return 3;
        }
    }
    {
        switch (command) {
            case 0:
                ((Pokemon *) character)->StartState18Ahead(GetEightWayHeading(mStack[mStackTop--] & 7));
                mStack[++mStackTop] = 0;
                break;
            case 1:
                ((Pokemon *) character)->SetState15();
                mStack[++mStackTop] = 0;
                break;
            case 2:
                character->vfunc_f0();
                mStack[++mStackTop] = 0;
                break;
            case 3:
                character->vfunc_f4();
                mStack[++mStackTop] = 0;
                break;
            case 4:
                mStack[++mStackTop] = ((Pokemon *) character)->IsNotInState15To18();
                break;
            case 6: {
                UnkStruct_02007bc4 *leader = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
                request.mUnk_00 = character->vfunc_10();
                request.mUnk_08 = 0;
                request.mUnk_0c = *character->vfunc_130();
                request.mUnk_24 = character->vfunc_2c();
                request.mUnk_26 = character->vfunc_28();
                request.mUnk_2c = 0;
                request.mUnk_04 = 1;
                request.mUnk_28 = mPartyIndex;
                request.mUnk_2a = 0;
                u16 oldValue = character->mUnk_478;
                if (character != NULL) {
                    character->vfunc_04();
                }
                character = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&request, leader->mUnk_2f8);
                func_02002e00(gCharacterMgr, character);
                mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, character);
                character->mUnk_418 |= 0x80000;
                character->mUnk_478 = oldValue;
                if (request.mUnk_26 != -1) {
                    MapSpawnMgr *spawner = leader->mUnk_2f8->mUnk_19e4;
                    if (spawner != NULL) {
                        SetSpawnSlotCharacter(spawner, character, character->vfunc_28());
                    }
                }
                break;
            }
            case 7:
                ((Pokemon *) character)->StartIndexedAction(mStack[mStackTop--]);
                mStack[++mStackTop] = 0;
                break;
            case 8:
                mStack[++mStackTop] = ((Pokemon *) character)->IsInSteeredState();
                break;
            case 9:
                StartFollowerRunsToPosition(&gGameData->mParties[mPartyIndex], 0);
                mStack[++mStackTop] = 0;
                break;
            case 10:
                ReturnRecalledFollowers(&gGameData->mParties[mPartyIndex]);
                mStack[++mStackTop] = 0;
                break;
            case 11:
                if (AreFollowerControlsDone(&gGameData->mParties[mPartyIndex]) == 0) {
                    return 1;
                }
                mStack[++mStackTop] = 0;
                break;
            case 12: {
                s32 plainOnly = mStack[mStackTop--];
                RecallFollowers(&gGameData->mParties[mPartyIndex], plainOnly != 0 ? 1 : 0);
                mStack[++mStackTop] = 0;
                break;
            }
        }
    }
    return 3;
}

s32 ScriptThread::ScriptPushMidpoint(s32) {
    Vec3 basePosition;
    Vec3 firstPoint;
    Vec3 secondPoint;
    s32 mapId;
    s32 command;
    command = mStack[mStackTop--];
    mapId = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mUnk_2f8->mUnk_04;
    switch (command) {
        case 0: {
            Vec3 *firstPosition = FindCharacter(gCharacterMgr, mStack[mStackTop--])->vfunc_130();
            basePosition.x = firstPosition->x;
            basePosition.y = firstPosition->y;
            basePosition.z = firstPosition->z;
            Vec3 *secondPosition = FindCharacter(gCharacterMgr, mStack[mStackTop--])->vfunc_130();
            s32 x = (secondPosition->x - basePosition.x) / 2;
            s32 z = (secondPosition->z - basePosition.z) / 2;
            mStack[++mStackTop] = PushMapPointAtPosition(gScriptMgr, basePosition, x >> 9, z >> 9, mapId, mStack[74]);
            break;
        }
        case 1: {
            firstPoint = GetMapPointPosition(gScriptMgr, mStack[mStackTop--]);
            basePosition.x = firstPoint.x;
            basePosition.y = firstPoint.y;
            basePosition.z = firstPoint.z;
            secondPoint = GetMapPointPosition(gScriptMgr, mStack[mStackTop--]);
            s32 x = (secondPoint.x - basePosition.x) / 2;
            s32 z = (secondPoint.z - basePosition.z) / 2;
            mStack[++mStackTop] = PushMapPointAtPosition(gScriptMgr, basePosition, x >> 9, z >> 9, mapId, mStack[74]);
            break;
        }
    }
    return 3;
}

// Adds a character id to the Pokemon entries once; -1 empties them and resets their options
BOOL AddPokemonEntryOrReset(ScriptMgr *mgr, s32 characterId) {
    s32 i;
    if (characterId != -1) {
        if (FindCharacter(gCharacterMgr, characterId) != NULL) {
            for (i = 0; i < 8; i++) {
                s32 entry = mgr->mPokemonEntries[i];
                if (characterId == entry) {
                    return FALSE;
                }
                if (entry == -1) {
                    mgr->mPokemonEntries[i] = characterId;
                    return TRUE;
                }
            }
        }
    } else {
        for (i = 0; i < 8; i++) {
            mgr->mPokemonEntries[i] = -1;
        }
        mgr->mCaptureFlags = 0;
        mgr->mUnk_458 = 0;
        mgr->mUnk_45c = 0;
        mgr->mUnk_460 = 0;
        mgr->mUnk_464 = 0;
        mgr->mUnk_468 = -1;
        return TRUE;
    }
    return FALSE;
}

// Adds a species number as an entry with no character; the top byte marks it
BOOL AddSpeciesEntry(ScriptMgr *mgr, s32 speciesNo) {
    s32 i;
    if (speciesNo <= 0 || speciesNo >= 236) {
        return FALSE;
    }
    for (i = 0; i < 8; i++) {
        if (mgr->mPokemonEntries[i] == -1) {
            mgr->mPokemonEntries[i] = speciesNo | 0xff000000;
            return TRUE;
        }
    }
    return FALSE;
}

void RequestListedCapture(ScriptMgr *mgr, s32 partyIndex, s32 c, s32 d) {
    s32 entryCount = 0;
    s32 i;
    for (i = 0; i < 8; i++) {
        entryCount += mgr->mPokemonEntries[i] != -1 ? 1 : 0;
    }
    if (entryCount == 0) {
        return;
    }
    UnkStruct_02007bc4 *leader = GetMemberCharacter(&gGameData->mParties[partyIndex], 0);
    UnkStruct_02053f40 *t = data_020f18c8->vfunc_94(partyIndex);
    UnkStruct_020f18c8 *g = data_020f18c8;
    Unk02053e88A v = func_02053dd0(t, leader->mUnk_2f8);
    UnkStruct_0201f3d0 request = g->vfunc_50(&v, 0);
    request.mPartyIndex = partyIndex;
    request.mPokemonCount = entryCount;
    request.mUnk_14 = mgr->mUnk_458;
    request.mUnk_1c = mgr->mUnk_45c;
    request.mUnk_18 = mgr->mUnk_460;
    request.mUnk_20 = mgr->mUnk_464;
    if (mgr->mUnk_468 == -1) {
        if (leader->vfunc_10() == 1) {
            request.mUnk_24 = 0;
        }
        if (leader->vfunc_10() == 2) {
            request.mUnk_24 = 1;
        }
    } else {
        request.mUnk_24 = mgr->mUnk_468;
    }
    if (c != 0) {
        request.mUnk_02 = c;
    }
    if (d == -1) {
        d = 0x91003;
    }
    request.mUnk_20 = d;
    if ((mgr->mCaptureFlags & 1) != 0) {
        request.mUnk_26 = 1;
    }
    if ((mgr->mCaptureFlags & 2) != 0) {
        request.mUnk_27 = 1;
    }
    if ((mgr->mCaptureFlags & 4) != 0) {
        request.mUnk_28 = 1;
    }
    if ((mgr->mCaptureFlags & 8) != 0) {
        request.mUnk_2a = 1;
    }
    if ((mgr->mCaptureFlags & 16) != 0) {
        request.mUnk_2c = 1;
    }
    if ((mgr->mCaptureFlags & 128) != 0) {
        request.mUnk_29 = 1;
    }
    if ((mgr->mCaptureFlags & 32) != 0) {
        request.mUnk_2d = 0;
        request.mUnk_2e = 0;
    }
    for (i = 0; i < entryCount; i++) {
        s32 entry = mgr->mPokemonEntries[i];
        if ((entry & 0xff000000) == 0) {
            Unk02003260A *character = FindCharacter(gCharacterMgr, entry);
            request.mPokemon.mUnk_00[i].mUnk_00 = character->vfunc_10();
            request.mPokemon.mUnk_00[i].mUnk_09 = 1;
            SetCharacterHandle(&request.mPokemon.mUnk_00[i].mUnk_0c, character);
            request.mPokemon.mUnk_00[i].mUnk_04 = character->vfunc_138();
            request.mPokemon.mUnk_00[i].mUnk_08 = (character->mUnk_418 & 0x1000000) != 0 ? 1 : 0;
        } else {
            request.mPokemon.mUnk_00[i].mUnk_00 = entry & 0xffffff;
            request.mPokemon.mUnk_00[i].mUnk_09 = 0;
            SetCharacterHandle(&request.mPokemon.mUnk_00[i].mUnk_0c, NULL);
            request.mPokemon.mUnk_00[i].mUnk_04 = 0x3244;
            request.mPokemon.mUnk_00[i].mUnk_08 = 0;
        }
    }
    data_020f18c8->vfunc_53(&request);
    AddPokemonEntryOrReset(mgr, -1);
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

void ExecScriptMgrThread(ScriptThread *thread) {
    ExecScriptThreadWrapper(thread);
}

void SetThreadOwnerAndExec(ScriptThread *thread, Unk02003260A *owner) {
    SetCharacterHandle(&thread->mOwner, owner);
    ExecScriptThreadWrapper(thread);
}

BOOL IsThreadAtScriptStart(ScriptThread *thread) {
    if (thread->mPc == thread->mCode && thread->mWaitTimer == 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsThreadAtScriptEnd(ScriptThread *thread) {
    if ((u32) thread->mPc >= (u32) thread->mCode + thread->mCodeSize - 1) {
        return TRUE;
    }
    return FALSE;
}

void JumpThreadToScript(ScriptThread *thread, s32 scriptId) {
    SetThreadScript(thread->mScriptMgr, thread, scriptId);
}

static inline BOOL IsScriptFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

ScriptMgr *InitScriptMgr(ScriptMgr *a, s32 b, s32 c) {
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
    a->mScriptData = NULL;
    a->mScripts = NULL;
    a->mParamData = NULL;
    a->mParams = NULL;
    a->mScriptCount = 0;
    a->mUnk_2c = 0;
    gScriptMgr = a;
    ClearMapPoints(a);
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
                r4 = gScriptFileNames[v].mScriptName;
                r6 = gScriptFileNames[v].mParamName;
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
            if (IsScriptFileOpen(&f) != 0) {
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
    a->mFirst = NULL;
    a->mLast = NULL;
    a->mCount = 0;
    a->mFreeThreads.mFirst = NULL;
    a->mFreeThreads.mLast = NULL;
    a->mFreeThreads.mCount = 0;
    m = 1;
    for (i = 0; i < b; i++) {
        e = new ScriptThread(a, m++);
        AppendListNode(a, &a->mFreeThreads, (ListNode *) e);
    }
    for (j = 0; j < 8; j++) {
        a->mPokemonEntries[j] = -1;
    }
    a->mCaptureFlags = 0;
    a->mUnk_458 = 0;
    a->mUnk_45c = 0;
    a->mUnk_460 = 0;
    a->mUnk_464 = 0;
    a->mUnk_468 = -1;
    return a;
}

ScriptMgr *ReleaseScriptMgr(ScriptMgr *mgr) {
    ScriptThread *thread;
    if (mgr->mParamData != NULL) {
        FreeBlock(mgr->mParamData);
    }
    if (mgr->mScriptData != NULL) {
        FreeBlock(mgr->mScriptData);
    }
    while (mgr->mFirst != NULL) {
        thread = (ScriptThread *) RemoveLastListNode(mgr, mgr);
        if (thread != NULL) {
            thread->mMapFgm.MapFgmHandle::~MapFgmHandle();
            ::operator delete(thread);
        }
    }
    while (mgr->mFreeThreads.mFirst != NULL) {
        thread = (ScriptThread *) RemoveLastListNode(mgr, &mgr->mFreeThreads);
        if (thread != NULL) {
            thread->mMapFgm.MapFgmHandle::~MapFgmHandle();
            ::operator delete(thread);
        }
    }
    gScriptMgr = NULL;
    return mgr;
}

void ExecScriptThreads(ScriptMgr *mgr) {
    ScriptThread *thread = (ScriptThread *) mgr->mFirst;
    s32 i;
    for (i = 0; i < mgr->mCount; i++) {
        if (thread->mRunByMgr == TRUE) {
            ExecScriptMgrThread(thread);
        }
        if (IsThreadAtScriptEnd(thread) != 0) {
            ScriptThread *finished = thread;
            thread = thread->mNext;
            StopScriptThread(mgr, (ListNode *) finished);
        } else {
            thread = thread->mNext;
        }
    }
}

void ExecNewScriptThreads(ScriptMgr *mgr) {
    ScriptThread *thread = (ScriptThread *) mgr->mFirst;
    s32 i;
    for (i = 0; i < mgr->mCount; i++) {
        if (thread->mRunByMgr == TRUE) {
            if (IsThreadAtScriptStart(thread) != 0) {
                ExecScriptMgrThread(thread);
            }
        }
        if (IsThreadAtScriptEnd(thread) != 0) {
            ScriptThread *finished = thread;
            thread = thread->mNext;
            StopScriptThread(mgr, (ListNode *) finished);
        } else {
            thread = thread->mNext;
        }
    }
}

s32 StartPartyScriptThread(ScriptMgr *mgr, s32 scriptId, s32 partyIndex, Unk02003260A *owner) {
    ScriptThread *thread = (ScriptThread *) RemoveLastListNode(mgr, &mgr->mFreeThreads);
    if (thread != NULL) {
        thread->mPartyIndex = partyIndex;
        SetCharacterHandle(&thread->mOwner, owner);
        thread->mRunByMgr = TRUE;
        SetThreadScript(mgr, thread, scriptId);
        AppendListNode(mgr, mgr, (ListNode *) thread);
    } else {
        OS_Terminate();
    }
    return thread->mThreadNo;
}
