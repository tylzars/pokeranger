#include "main/code_020af688.h"
#include "main/code_02002e90.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b44a0.h"
#include "main/code_020b447c.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46fc.h"
#include "main/code_020d93b4.h"
#include "main/code_020d59ac.h"
#include "code_020d3510.h"
#include "main/code_0200568c.h"
#include "main/code_0206efd8.h"
#include "main/code_0206eb08.h"
#include "main/code_0206e888.h"
#include "main/code_0206e858.h"
#include "main/code_0206ec18.h"
#include "main/code_0206b158.h"
#include "main/code_020077e0.h"
#include "main/code_02007818.h"
#include "main/code_02006fc8.h"
#include "main/code_02007010.h"
#include "main/code_020071b0.h"
#include "main/code_020058f0.h"
#include "main/code_020567c4.h"
#include "main/code_02045bc0.h"
#include "main/code_020053c8.h"
#include "main/code_02004058.h"
#include "main/code_0200405c.h"
#include "main/code_02004768.h"
#include "main/code_02020478.h"
#include "main/code_020148d4.h"
#include "main/code_0206fd84.h"
#include "main/code_020b132c.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_02005450.h"
#include "main/code_020054e0.h"
#include "main/code_02006fb8.h"
#include "main/code_02047210.h"
#include "main/code_02096248.h"
#include "main/code_020aef18.h"
#include "main/code_020147d4.h"
#include "main/code_020b0820.h"
#include "main/code_02002398.h"
#include "main/code_02058828.h"
#include "main/code_0206e34c.h"

#pragma thumb on

static const Unk020054e0B data_020df250[2] = {{0, "standObjDesc"}, {1, "openObjDesc"}};

