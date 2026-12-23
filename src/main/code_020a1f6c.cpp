#include "main/code_020a1f6c.h"
#include "main/code_0201f150.h"
#include "main/code_020148d4.h"
#include "main/code_020346f0.h"
#include "main/code_0201c21c.h"
#include "main/code_02003260.h"
#include "main/code_02053f40.h"
#include "main/code_0209b054.h"
#include "main/code_02047210.h"
#include "main/code_02065784.h"
#include "main/code_0201f8d4.h"
#include "main/code_0206fd84.h"
#include "main/code_02002e00.h"
#include "main/code_02002e90.h"
#include "main/code_0200405c.h"
#include "main/code_020d93b4.h"
#include "types.h"
#include "main/code_0209b0fc.h"
#include "main/code_02040018.h"
#include "main/code_020147d4.h"
#include "main/code_0209af3c.h"
#include "main/code_02007bc4.h"
#include "main/code_02001afc.h"
#include "main/code_02002708.h"
#include "main/code_020029a8.h"

#pragma thumb on

s32 ScriptThread::func_020a2fb0(s32) {
    return 3;
}

s32 ScriptThread::func_020a2fac(s32) {
    return 3;
}

s32 ScriptThread::func_020a2f00(s32) {
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    s32 x = mUnk_34[mStackTop--];
    if (o != 0) {
        switch (x) {
            case 1:
                mUnk_34[++mStackTop] = o->vfunc_10();
                break;
            case 2: {
                s32 v = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mUnk_9ee;
                mUnk_34[++mStackTop] = v;
                break;
            }
            default:
                mUnk_34[++mStackTop] = 0;
                break;
        }
    }
    return 3;
}

s32 ScriptThread::func_020a2eb8(s32) {
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (o != 0) {
        if (o->vfunc_b0() == 0) {
            return 1;
        }
    }
    return 3;
}

s32 ScriptThread::func_020a2dfc(s32) {
    s32 i;
    s32 n;
    s32 r;
    s32 x = mUnk_34[mStackTop--];
    n = gGameData->mParties[mPartyIndex].mMemberCount;
    i = 0;
    r = -1;
    for (; i < n; i++) {
        Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
        if (o != 0 && o->vfunc_08() == 2 && o->vfunc_10() == x) {
            RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], o);
            r = FindOrAddCharacterHandle(gCharacterMgr, o);
            break;
        }
    }
    mUnk_34[++mStackTop] = r;
    return 3;
}

s32 ScriptThread::func_020a2d88(s32) {
    s32 x = mUnk_34[mStackTop--];
    s32 y = mUnk_34[mStackTop--];
    Vec3 v = GetMapPointPosition(gScriptMgr, x);
    s32 r = func_0200305c(gCharacterMgr, y, &v);
    CharacterMgr *g = gCharacterMgr;
    func_02002e00(g, FindCharacter(g, r));
    mUnk_34[++mStackTop] = r;
    return 3;
}

s32 ScriptThread::func_020a2d4c(s32) {
    Unk02003260A *q = FindCharacter(gCharacterMgr, func_02003128(gCharacterMgr, mUnk_34[mStackTop--]));
    if (q != 0 && q != 0) {
        q->vfunc_04();
    }
    return 3;
}

s32 ScriptThread::func_020a2c84(s32) {
    s32 i;
    s32 r;
    s32 n;
    s32 x = mUnk_34[mStackTop--];
    i = 0;
    r = -1;
    n = gGameData->mParties[mPartyIndex].mMemberCount;
    for (; i < n; i++) {
        Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
        if (o != 0 && o->vfunc_08() == 4 && o->vfunc_10() == x) {
            RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], o);
            func_02002e00(gCharacterMgr, o);
            r = FindOrAddCharacterHandle(gCharacterMgr, o);
            break;
        }
    }
    mUnk_34[++mStackTop] = r;
    return 3;
}

