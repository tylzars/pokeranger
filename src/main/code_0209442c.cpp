#include "main/code_0209442c.h"
#include "main/code_02044fa8.h"
#include "main/code_02044ac8.h"
#include "main/code_020456cc.h"
#include "main/code_02047210.h"
#include "main/code_02006dbc.h"
#include "main/code_02090d04.h"
#include "main/code_02091280.h"
#include "main/code_0200568c.h"
#include "main/code_0209b0fc.h"
#include "main/code_02095958.h"
#include "main/code_020951d8.h"
#include "main/code_02040018.h"
#include "main/code_02002398.h"
#include "main/code_02007bc4.h"
#include "main/code_0200a0d8.h"
#include "main/code_0205b6a0.h"
#include "main/code_0205a898.h"
#include "main/code_02092d04.h"
#include "main/code_020058f0.h"
#include "main/code_02090a0c.h"
#include "main/code_02006fb8.h"
#include "main/code_02006fc8.h"
#include "main/code_02005450.h"
#include "main/code_020054e0.h"
#include "main/code_020b7ac8.h"
#include "main/code_02006e80.h"
#include "main/code_020075cc.h"
#include "main/code_02045bc0.h"
#include "main/code_0209215c.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b132c.h"
#include "main/code_020935ec.h"
#include "main/code_020346f0.h"
#include "main/code_02044bd4.h"
#include "main/code_02090c28.h"
#include "main/code_0206fd84.h"
#include "main/code_02059db8.h"
#include "main/code_020588cc.h"

#pragma thumb off

inline MapFgmHandle::MapFgmHandle() {
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 127;
}

inline MapFgmHandle::~MapFgmHandle() {
    func_020588cc(this);
}

static char data_020eb95c[] = "standObjDesc";
static char data_020eb938[] = "pushObjDesc";
static char data_020eb92c[] = "cut2ObjDesc";
static char data_020eb950[] = "pukaObjDesc";
static char data_020eb96c[] = "shakeObjDesc";
static char data_020eb914[] = "boroObjDesc";
static char data_020eb97c[] = "aliveObjDesc";
static char data_020eb920[] = "cut1ObjDesc";
static char data_020eb9bc[] = "actionObjDesc";
static char data_020eb98c[] = "breakObjDesc";
static char data_020eba0c[] = "attack1ObjDesc";
static char data_020eb99c[] = "hoverObjDesc";
static char data_020eb9ac[] = "sleepObjDesc";
static char data_020eb9cc[] = "dislikeObjDesc";
static char data_020eb9dc[] = "action2ObjDesc";
static char data_020eb9ec[] = "action3ObjDesc";
static char data_020eb9fc[] = "abilityObjDesc";
char *data_020eba74[8] = {data_020eb95c,          "stand_abilityObjDesc", data_020eb9fc, data_020eb9fc,
                          "ability_standObjDesc", "stand_hoverObjDesc",   data_020eb99c, "hover_standObjDesc"};
static const Unk020054e0B data_020de4b0[19] = {
    {0, data_020eb95c},  {1, data_020eb96c},  {2, data_020eb920},  {3, data_020eb92c},  {4, data_020eb97c},
    {5, data_020eb938},  {6, data_020eb98c},  {7, data_020eb9bc},  {8, data_020eb9bc},  {9, data_020eb99c},
    {10, data_020eba0c}, {11, data_020eb914}, {12, data_020eb950}, {13, data_020eb9ac}, {14, data_020eb9cc},
    {15, data_020eb9dc}, {16, data_020eb9dc}, {17, data_020eb9ec}, {18, data_020eb9ec},
};

Unk020935ecB *func_02095104(void *a, s32 b) {
    if (a != 0 && ((Unk02040018E *) a)->mUnk_19e4 != 0) {
        return (Unk020935ecB *) func_02058e9c(((Unk02040018E *) a)->mUnk_19e4, b);
    }
    return 0;
}

s32 func_020950cc(Unk02040018E *a, s32 b) {
    if (b != -1 && a->mUnk_19e4 != 0) {
        return func_02058e4c(a->mUnk_19e4, b);
    }
    return 0;
}