static inline s32 func_020b0838_inline(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

enum Unk020b0364A { Unk020b0364A_0 };
Item::Item(Unk02040018R *b, Map *c, Unk02003260A *d) : Character(c) {
    Unk020519ccG *g;
    ItemTable *t;
    ItemParam *e;
    Unk020f4fc8D *h;
    const char *s;
    CompressibleFile f;
    Vec3 v;
    Unk02007048B **q;
    s32 i;
    s32 k;
    mList = 0;
    mNext = 0;
    mPrev = 0;
    mItemId = b->mUnk_00;
    mState = 0;
    mMapId = b->mUnk_10;
    mSpawnId = b->mUnk_12;
    mStateFrames = 0;
    mFlashes = 1;
    mMadeForCollector = 0;
    mCollector.mCharacter = 0;
    mRiseVelocity = 0;
    mRiseOffset = 0;
    if (c != 0) {
        g = &(c)->mUnk_19a4;
        mNext = g->mUnk_0000;
        if (mNext != 0) {
            mNext->mUnk_488 = (Unk02003260A *) this;
        }
        mPrev = 0;
        mList = g;
        g->mUnk_0000 = (Unk02003260A *) this;
    }
    k = mItemId;
    t = data_020f4fc8;
    if (k > 0 && k < t->mIdLimit) {
        e = &t->mParams[k - 1];
    } else {
        e = 0;
    }
    mParam = e;
    mDesc = mParam->mUnk_0c;
    Unk020b0364A g2 = (Unk020b0364A) mItemId;
    h = data_020f4fc8->mParams[(s32) g2 - 1].mUnk_0c;
    if (h != 0) {
        s = h->mUnk_00;
    } else {
        s = 0;
    }
    InitFile(&f);
    if (OpenCompressibleFile(&f, s) == 0) {
        s = "item/test.dat";
    }
    if (func_020b0838_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
    if (s != 0) {
        if (func_020054e0((CachedDataFileRef *) &mUnk_45c, s, data_020df250, 2, func_020023fc()) != 0) {
            q = func_020023fc();
            func_02005450(this, q, 2, 1);
        } else {
            goto l1;
        }
    } else {
    l1:
        for (i = 0; i < 2; i++) {
            mBillboardFiles[i] = 0;
        }
    }
    SetBillboardColor(((u8 *) this + 8), 0x7fff);
    if (mDesc != 0 && mDesc->mUnk_04 != 0) {
        mUnk_87 = mDesc->mUnk_04;
    }
    mUnk_3dc = 0x3244;
    SetVec(&v, 0x10000, 0x10000, 0x1000);
    mUnk_70.x = v.x;
    mUnk_70.y = v.y;
    mUnk_70.z = v.z;
    func_02002474(&b->mUnk_04);
    mUnk_390.x = b->mUnk_04.x;
    mUnk_390.y = b->mUnk_04.y;
    mUnk_390.z = b->mUnk_04.z;
    mUnk_404 = 0;
    func_020053c8(this, 0);
    mCharacterFlags |= 0x10;
    if (func_020b024c(this) > 0) {
        mUnk_3e4 = 0x1000;
        mBodyRadius = func_020b024c(this) << 9;
        mTargetMask = 1;
        mFlags |= COLLISION_FLAG_ENABLED;
    } else {
        mFlags &= ~COLLISION_FLAG_ENABLED;
    }
    ((Unk02045a44B *) ((u8 *) this + 0x344))->vfunc_2(this);
    TPTarget::mUnk_14 = 4;
    if (mDesc != 0) {
        switch (mDesc->mUnk_11) {
            case 0:
            default:
                SetTouchListed((Unk02045a44B *) ((u8 *) this + 0x344), 0);
                TPTarget::mUnk_0c &= ~2;
                break;
            case 1:
                SetTouchListed((Unk02045a44B *) ((u8 *) this + 0x344), 1);
                TPTarget::mUnk_0c |= 2;
                {
                    s32 x = (u32) mDesc->mUnk_12 >> 1;
                    TPTarget::mUnk_10 = 0;
                    *(s32 *) &this->TPTarget::mUnk_24 = x;
                }
                break;
            case 2:
                SetTouchListed((Unk02045a44B *) ((u8 *) this + 0x344), 1);
                TPTarget::mUnk_0c |= 2;
                {
                    s32 y = (u32) mDesc->mUnk_13 >> 1;
                    s32 x = (u32) mDesc->mUnk_12 >> 1;
                    TPTarget::mUnk_10 = 1;
                    TPTarget::mUnk_24 = x;
                    TPTarget::mUnk_26 = y;
                }
                break;
        }
    } else {
        SetTouchListed((Unk02045a44B *) ((u8 *) this + 0x344), 0);
        TPTarget::mUnk_0c &= ~2;
    }
    if (d != 0) {
        mMadeForCollector = 1;
        SetCharacterHandle(&mCollector, d);
        mRiseVelocity = 0x200;
        mRiseOffset = 0;
        TPTarget::mUnk_0c &= ~2;
        mFlags &= ~COLLISION_FLAG_ENABLED;
        mFlashes = 0;
        mState = 2;
    }
}

Item::~Item() {
    if (mList != 0) {
        if (mPrev != 0) {
            mPrev->mUnk_484 = mNext;
        }
        if (mNext != 0) {
            mNext->mUnk_488 = mPrev;
        }
        if (mList->mUnk_0000 == (Unk02003260A *) this) {
            mList->mUnk_0000 = mNext;
        }
        mList = 0;
    }
}

s32 func_020b024c(Item *a) {
    if (a->mDesc != 0) {
        s32 r = a->mDesc->mUnk_14;
        if (r != 0) {
            return r;
        }
    }
    return 0;
}

void Item::func_020023b8() {
    Vec3 v;
    Vec3 u;
    Vec3 w;
    Vec3 x;
    Vec3 y;
    Vec3 z;
    Vec3 *p;
    s32 e;
    s32 t;
    if (mMadeForCollector == 0 && MapAccess::mUnk_00 != 0) {
        if (MapAccess::mUnk_00->mUnk_1a2d != 0) {
            mFlags &= ~COLLISION_FLAG_ENABLED;
        } else {
            t = func_020b024c(this) > 0 ? 1 : 0;
            if (t != 0) {
                mFlags |= COLLISION_FLAG_ENABLED;
            } else {
                mFlags &= ~COLLISION_FLAG_ENABLED;
            }
        }
    }
    func_02004a24((UnkStruct_02007bc4 *) this);
    func_02004768((UnkStruct_02007bc4 *) this);
    switch (mState) {
        case 1: {
            if (mStateFrames < 60 && IsCharacterHandleValid(&mCollector) != 0) {
                mRiseOffset += mRiseVelocity;
                mRiseVelocity -= 17;
                p = GetCharacterHandlePosition(&mCollector);
                v.x = p->x;
                v.y = p->y;
                v.z = p->z;
                v.y += 0x4000;
                p = vfunc_08();
                w.x = p->x;
                w.y = p->y;
                w.z = p->z;
                SubtractFromVec(&v, &w);
                DivideVec(&v, 0x2000);
                p = vfunc_08();
                x.x = p->x;
                x.y = p->y;
                x.z = p->z;
                AddToVec(&v, &x);
                func_02002474(&v);
            } else {
                mCharacterFlags |= 4;
                mState = 3;
            }
            mStateFrames++;
            break;
        }
        case 2: {
            if (mStateFrames < 60 && IsCharacterHandleValid(&mCollector) != 0) {
                e = (60 - mStateFrames) << 12;
                p = GetCharacterHandlePosition(&mCollector);
                u.x = p->x;
                u.y = p->y;
                u.z = p->z;
                u.y += 0x5000;
                p = vfunc_08();
                y.x = p->x;
                y.y = p->y;
                y.z = p->z;
                SubtractFromVec(&u, &y);
                DivideVec(&u, e);
                p = vfunc_08();
                z.x = p->x;
                z.y = p->y;
                z.z = p->z;
                AddToVec(&u, &z);
                func_02002474(&u);
            } else {
                mState = 4;
            }
            mStateFrames++;
            break;
        }
        case 0:
        case 3:
        case 4:
            break;
    }
}

void Item::func_020045d4() {
    if (mBillboardFiles[mAnimation] != 0) {
        Character::func_020045d4();
    }
}

void Item::func_0200455c() {
    Vec3 *p;
    u32 f;
    s32 n;
    u16 c;
    s32 t;
    s32 d;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 r;
    s32 g;
    s32 v7;
    u16 k;
    Unk020519ccG *q;
    f = mCharacterFlags;
    if ((f & 3) == 0) {
        return;
    }
    if ((f & 0xe000) != 0) {
        return;
    }
    if (mDesc == 0) {
        return;
    }
    mUnk_8c.mUnk_0e = mUnk_40c;
    mUnk_84 |= 0x100;
    SetBillboardColor(((u8 *) this + 8), mUnk_40e);
    if (mParam != 0 && mParam->mUnk_12 == 1) {
        c = mUnk_410;
        n = mUnk_412;
        if (mFlashes != 0 && (MapAccess::mUnk_00 != 0 ? MapAccess::mUnk_00->mUnk_1a2d : 0) == 0) {
            q = mList;
            t = q->mUnk_0006;
            d = (t << 14) / (t + n);
            v1 = c & 0x1f;
            v2 = (c & 0x3e0) >> 5;
            v3 = (c & 0x7c00) >> 10;
            k = q->mUnk_0004;
            v4 = k;
            v4 &= 0x1f;
            v4 -= v1;
            v4 *= d;
            v4 >>= 14;
            r = v1 + v4;
            v5 = k;
            v5 &= 0x3e0;
            v5 >>= 5;
            v5 -= v2;
            v5 *= d;
            v5 >>= 14;
            g = v2 + v5;
            v6 = (k & 0x7c00) >> 10;
            v6 -= v3;
            v6 *= d;
            v6 >>= 14;
            v7 = v3 + v6;
            if (r > 31) {
                r = 31;
            } else if (r < 0) {
                r = 0;
            }
            if (g > 31) {
                g = 31;
            } else if (g < 0) {
                g = 0;
            }
            if (v7 > 31) {
                v7 = 31;
            } else if (v7 < 0) {
                v7 = 0;
            }
            c = (v7 << 10) | (r | (g << 5));
            if (n > t) {
                n = (u8) n;
            } else {
                n = (u8) t;
            }
        }
        mUnk_8c.mUnk_10 = c;
        mUnk_8c.mUnk_0c = n;
        mUnk_84 |= 0x100;
    }
    p = vfunc_08();
    Vec3 v = *p;
    v.y += mRiseOffset;
    SetBillboardPosition(((u8 *) this + 8), &v);
    SetZSortPolygonAttr((ZSort *) ((u8 *) this + 8), 0, 0, 3, 1, mAlpha, 0);
    if (mState != 0) {
        DrawOrAddZSort(((u8 *) this + 8), v.z, 3);
    } else if (mDesc->mUnk_10 == 1) {
        DrawOrAddZSort(((u8 *) this + 8), v.z, 3);
    } else if (mDesc->mUnk_10 == 0) {
        DrawOrAddZSort(((u8 *) this + 8), v.z - 0x1f4000, 3);
    }
}

void Item::func_v2(CollCommon *b) {
    if (b->mKindBits == 1) {
        func_020afb60(this, (UnkStruct_02007bc4 *) b->mOwner);
    }
}

s32 Item::func_v70(s32 a, s32 b) {
    Character::func_v70(a, b);
    return 1;
}

s32 Item::func_02003e88(s32 a) {
    if (Character::func_02003e88(a) != 0) {
        return 1;
    }
    if (mParam->mUnk_18 != 0 && func_0200405c(this) != 0 && gMissionState != 0) {
        data_020f18c8->vfunc_30(a, mParam->mUnk_18, this);
        return 1;
    }
    return 0;
}

void Item::vfunc_14() {
    if (MapAccess::mUnk_00 != 0) {
        Unk02040018F t = GetMapScreenPosition(&this->MapAccess::mUnk_00, vfunc_08());
        TPTarget::mUnk_18 = t.mUnk_00;
        TPTarget::mUnk_1c = t.mUnk_04;
        TPTarget::mUnk_20 = vfunc_08()->z;
    }
}

void func_020afc34(Item *a, UnkStruct_02007bc4 *b) {
    s32 i;
    s32 e;
    PlayerRecord *m;
    PlayerRecord *n;
    i = b->vfunc_34();
    m = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[i]];
    SetItemObtained(m, a->func_020022a4());
    if (a->mParam->mUnk_22 == 1) {
        e = a->mParam->mUnk_24;
        GetPlayerCharacter(&gGameData->mParties[i])->vfunc_130();
        HSN::FgmHandle o;
        o.HSN::FgmHandle::func_v2(0x38);
        n = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[i]];
        SetHp(n, n->mHp + e);
        func_02070884(data_020f4724, gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[i]].mHp);
    }
}