s32 ScriptThread::func_020a2c38(s32) {
    s32 x = mUnk_34[mStackTop--];
    s32 r = FindYakumono(gCharacterMgr, mUnk_34[mStackTop--]);
    if (r != -1) {
        Unk02003260A *q = FindCharacter(gCharacterMgr, r);
        if (q != 0) {
            q->vfunc_c0(x);
        }
    }
    return 3;
}

s32 ScriptThread::func_020a2c00(s32) {
    s32 r = FindYakumono(gCharacterMgr, mUnk_34[mStackTop--]);
    s32 f = 0;
    if (r != -1) {
        f = 1;
    }
    mUnk_34[++mStackTop] = f;
    return 3;
}

s32 ScriptThread::func_020a2b8c(s32) {
    s32 x = mUnk_34[mStackTop--];
    s32 y = mUnk_34[mStackTop--];
    Vec3 v = GetMapPointPosition(gScriptMgr, x);
    s32 r = func_02002fa4(gCharacterMgr, y, &v);
    CharacterMgr *g = gCharacterMgr;
    func_02002e00(g, FindCharacter(g, r));
    mUnk_34[++mStackTop] = r;
    return 3;
}

s32 ScriptThread::func_020a2b68(s32) {
    FadeInMainScreen(data_020f18c8, mUnk_34[mStackTop--]);
    return 3;
}

s32 ScriptThread::func_020a2b3c(s32) {
    FadeInMainScreen(data_020f18c8, GetScriptParam(mScriptMgr, mUnk_34[mStackTop--]));
    return 3;
}

s32 ScriptThread::func_020a2b1c(s32) {
    return IsMainScreenFadeDone(data_020f18c8) ? 3 : 1;
}

s32 ScriptThread::func_020a2af8(s32) {
    StartMainFadeToBlack(data_020f18c8, mUnk_34[mStackTop--]);
    return 3;
}

s32 ScriptThread::func_020a2acc(s32) {
    StartMainFadeToBlack(data_020f18c8, GetScriptParam(mScriptMgr, mUnk_34[mStackTop--]));
    return 3;
}

s32 ScriptThread::func_020a2aa8(s32) {
    StartMainScreenFadeToWhite(data_020f18c8, mUnk_34[mStackTop--]);
    return 3;
}

s32 ScriptThread::func_020a2a7c(s32) {
    StartMainScreenFadeToWhite(data_020f18c8, GetScriptParam(mScriptMgr, mUnk_34[mStackTop--]));
    return 3;
}

s32 ScriptThread::func_020a2a3c(s32) {
    s32 x = mUnk_34[mStackTop--];
    s32 y = mUnk_34[mStackTop--];
    data_020f18c8->vfunc_16(mPartyIndex, y, x, 0);
    return 3;
}

s32 ScriptThread::func_020a2a04(s32) {
    s32 x = mUnk_34[mStackTop--];
    s32 y = mUnk_34[mStackTop--];
    data_020f18c8->vfunc_18(mPartyIndex, y, x);
    return 3;
}

s32 ScriptThread::func_020a29b0(s32) {
    s32 x = mUnk_34[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    Map *r = o->mUnk_2f8;
    if (r != 0) {
        StartShakePattern(&r->mUnk_1948, x);
    }
    return 3;
}

s32 ScriptThread::func_020a2964(s32) {
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    Map *r = o->mUnk_2f8;
    if (r != 0) {
        StartShakePattern(&r->mUnk_1948, 0);
    }
    return 3;
}

s32 ScriptThread::func_020a28fc(s32) {
    s32 f = 0;
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], f);
    Map *r = o->mUnk_2f8;
    if (r != 0) {
        ScreenShake *t = &r->mUnk_1948;
        if (t->mRandomShakeEnabled != 0 || t->mPatternId != 0) {
            f = 1;
        }
    }
    mUnk_34[++mStackTop] = f;
    return 3;
}

s32 ScriptThread::func_020a28e4(s32) {
    func_02047960(gMapMgr);
    return 3;
}