inline Shadow::Shadow(s32 a) {
    InitShadow(this, a);
}

inline Unk02092d04B::Unk02092d04B() {
    func_0209587c(this);
}

static inline int func_02094888_inline(const Yakumono *a) {
    int r = 0;
    Unk02092d04I *p = a->mUnk_494;
    if (p != 0) {
        if (p->mUnk_1b != 0) {
            r = 1;
        }
    }
    return r;
}

enum Unk02094888A { Unk02094888A_0 };

static inline Unk02092d04I *func_02094888_inline2(YakumonoCsv *a, Unk02094888A b) {
    return a->mYakumonoList[b].mUnk_00;
}

static inline Unk020f4734B *func_02094888_inline3(YakumonoCsv *a, Unk02094888A b) {
    return &a->mYakumono[b];
}

Yakumono::Yakumono(Unk02040018R *b, Unk02040018E *c)
    : Character(c), mUnk_480(0), mUnk_484(0), mUnk_488(0), mUnk_49c(0), mUnk_4f1(0), mUnk_4f2(0), mUnk_4f3(0),
      mUnk_4f4(0), mUnk_4f8(0), mUnk_500(0), mUnk_504(0), mUnk_508(0), mUnk_50c(1), mUnk_518(0), mUnk_51c(0),
      mUnk_5b8(0), mUnk_5bc(0), mUnk_5c0(0), mUnk_5d0(0), mUnk_644(0), mUnk_69c(0) {
    mUnk_48c = b->mUnk_00;
    mUnk_514 = b->mUnk_10;
    mUnk_516 = b->mUnk_12;
    for (int i = 0; i < 3; i++) {
        mUnk_5c4[i] = 0;
    }
    if (c != 0) {
        Yakumono **h = (Yakumono **) &c->mUnk_19a0;
        mUnk_488 = *h;
        if (mUnk_488 != 0) {
            mUnk_488->mUnk_484 = this;
        }
        mUnk_484 = 0;
        mUnk_480 = h;
        *h = this;
    }
    mUnk_510 = FindMapObjectData(gMapObjectRecords, mUnk_514, mUnk_516);
    if (mUnk_510 != 0) {
        if (mUnk_48c != mUnk_510->mUnk_00) {
            mUnk_48c = mUnk_510->mUnk_00;
        }
    } else {
        mUnk_510 = FindOrAddMapObjectData(gMapObjectRecords, mUnk_514, mUnk_516);
        if (mUnk_510 != 0) {
            mUnk_510->mUnk_00 = mUnk_48c;
            mUnk_510->mUnk_04 = 0;
        }
    }
    mUnk_494 = func_02094888_inline2(gYakumonoCsv, (Unk02094888A) mUnk_48c);
    if (mUnk_494 != 0 && mUnk_494->mUnk_00 != 0) {
        mUnk_490 = &gYakumonoCsv->mYakumono[mUnk_494->mUnk_00];
    } else {
        mUnk_490 = 0;
    }
    if (mUnk_490 != 0 && mUnk_490->mUnk_10 != 0) {
        mUnk_498 = mUnk_490->mUnk_10;
    } else if (mUnk_494 != 0) {
        mUnk_498 = mUnk_494->mUnk_08;
    } else {
        mUnk_498 = 0;
    }
    if (mUnk_498 != 0 && mUnk_498->mUnk_1e != 0) {
        GetBillboardTexture(&(Billboard &) *this)->mFlags |= 0x20;
    }
    Unk02092d04I *i2 = gYakumonoCsv->mYakumonoList[mUnk_48c].mUnk_00;
    const void *d;
    if (i2 == 0) {
        d = 0;
    } else {
        Unk02092d04J *j = func_02094888_inline3(gYakumonoCsv, (Unk02094888A) i2->mUnk_00)->mUnk_10;
        d = j != 0 ? j->mUnk_00 : 0;
        if (d == 0) {
            j = i2->mUnk_08;
            d = j != 0 ? j->mUnk_00 : 0;
        }
    }
    if (d != 0) {
        if (func_020054e0((CachedDataFileRef *) &mUnk_45c, d, data_020de4b0, 19, func_020023fc()) == 0) {
            func_020054e0((CachedDataFileRef *) &mUnk_45c, "kanban.dat", data_020de4b0, 19, func_020023fc());
        }
        Unk02007048B **q = func_020023fc();
        func_02005450(this, q, 19, 1);
    } else {
        for (int i = 0; i < 19; i++) {
            mUnk_650[i] = 0;
        }
    }
    SetBillboardColor(&(Billboard &) *this, 0x7fff);
    if (mUnk_498 != 0) {
        if (mUnk_498->mUnk_0c != 31) {
            mUnk_41f = mUnk_498->mUnk_0c;
        }
    }
    mUnk_87 = mUnk_490 != 0 ? mUnk_490->mUnk_14 : mUnk_494 != 0 ? mUnk_494->mUnk_0c : 0;
    if (mUnk_498 != 0) {
        if (mUnk_498->mUnk_1d != 0) {
            mUnk_84 = mUnk_84 & ~4;
        }
    }
    s32 k;
    if (mUnk_498 != 0 && mUnk_498->mUnk_04 != 100) {
        k = (mUnk_498->mUnk_04 << 12) / 100;
    } else {
        k = 0x1000;
    }
    Vec3 v;
    SetVec(&v, k << 4, k << 4, 0x1000);
    mUnk_70 = v.x;
    mUnk_74 = v.y;
    Billboard::mUnk_78 = v.z;
    Vec3 w = b->mUnk_04;
    func_02002474(&w);
    mUnk_390 = w.x;
    mUnk_394 = w.y;
    mUnk_398 = w.z;
    if (mUnk_498 != 0) {
        if (mUnk_498->mUnk_06 != 0) {
            mUnk_80 = -((mUnk_498->mUnk_06 << 16) / 360);
        }
    }
    func_02002494(0x3244);
    mUnk_3dc = 0x6488;
    func_02094104(this);
    mUnk_418 = mUnk_418 | 0x10;
    CollCommon::mFlags &= ~1;
    mUnk_4f1 = 0;
    if (mUnk_494 != 0 && mUnk_494->mUnk_21 != 0) {
        mUnk_3e4 = 0x1000;
        mUnk_3e8 = mUnk_494->mUnk_21 << 9;
        if (mUnk_494->mUnk_22 != 0) {
            CollCommon::mTargetMask = 1;
            CollCommon::mFlags |= 1;
        }
        u32 *p = mUnk_494->mUnk_1c;
        if (p != 0) {
            for (; *p != 0; p++) {
                mUnk_508 = mUnk_508 | *p;
            }
            if (mUnk_508 != 0) {
                mUnk_4f1 = 1;
            }
        }
    }
    if (func_02094888_inline(this)) {
        mUnk_518 = RandomBelow(&data_020f44bc->mUnk_04, 300) + 300;
    }
    if (mUnk_494 != 0) {
        if (mUnk_494->mUnk_00 == 0 && mUnk_494->mUnk_10 != 0) {
            TryStartYakumonoCommands(this, 0, mUnk_494->mUnk_10);
        } else if (mUnk_490 != 0 && mUnk_490->mUnk_18 != 0) {
            TryStartYakumonoCommands(this, 0, mUnk_490->mUnk_18);
        }
    }
    mUnk_404 = 0;
    if (mUnk_490 != 0) {
        SetYakumonoAction(this, mUnk_490->mUnk_16);
    } else if (mUnk_494 != 0) {
        SetYakumonoAction(this, mUnk_494->mUnk_0e);
    }
    ((TPTargetCharacter &) *this).func_v2((s32) this);
    TPTarget::mUnk_14 = 4;
    if (mUnk_498 != 0) {
        switch (mUnk_498->mUnk_13) {
            case 0:
            default:
                func_02046d9c((Unk02045a44B *) ((u8 *) this + 0x344), 0);
                TPTarget::mUnk_0c = TPTarget::mUnk_0c & ~2;
                break;
            case 1: {
                func_02046d9c((Unk02045a44B *) ((u8 *) this + 0x344), 1);
                TPTarget::mUnk_0c = TPTarget::mUnk_0c | 2;
                u32 e = mUnk_498->mUnk_16;
                TPTarget::mUnk_10 = 0;
                *(s32 *) &this->TPTarget::mUnk_24 = e >> 1;
                break;
            }
            case 2: {
                func_02046d9c((Unk02045a44B *) ((u8 *) this + 0x344), 1);
                TPTarget::mUnk_0c = TPTarget::mUnk_0c | 2;
                u32 e = (u32) mUnk_498->mUnk_17 >> 1;
                u32 f = (u32) mUnk_498->mUnk_16 >> 1;
                TPTarget::mUnk_10 = 1;
                TPTarget::mUnk_24 = f;
                TPTarget::mUnk_26 = e;
                break;
            }
        }
    } else {
        func_02046d9c((Unk02045a44B *) ((u8 *) this + 0x344), 0);
        TPTarget::mUnk_0c = TPTarget::mUnk_0c & ~2;
    }
    ClearYakumonoTotals(this);
    if (mUnk_498 != 0 && mUnk_498->mUnk_0e == 1) {
        SetShadowSize(&mUnk_49c, (s32) (((s64) ((mUnk_498->mUnk_0f << 9) / 2) * k + 0x800) >> 12));
        mUnk_49c.mHidden = 0;
    } else {
        mUnk_49c.mHidden = 1;
    }
    OverrideYakumonoCells(this);
}

