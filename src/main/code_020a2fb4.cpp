#include "main/code_020a2fb4.h"
#include "main/code_0206be10.h"
#include "main/code_020d93b4.h"
#include "main/code_020a410c.h"
#include "main/code_020a5584.h"
#include "main/code_020148d4.h"
#include "main/code_02040018.h"
#include "main/code_020147d4.h"
#include "main/code_0209af3c.h"
#include "main/code_02007bc4.h"
#include "code_020c1750.h"
#include "main/code_02001afc.h"
#include "main/code_02002708.h"
#include "main/code_020029a8.h"
#include "main/code_02002e00.h"
#include "main/code_02002e90.h"
#include "main/code_02047210.h"
#include "main/code_02056854.h"
#include "main/code_020b132c.h"
#include "code_020c80ec.h"
#include "main/code_0200568c.h"

static const s32 data_020df228[10] = {
    0x0, 0x77, 0x78, 0x79, 0x148, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f,
};

s32 ScriptThread::func_020a3b44(s32) {
    s32 a = mStack[mStackTop--];
    s32 b = mStack[mStackTop--];
    u32 c = mStack[mStackTop--];
    s32 d = mStack[mStackTop--];
    if (c >= 10) {
        OS_Terminate();
        c = 1;
    }
    s32 e = data_020df228[c];
    Unk02003260A *u = FindCharacter(gCharacterMgr, d);
    if (u != 0) {
        Map *q = u->mUnk_2f8;
        if (q != 0) {
            Unk020519ccH *f = &q->mUnk_19b0;
            if (c != 0) {
                if (b != -1) {
                    Vec3 w = GetMapPointPosition(gScriptMgr, b);
                    Unk0206a318C g1;
                    SetEffectHandle(&g1, SpawnEffect(f, e, (Pokemon *) u, 0, 0, &w, (u16) a, 0, 0, 6));
                } else {
                    Vec3 m = *u->vfunc_130();
                    Vec3 n = u->vfunc_124();
                    Unk0206a318C g2;
                    SetEffectHandle(&g2, SpawnEffect(f, e, (Pokemon *) u, &m, 0, &n, (u16) a, 0, 0, 6));
                }
            } else {
                StopAllEffectsByOwner(f, (s32) u);
            }
        }
    }
    return 3;
}

s32 ScriptThread::func_020a3b40(s32) {
    return 3;
}

s32 ScriptThread::func_020a3adc(s32) {
    s32 n = mStack[mStackTop--];
    Unk02003260A *u = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (u != 0) {
        Vec3 v = GetMapPointPosition(gScriptMgr, n);
        u->vfunc_128(&v);
    }
    return 3;
}

s32 ScriptThread::func_020a3a90(s32) {
    s32 n = mStack[mStackTop--];
    Unk02003260A *u = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (u != 0) {
        u->vfunc_134(GetEighthTurnHeading(n));
    }
    return 3;
}

s32 ScriptThread::func_020a3a50(s32) {
    Unk02003260A *u = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (u != 0) {
        s32 v = u->vfunc_138();
        mStackTop = mStackTop + 1;
        mStack[mStackTop] = v;
    }
    return 3;
}

s32 ScriptThread::ScriptDisableCharacterCollisionFlag(s32) {
    Unk02003260A *u = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (u != 0) {
        u->mUnk_2bf = u->mUnk_2bf & ~COLLISION_FLAG_ENABLED;
    }
    return 3;
}

s32 ScriptThread::ScriptEnableCharacterCollisionFlag(s32) {
    Unk02003260A *u = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (u != 0) {
        u->mUnk_2bf = u->mUnk_2bf | COLLISION_FLAG_ENABLED;
    }
    return 3;
}

s32 ScriptThread::ScriptGetCharacterCollisionFlag(s32) {
    Unk02003260A *u = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (u != 0) {
        s32 v = (u->mUnk_2bf & COLLISION_FLAG_ENABLED) ? 1 : 0;
        mStackTop = mStackTop + 1;
        mStack[mStackTop] = v;
    } else {
        mStackTop = mStackTop + 1;
        mStack[mStackTop] = 0;
    }
    return 3;
}

s32 ScriptThread::func_020a3954(s32) {
    Unk02003260A *u = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (u != 0) {
        u->mUnk_2fc.mDisabled = 1;
    }
    return 3;
}

s32 ScriptThread::func_020a3920(s32) {
    Unk02003260A *u = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (u != 0) {
        u->mUnk_2fc.mDisabled = 0;
    }
    return 3;
}

s32 ScriptThread::func_020a3884(s32) {
    s32 n = mStack[mStackTop--];
    s32 y = mStack[mStackTop--];
    Unk02003260A *u = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    Unk02003260A *v = FindCharacter(gCharacterMgr, y);
    if (u != 0 && v != 0) {
        Vec3 a = *u->vfunc_130();
        Vec3 b = *v->vfunc_130();
        if (VEC_Distance(&a, &b) >> 9 <= n) {
            return 3;
        } else {
            return 1;
        }
    } else {
        return 3;
    }
}

s32 ScriptThread::func_020a37e8(s32) {
    s32 n = mStack[mStackTop--];
    s32 y = mStack[mStackTop--];
    Unk02003260A *u = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    Unk02003260A *v = FindCharacter(gCharacterMgr, y);
    if (u != 0 && v != 0) {
        Vec3 a = *u->vfunc_130();
        Vec3 b = *v->vfunc_130();
        if (VEC_Distance(&a, &b) >> 9 >= n) {
            return 3;
        } else {
            return 1;
        }
    } else {
        return 3;
    }
}