void func_020afb60(Item *a, UnkStruct_02007bc4 *b) {
    s32 v;
    s32 x;
    UnkStruct_020f18c8 *l;
    a->mFlags &= ~COLLISION_FLAG_ENABLED;
    v = a->mParam->mUnk_20;
    if (v == 0) {
        func_020afc34(a, b);
        a->mCharacterFlags |= 4;
        a->mState = 3;
        a->mStateFrames = 0;
    } else if (v == 1) {
        func_020afc34(a, b);
        SetCharacterHandle(&a->mCollector, b);
        a->mRiseVelocity = 0x200;
        a->mRiseOffset = 0;
        a->mState = 1;
        a->mStateFrames = 0;
    } else if (v == 2) {
        func_020afc34(a, b);
        a->mState = 4;
        a->mStateFrames = 0;
        l = data_020f18c8;
        x = b->vfunc_34();
        l->vfunc_61(x, a->func_020022a4());
        a->mCharacterFlags |= 4;
    }
}

Unk020519ccG::Unk020519ccG() {
    mUnk_0000 = 0;
    mUnk_0004 = 0x7fff;
    mUnk_0006 = 0;
    mUnk_0008 = 0;
}

Unk020519ccG::~Unk020519ccG() {
    while (mUnk_0000 != 0) {
        if (mUnk_0000 != 0) {
            mUnk_0000->vfunc_04();
        }
    }
}