Yakumono::~Yakumono() {
    Yakumono **r4;
    s32 r;
    Unk02092d04K *k = mUnk_510;
    r4 = mUnk_480;
    if (k != 0 && k->mUnk_04 == 0) {
        s32 t = k->mUnk_00;
        if (t == func_020022a4() && mUnk_510->mUnk_08 == -1) {
            RemoveMapObjectData(gMapObjectRecords, mUnk_510);
        }
    }
    if (mUnk_5c0 != 0) {
        FreeBillboard(gBillboardPool, mUnk_5c0);
    }
    SegmentChain *p = mUnk_4f8;
    if (p != 0) {
        if (p != 0) {
            ReleaseSegmentChain(p);
            FreeSegmentChain(p);
        }
    }
    for (s32 i = 0; i < 3; i++) {
        if (mUnk_5c4[i] != 0) {
            FreeBillboard(gBillboardPool, mUnk_5c4[i]);
        }
    }
    r = RestoreYakumonoCells(this);
    if (r4 != 0) {
        if (mUnk_484 != 0) {
            mUnk_484->mUnk_488 = mUnk_488;
        }
        if (mUnk_488 != 0) {
            mUnk_488->mUnk_484 = mUnk_484;
        }
        if (*mUnk_480 == this) {
            *mUnk_480 = mUnk_488;
        }
        mUnk_480 = 0;
    }
    if (r != 0 && r4 != 0) {
        for (Yakumono *q = *r4; q != 0; q = q->mUnk_488) {
            OverrideYakumonoCells(q);
        }
    }
    func_0209587c(&mUnk_520);
}

s32 Yakumono::func_020043f4(Vec3 *a, s32 b) {
    if (MapAccess::mUnk_00 != 0) {
        if (mUnk_498 != 0) {
            Vec3 v = *a;
            v.x += mUnk_498->mUnk_1b << 9;
            v.z -= mUnk_498->mUnk_1c << 9;
            return func_0204fe90((Unk0204fe90 *) MapAccess::mUnk_00, &v, mUnk_498->mUnk_19, mUnk_498->mUnk_1a);
        }
        return Character::func_020043f4(a, 0x9470);
    }
    return 1;
}

Vec3 *func_02094474(Yakumono *a) {
    if (func_020942a0(a) == 0) {
        return &a->mUnk_384;
    }
    return GetOldestTrailPoint(a->mUnk_4f8);
}

void func_0209442c(Yakumono *a, Vec3 *b) {
    if (func_020942a0(a)) {
        ExtendTrailOldEndTo(a->mUnk_4f8, b);
    } else {
        a->func_02002474(b);
    }
}