s32 ScriptThread::func_020a28ac(s32) {
    s32 x = mUnk_34[mStackTop--];
    UnkStruct_02053f40 *r = data_020f18c8->vfunc_94(mPartyIndex);
    r->func_02053b28(x);
    return 3;
}

s32 ScriptThread::func_020a2848(s32) {
    s32 x = mUnk_34[mStackTop--];
    s32 y = mUnk_34[mStackTop--];
    CharacterMgr *g = gCharacterMgr;
    Unk02003260A *q = FindCharacter(g, FindKind2Character(g, y));
    UnkStruct_02053f40 *r = data_020f18c8->vfunc_94(mPartyIndex);
    if (q != 0 && r != 0) {
        r->func_02053a20(q, x);
    }
    return 3;
}

s32 ScriptThread::func_020a2844(s32) {
    return 3;
}

s32 ScriptThread::func_020a27e0(s32) {
    s32 x = mUnk_34[mStackTop--];
    Vec3 t = GetMapPointPosition(gScriptMgr, mUnk_34[mStackTop--]);
    Vec3 v = t;
    data_020f18c8->vfunc_94(mPartyIndex)->func_02053adc(&v, x);
    return 3;
}

s32 ScriptThread::func_020a2764(s32) {
    s32 x = mUnk_34[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (o != 0) {
        Vec3 v = *o->vfunc_130();
        data_020f18c8->vfunc_94(mPartyIndex)->func_02053adc(&v, x);
    }
    return 3;
}

s32 ScriptThread::func_020a26e8(s32) {
    s32 x = mUnk_34[mStackTop--];
    s32 y = mUnk_34[mStackTop--];
    CharacterMgr *g = gCharacterMgr;
    Unk02003260A *q = FindCharacter(g, FindKind2Character(g, y));
    if (q != 0) {
        Vec3 v = *q->vfunc_130();
        data_020f18c8->vfunc_94(mPartyIndex)->func_02053adc(&v, x);
    }
    return 3;
}

s32 ScriptThread::func_020a26e4(s32) {
    return 3;
}

s32 ScriptThread::func_020a26a8(s32) {
    UnkStruct_02053f40 *r = data_020f18c8->vfunc_94(mPartyIndex);
    if (r->mUnk_8c != r->mUnk_90) {
        return 1;
    }
    return 3;
}

s32 ScriptThread::func_020a267c(s32) {
    data_020f18c8->vfunc_84(mUnk_34[mStackTop--], 0);
    return 3;
}

s32 ScriptThread::func_020a2650(s32) {
    data_020f18c8->vfunc_83(mUnk_34[mStackTop--], 0);
    return 3;
}

s32 ScriptThread::func_020a2624(s32) {
    data_020f18c8->vfunc_85(mUnk_34[mStackTop--]);
    return 3;
}

s32 ScriptThread::func_020a25f4(s32) {
    u32 x = mUnk_34[mStackTop--];
    u32 y = mUnk_34[mStackTop--];
    SetVariable(gMissionState, y, x);
    return 3;
}

s32 ScriptThread::func_020a25c4(s32) {
    s32 r = GetVariable(gMissionState, mUnk_34[mStackTop--]);
    mUnk_34[++mStackTop] = r;
    return 3;
}

s32 ScriptThread::func_020a24c4(s32) {
    s32 x = mUnk_34[mStackTop--];
    s32 y = mUnk_34[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *g = gCharacterMgr;
    Unk02003260A *q = FindCharacter(g, FindKind2Character(g, x));
    CharacterMgr *h = gCharacterMgr;
    Unk02003260A *r = FindCharacter(h, FindKind2Character(h, y));
    if (o != 0 && q != 0 && r != 0) {
        Vec3 v = *o->vfunc_130();
        Vec3 w = *o->vfunc_130();
        v.x = v.x - 0x4000;
        v.z = v.z + 0x10000;
        w.x = w.x + 0x2000;
        w.z = w.z + 0x10000;
        q->vfunc_128(&v);
        r->vfunc_128(&w);
    }
    return 3;
}

s32 ScriptThread::func_020a23ac(s32) {
    s32 x = mUnk_34[mStackTop--];
    s32 y = mUnk_34[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *g = gCharacterMgr;
    Unk02003260A *q = FindCharacter(g, FindKind2Character(g, x));
    CharacterMgr *h = gCharacterMgr;
    Unk02003260A *r = FindCharacter(h, FindKind2Character(h, y));
    if (o != 0 && q != 0 && r != 0) {
        Vec3 v = *o->vfunc_130();
        Vec3 w = *o->vfunc_130();
        v.x = v.x - 0x4000;
        v.z = v.z + 0x6000;
        w.x = w.x + 0x2000;
        w.z = w.z + 0x6000;
        v.y = 0;
        w.y = 0;
        SetWalkControl(gCharacterMgr, q, &v);
        SetWalkControl(gCharacterMgr, r, &w);
        q->mUnk_418 = q->mUnk_418 | 2;
        r->mUnk_418 = r->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::func_020a2310(s32) {
    s32 x = mUnk_34[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *g = gCharacterMgr;
    Unk02003260A *q = FindCharacter(g, FindKind2Character(g, x));
    if (o != 0 && q != 0) {
        Vec3 v = *o->vfunc_130();
        v.z = v.z + 0x10000;
        q->vfunc_128(&v);
    }
    return 3;
}

s32 ScriptThread::func_020a2268(s32) {
    s32 x = mUnk_34[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *g = gCharacterMgr;
    Unk02003260A *q = FindCharacter(g, FindKind2Character(g, x));
    if (o != 0 && q != 0) {
        Vec3 v = *o->vfunc_130();
        v.z = v.z + 0x6000;
        v.y = 0;
        SetWalkControl(gCharacterMgr, q, &v);
        q->mUnk_418 = q->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::func_020a21c8(s32) {
    s32 x = mUnk_34[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *g = gCharacterMgr;
    Unk02003260A *q = FindCharacter(g, FindKind2Character(g, x));
    if (o != 0 && q != 0) {
        Vec3 v = *o->vfunc_130();
        v.x = v.x + 0x2000;
        v.z = v.z - 0x2000;
        q->vfunc_128(&v);
    }
    return 3;
}

s32 ScriptThread::func_020a212c(s32) {
    s32 x = mUnk_34[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *g = gCharacterMgr;
    Unk02003260A *q = FindCharacter(g, FindKind2Character(g, x));
    if (o != 0 && q != 0) {
        Vec3 v = *o->vfunc_130();
        v.x = v.x - 0x10000;
        q->vfunc_128(&v);
    }
    return 3;
}

s32 ScriptThread::func_020a2084(s32) {
    s32 x = mUnk_34[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *g = gCharacterMgr;
    Unk02003260A *q = FindCharacter(g, FindKind2Character(g, x));
    if (o != 0 && q != 0) {
        Vec3 v = *o->vfunc_130();
        v.x = v.x - 0x6000;
        v.y = 0;
        SetWalkControl(gCharacterMgr, q, &v);
        q->mUnk_418 = q->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::func_020a2064(s32) {
    func_0201f158(data_020f18c8, data_020f18d4);
    return 3;
}

s32 ScriptThread::func_020a200c(s32) {
    s32 x = mUnk_34[mStackTop--];
    Unk02003260A *q = FindCharacter(gCharacterMgr, FindKind2Character(gCharacterMgr, x));
    AddPlayerCharacter(&gGameData->mParties[mPartyIndex], q, -1);
    return 3;
}

s32 ScriptThread::func_020a1f6c(s32) {
    s32 x = mUnk_34[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    Vec3 v = *o->vfunc_130();
    Unk02003260A *q = FindCharacter(gCharacterMgr, SpawnKind2Character(gCharacterMgr, x, &v));
    q->vfunc_134(0);
    AddPlayerCharacter(&gGameData->mParties[mPartyIndex], q, -1);
    return 3;
}