void func_020afaf4(Unk020519ccG *a) {
    Unk02003260A *p;
    for (p = a->mUnk_0000; p != 0; p = p->mUnk_484) {
        p->vfunc_ac();
    }
    for (p = a->mUnk_0000; p != 0; p = p->mUnk_484) {
        p->vfunc_108();
    }
}

void func_020afacc(Unk020519ccG *a) {
    Unk02003260A *p;
    func_020afa7c(a);
    for (p = a->mUnk_0000; p != 0; p = p->mUnk_484) {
        p->vfunc_114();
    }
}

void func_020afaa8(Unk020519ccG *a) {
    Unk02003260A *p;
    for (p = a->mUnk_0000; p != 0; p = p->mUnk_484) {
        p->vfunc_118();
    }
}

void func_020afa7c(Unk020519ccG *a) {
    if (a->mUnk_0008 > 0) {
        a->mUnk_0008--;
        return;
    }
    if (a->mUnk_0006 != 0) {
        a->mUnk_0006 = 0;
        a->mUnk_0008 = 0x12c;
        return;
    }
    a->mUnk_0006 = 31;
    a->mUnk_0008 = 2;
}

Unk02007048B **Item::func_020023fc() {
    return mBillboardFiles;
}

void Item::func_02002430() {}

s32 Item::func_020022f0() {
    return mParam->mUnk_08;
}