s32 ScriptThread::func_020a375c(s32) {
    s32 x = mStack[mStackTop--];
    Unk02003260A *u = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (u != 0) {
        Map *q = u->mUnk_2f8;
        if (q != 0) {
            MapRecord *r = q->GetMapRecord(x);
            Vec3 w = func_02050244(q, r);
            s32 k = func_020501e4(q, r);
            u->vfunc_128(&w);
            u->vfunc_134(k);
        }
    }
    return 3;
}

s32 ScriptThread::func_020a3710(s32) {
    s32 v = FindOrAddCharacterHandle(gCharacterMgr, GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0));
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = v;
    return 3;
}

s32 ScriptThread::func_020a36e0(s32) {
    s32 v = FindKind2Character(gCharacterMgr, mStack[mStackTop--]);
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = v;
    return 3;
}

s32 ScriptThread::func_020a36b0(s32) {
    s32 v = func_02003128(gCharacterMgr, mStack[mStackTop--]);
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = v;
    return 3;
}

s32 ScriptThread::func_020a3680(s32) {
    s32 v = FindYakumono(gCharacterMgr, mStack[mStackTop--]);
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = v;
    return 3;
}

s32 ScriptThread::func_020a3600(s32) {
    s32 x = mStack[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (o != 0) {
        Vec3 v = GetMapPointPosition(gScriptMgr, x);
        SetWalkControl(gCharacterMgr, o, &v);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::func_020a3580(s32) {
    s32 x = mStack[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (o != 0) {
        Vec3 v = GetMapPointPosition(gScriptMgr, x);
        SetWalkControl(gCharacterMgr, o, &v);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::func_020a353c(s32) {
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (o != 0) {
        func_02002e00(gCharacterMgr, o);
    }
    return 3;
}

s32 ScriptThread::func_020a34cc(s32) {
    s32 x = mStack[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (o != 0) {
        CharacterMgr *t = gCharacterMgr;
        SetTurnControl(t, o, GetEighthTurnHeading(x), 0x6488);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::func_020a344c(s32) {
    s32 x = mStack[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *t = gCharacterMgr;
    Unk02003260A *u = FindCharacter(t, FindKind2Character(t, x));
    if (o != 0 && u != 0) {
        SetTurnToCharacterControl(gCharacterMgr, o, u, 0x6488);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::func_020a3448(s32) {
    return 3;
}

s32 ScriptThread::func_020a33c8(s32) {
    s32 x = mStack[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *t = gCharacterMgr;
    Unk02003260A *u = FindCharacter(t, FindKind2Character(t, x));
    if (o != 0 && u != 0) {
        SetKeepTurnedControl(gCharacterMgr, o, u, 0x6488);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::func_020a33c4(s32) {
    return 3;
}

// While disabled, plain anim and heading changes do not show on the player's character.
s32 ScriptThread::ScriptEnablePlayerAnimUpdates(s32) {
    GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->vfunc_bc(1);
    return 3;
}

s32 ScriptThread::ScriptDisablePlayerAnimUpdates(s32) {
    GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->vfunc_bc(0);
    return 3;
}

s32 ScriptThread::func_020a32f0(s32) {
    s32 x = mStack[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (o != 0) {
        o->vfunc_134(GetEighthTurnHeading(x));
    }
    return 3;
}

s32 ScriptThread::func_020a3224(s32) {
    s32 x = mStack[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *t = gCharacterMgr;
    Unk02003260A *u = FindCharacter(t, FindKind2Character(t, x));
    if (o != 0 && u != 0) {
        Vec3 *q = o->vfunc_130();
        Vec3 a;
        a.x = q->x;
        a.y = q->y;
        a.z = q->z;
        q = u->vfunc_130();
        Vec3 b;
        b.x = q->x;
        b.y = q->y;
        b.z = q->z;
        SubtractFromVec(&b, &a);
        NormalizeVec(&b);
        o->vfunc_134(FX_Atan2(-b.x, -b.z));
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::func_020a3220(s32) {
    return 3;
}

s32 ScriptThread::func_020a321c(s32) {
    return 3;
}

s32 ScriptThread::func_020a30e8(s32) {
    s32 x = mStack[mStackTop--];
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (o != 0) {
        s32 a = GetEighthTurnHeading(x);
        Vec3 v;
        __clear(&v, 12);
        s32 c;
        if (a >= 0) {
            c = gSinCosTable[(((a << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            c = -gSinCosTable[(((-a << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        v.x = -c;
        if (a < 0) {
            a = -a;
        }
        v.z = -gSinCosTable[(((a << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
        Vec3 w = *o->vfunc_130();
        w.x = w.x + (s32) (((s64) v.x * 0x2000 + 0x800) >> 12);
        w.z = w.z + (s32) (((s64) v.z * 0x2000 + 0x800) >> 12);
        SetWalkControl(gCharacterMgr, o, &w);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 ScriptThread::func_020a2fb4(s32) {
    Unk02003260A *o = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (o != 0) {
        s32 a = o->vfunc_138() + 0x3244;
        Vec3 v;
        __clear(&v, 12);
        s32 c;
        if (a >= 0) {
            c = gSinCosTable[(((a << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            c = -gSinCosTable[(((-a << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        v.x = -c;
        if (a < 0) {
            a = -a;
        }
        v.z = -gSinCosTable[(((a << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
        Vec3 w = *o->vfunc_130();
        w.x = w.x + (s32) (((s64) v.x * 0x2000 + 0x800) >> 12);
        w.z = w.z + (s32) (((s64) v.z * 0x2000 + 0x800) >> 12);
        SetWalkControl(gCharacterMgr, o, &w);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}