s32 Item::func_020022cc() {
    return mItemId;
}

s32 Item::func_020022a4() {
    return mItemId;
}

Unk020af558A::Unk020af558A() {
    mUnk_b8 = 0;
    mUnk_bc = 0;
}

Unk020af558A::~Unk020af558A() {
    func_020af558(this);
}

void func_020af688(Unk020af558A *a) {
    s32 c = a->mUnk_b8;
    s32 d;
    s32 p1;
    s32 p2;
    s32 p3;
    EffectControl *f;
    s32 i;
    s32 v1;
    s32 v2;
    s32 n;
    Unk020655e0C *e;
    u32 h;
    s32 x;
    s32 g;
    u16 s;
    Vec3 v;
    Vec3 *p;
    u32 k;
    s32 b;
    for (i = 0; i < a->mUnk_bc; i++) {
        e = &a->mUnk_00[i].mUnk_00_b;
        if (IsEffectAlive(e) != 0 && c >= 0) {
            f = FindFirstEffectBySerial(&GetCharacterHandleMap(&a->mUnk_a0)->mUnk_19b0, e);
            if (f == 0) {
                continue;
            }
            p = GetCharacterHandleMap(&a->mUnk_a0)->vfunc_15();
            v.x = p->x;
            v.y = p->y;
            v.z = p->z;
            p = GetCharacterHandlePosition(&a->mUnk_a0);
            v1 = p->x;
            v2 = p->z;
            v.z -= 0x1000;
            s = i * a->mUnk_be;
            if (a->mUnk_bc == 2) {
                s += 0xc000;
            }
            p1 = 0x1000;
            p2 = 30;
            p3 = (u16) f->mUnk_80;
            if (c < 30) {
                d = 30 - c;
                s += ((u32) (d * d) << 20) >> 16;
                x = (s >> 4) << 1;
                v.x += MUL_FIXED12_ROUNDED_S64(gSinCosTable[x], ((s64) (d * d * 0x40 + 0x8000)));
                v.z -= MUL_FIXED12_ROUNDED_S64(gSinCosTable[x + 1], ((s64) (d * d * 0x40 + 0x8000)));
                p2 = (u16) ((c * 30) / 30);
                p3 = ((u32) d << 27) >> 16;
                a->mUnk_c0 = a->mUnk_b8 + 1;
                if (c == 29) {
                    a->mUnk_a8.func_v2(0x12);
                }
            } else {
                k = a->mUnk_c0;
                if ((u32) c < k + 50) {
                    x = (s >> 4) << 1;
                    v.x += (s32) ((((s64) gSinCosTable[x] << 15) + 0x800) >> 12);
                    v.z -= (s32) ((((s64) gSinCosTable[x + 1] << 15) + 0x800) >> 12);
                    p3 = 0;
                } else {
                    h = k;
                    h += 60;
                    if ((u32) c < h) {
                        x = (s >> 4) << 1;
                        v.x += (s32) ((((s64) gSinCosTable[x] << 15) + 0x800) >> 12);
                        v.z -= (s32) ((((s64) gSinCosTable[x + 1] << 15) + 0x800) >> 12);
                        g = (u16) ((((s32) h - c) << 15) / 10);
                        g = g >> 4;
                        p1 = 0x1000;
                        p1 += gSinCosTable[g * 2];
                        p3 = (u16) (p3 - 0x800);
                    } else if ((u32) c < k + 100) {
                        n = (k + 100) - c;
                        x = (s >> 4) << 1;
                        v.x += (s32) ((((s64) gSinCosTable[x] << 15) + 0x800) >> 12);
                        v.z -= (s32) ((((s64) gSinCosTable[x + 1] << 15) + 0x800) >> 12);
                        b = 40 - n;
                        v.x = (v.x * n + v1 * b) / 40;
                        v.z = (v.z * n + (v2 - 0x1000) * b) / 40;
                        p1 = (n << 12) / 40;
                        p3 = (u16) (p3 - 0x800);
                    }
                }
            }
            SetEffectPos(e, &v);
            SetEffectUniformScale(e, p1);
            SetEffectAlphaMax(&a->mUnk_00[i].mUnk_00_b, p2);
            f->mUnk_80 = p3;
            if (c == a->mUnk_c0 + 100) {
                StopEffect(e);
            }
        }
        s = s + a->mUnk_be;
        c -= 10;
    }
    a->mUnk_b8 = a->mUnk_b8 + 1;
}
