#include "main/code_020935ec.h"
#include "main/code_02003260.h"
#include "main/code_020148d4.h"
#include "main/code_0202c42c.h"
#include "main/code_02044bd4.h"
#include "main/code_02091280.h"
#include "main/code_020346f0.h"
#include "main/code_02006e10.h"
#include "main/code_02006fc8.h"
#include "main/code_02007010.h"
#include "main/code_020450c4.h"
#include "main/code_02044af8.h"
#include "main/code_02045748.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b132c.h"
#include "main/code_020567c4.h"
#include "main/code_0209215c.h"
#include "main/code_020020d4.h"
#include "main/code_01ff8000.h"
#include "main/code_02098a3c.h"
#include "main/code_02048acc.h"
#include "fixed_vector_math.h"
#include "fixed_vector_math_4.h"
#include "main/code_0209442c.h"
#include "main/code_02006dbc.h"
#include "main/code_020147d4.h"
#include "main/code_0206fd84.h"
#include "main/code_02007bc4.h"
#include "main/code_020b7ac8.h"
#include "main/code_0200a0d8.h"
#include "main/code_02001afc.h"
#include "main/code_020a604c.h"
#include "main/code_02047210.h"

#pragma thumb off

s32 Yakumono::func_02002294() {
    if (mListEntry != 0 && mListEntry->mSpecies != 0) {
        return 3;
    }
    return func_02002290();
}

s32 Yakumono::func_020022bc() {
    if (mListEntry != 0 && mListEntry->mSpecies != 0) {
        return mListEntry->mSpecies;
    }
    return func_020022a4();
}

s32 Yakumono::func_020022d0() {
    if (mListEntry != 0 && mListEntry->mSpecies != 0) {
        return gPokemonDataTable->mEntries[mListEntry->mSpecies].mRecord->mUnk_22;
    }
    return func_020022cc();
}

s32 Yakumono::func_02003d78() {
    if (func_02003e48((Unk02003260A *) this) != 0 && mListEntry != 0) {
        switch (mListEntry->mUnk_1a) {
            case 1:
                if (mListEntry->mSpecies != 0) {
                    return 3;
                }
                return 5;
            case 2:
                return 2;
            case 3:
                return 3;
            case 4:
                return 4;
            case 5:
                return 5;
            case 6:
                return 6;
        }
    }
    return Character::func_02003d78();
}

s32 Yakumono::func_0200240c() {
    if (mListEntry != 0 && mListEntry->mUnk_1a != 0) {
        return 1;
    }
    return 0;
}
#pragma thumb on

#pragma thumb off

BOOL func_020942a0(Yakumono *p) {
    return p->mSegmentChain != 0;
}
#pragma thumb on

#pragma thumb off

static inline int func_02093818_inline(Yakumono *a) {
    int r = 0;
    YakumonoListEntry *p = a->mListEntry;
    if (p != 0) {
        if (p->mExtraKind == 1) {
            r = 1;
        }
    }
    return r;
}

static inline int func_02093e28_inline(Yakumono *a) {
    int r = 0;
    YakumonoListEntry *p = *(YakumonoListEntry *const *) &a->mListEntry;
    if (p != 0) {
        if (p->mAutoReacts != 0) {
            r = 1;
        }
    }
    return r;
}

static inline s32 func_02093a2c_inline(RandomState *r, u32 n) {
    u32 a;
    r->mValue *= RANDOM_MULTIPLIER;
    a = r->mValue;
    r->mValue *= RANDOM_MULTIPLIER;
    return ((u64) ((a & 0xffff0000) | (r->mValue >> 16)) * n) >> 32;
}

s32 func_02094288(Yakumono *a, Vec3 *b) {
    return b->z < a->mClipZ;
}

void func_02094104(Yakumono *a) {
    s32 i;
    s32 j;
    s32 z;
    if (a->mListEntry != 0 && a->mListEntry->mExtraKind != 4 && a->mListEntry->mExtraKind == 5) {
        Unk02045748 *p;
        Vec3 v = *a->vfunc_08();
        p = new Unk02045748((Pokemon *) a, 119);
        a->mSegmentChain = (SegmentChain *) p;
        if (a->mSegmentChain->mData != 0) {
            a->mSegmentChain->mFlags |= 1;
        } else {
            a->mSegmentChain->mFlags &= ~1;
        }
        Vec3 w = v;
        z = v.z;
        i = 5;
        if (i >= 0) {
            z = v.z;
            do {
                for (j = 3; j >= 0; j--) {
                    s32 t = j * 0x1922;
                    s32 s;
                    if (t >= 0) {
                        s = gSinCosTable[(((t << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        s = -gSinCosTable[(((-t << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    w.x = v.x + MUL_FIXED12_ROUNDED(s, 0x800);
                    w.z = z - (j + (i << 2)) * 0x1800;
                    ExtendTrailTo(a->mSegmentChain, &w);
                }

                i--;
            } while (i >= 0);
        }
        a->mClipZ = z - 0xc000;
    }
}

static inline Map *func_02093ec8_inline(Yakumono *a) {
    MapMgr *d = data_020f44bc;
    Vec3 *v = a->vfunc_08();
    s32 i;
    for (i = 0; i < 4; i++) {
        if (d->mUnk_6f1c[i] != 0) {
            if (d->mUnk_6f1c[i]->vfunc_13(v) != 0) {
                return d->mUnk_6f1c[i];
            }
        }
    }
    return 0;
}

void func_02093ec8(Yakumono *a) {
    Unk020935ecB *r9;
    s32 i;
    s32 k;
    r9 = 0;
    if (a->mSpawnId != -1) {
        Map *s = a->MapAccess::mUnk_00;
        if (s == 0) {
            s = func_02093ec8_inline(a);
        }
        r9 = func_02095104(s, a->mSpawnId);
    }
    for (i = 0; i < 4; i++) {
        a->mUnk_5d4[i].mUnk_10 = 0;
        a->mUnk_5d4[i].mUnk_12 = 0;
        a->mUnk_5d4[i].mUnk_14 = 0;
        a->mUnk_5d4[i].mUnk_18 = 0;
        a->mUnk_5d4[i].mUnk_1b = 0;
        a->mUnk_5d4[i].mUnk_1a = 0;
        if (a->mListEntry != 0) {
            YakumonoReaction *l = &a->mListEntry->mReactions[i];
            if (l->mSpawnsPokemon != 0) {
                if (r9 != 0 && r9->mUnk_10 != 0) {
                    Unk020935ecC *c = &r9->mUnk_10[i];
                    if (c->mUnk_04 != 0 && (u32) c->mUnk_00 > 0x2000000) {
                        s32 n = RandomBelow(&data_020f44bc->mUnk_04, c->mUnk_06);
                        Unk020935ecD *e = c->mUnk_00;
                        for (k = 0; k < c->mUnk_04; e++, k++) {
                            if (n > e->mUnk_04) {
                                n -= e->mUnk_04;
                            } else {
                                a->mUnk_5d4[i].mUnk_10 = e->mUnk_00;
                                a->mUnk_5d4[i].mUnk_12 = e->mUnk_02;
                                a->mUnk_5d4[i].mUnk_14 = c->mUnk_08 << 9;
                                a->mUnk_5d4[i].mUnk_18 = e->mUnk_06;
                                a->mUnk_5d4[i].mUnk_1b = e->mUnk_09;
                                a->mUnk_5d4[i].mUnk_1a = e->mUnk_08;
                                break;
                            }
                        }
                    }
                } else {
                    s32 t = l->mSpecies;
                    if (t != 0) {
                        a->mUnk_5d4[i].mUnk_10 = t;
                    }
                }
                if (a->mUnk_5d4[i].mUnk_10 != 0) {
                    Unk020f398cC *f = gPokemonDataTable->mEntries[a->mUnk_5d4[i].mUnk_10].mRecord;
                    if (a->MapAccess::mUnk_00 != 0) {
                        u16 x = f->mUnk_22;
                        u8 *g = a->MapAccess::mUnk_00->mUnk_1a38;
                        if (g != 0) {
                            g[x] &= 1;
                        }
                    }
                }
            }
        }
    }
    a->mSpawnsChosen = 1;
}

void Yakumono::func_02002430() {
    mUnk_3fc = 0;
    mUnk_400 = 0;
}

void func_02093e28(Yakumono *a) {
    s32 i;
    if (a->mState == YAKUMONO_STATE_REST && a->mListEntry != 0 && a->mYakumonoData != 0) {
        if (func_02093e28_inline(a) != 0) {
            for (i = 0; i < 4; i++) {
                YakumonoReaction *l = &a->mListEntry->mReactions[i];
                if (l->mSpecies != 0) {
                    StartYakumonoReaction(a, l, -1);
                    break;
                }
            }
        }
    }
}

Vec3 Yakumono::func_02002504(s32 a) {
    Vec3 v;
    YakumonoListEntry *p;
    v.z = 0;
    v.y = 0;
    v.x = 0;
    p = mListEntry;
    if (p != 0 && p->mCellRectKind != 0) {
        switch (a) {
            case 0:
                v.x = p->mCellRectMinX << 9;
                v.z = -(p->mCellRectMaxZ << 9);
                break;
            case 1:
                v.x = p->mCellRectMinX << 9;
                v.z = -(p->mCellRectMinZ << 9);
                break;
            case 2:
                v.x = p->mCellRectMaxX << 9;
                v.z = -(p->mCellRectMinZ << 9);
                break;
            case 3:
                v.x = p->mCellRectMaxX << 9;
                v.z = -(p->mCellRectMaxZ << 9);
                break;
        }
    }
    return v;
}

s32 func_02093c1c(Yakumono *a) {
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        if (a->mUnk_5d4[i].mUnk_14 > 0 && a->mUnk_5d4[i].mUnk_10 != 0) {
            s32 n = gGameData->mPlayerCount;
            for (j = 0; j < n; j++) {
                Vec3 u;
                Vec3 v;
                Vec3 *c;
                Party *e = &gGameData->mParties[j];
                Vec3 *d = &e->mPosition;
                u.x = d->x;
                u.y = d->y;
                u.z = d->z;
                c = a->vfunc_08();
                v.x = c->x;
                v.y = c->y;
                v.z = c->z;
                SubtractFromVec(&u, &v);
                if (VEC_Mag(&u) < a->mUnk_5d4[i].mUnk_14) {
                    YakumonoReaction *l = &a->mListEntry->mReactions[i];
                    ClearYakumonoTotals(a);
                    StartYakumonoReaction(a, l, j);
                    a->mTriggeredByPlayer = 1;
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}

void func_02093a2c(Yakumono *a) {
    s32 i;
    Billboard *p;
    if (func_02093818_inline(a) != 0) {
        a->mScatterFrames++;
        if (a->mScatterFrames > 60) {
            for (i = 0; i < 3; i++) {
                if (a->mScatterBillboards[i] == 0) {
                    break;
                }
            }
            if (i < 3) {
                p = CreateBillboard(gBillboardPool, a->mObjDescs[0]);
                a->mScatterBillboards[i] = p;
                if (p != 0) {
                    s32 d;
                    s32 e;
                    Vec3 f;
                    SetBillboardColor(p, 0x7fff);
                    d = a->mDrawDesc->mScalePercent;
                    if (d == 100) {
                        e = 0x1000;
                    } else {
                        e = (d << 12) / 100;
                    }
                    SetVec(&f, e << 4, e << 4, 0x1000);
                    p->mUnk_70.x = f.x;
                    p->mUnk_70.y = f.y;
                    p->mUnk_70.z = f.z;
                    Vec3 w = *a->vfunc_08();
                    w.x += func_02093a2c_inline(&data_020f44bc->mUnk_04, 0x7fff) - 0x3fff;
                    w.z += func_02093a2c_inline(&data_020f44bc->mUnk_04, 0x7fff) - 0x3fff;
                    SetBillboardPosition(p, &w);
                    p->mUnk_87 = a->mUnk_87;
                }
            }
            a->mScatterFrames = 0;
        }
    }
}

void func_02093818(Yakumono *a) {
    s32 i;
    if (func_02093818_inline(a) != 0 && (a->mCharacterFlags & 0x400) != 0) {
        for (i = 0; i < 3; i++) {
            Billboard *p = a->mScatterBillboards[i];
            if (p != 0) {
                AdvanceBillboardAnim(p);
                if (IsAnimEnding(&p->mAnim, p->Billboard::mUnk_30) != 0) {
                    Vec3 v = *a->vfunc_08();
                    v.x += func_02093a2c_inline(&data_020f44bc->mUnk_04, 0x3fff) - 0x1fff;
                    v.z += func_02093a2c_inline(&data_020f44bc->mUnk_04, 0x3fff) - 0x1fff;
                    SetBillboardPosition(p, &v);
                }
            }
        }
        if (IsAnimEnding(&a->mAnim, a->Billboard::mUnk_30) != 0) {
            a->mShakeX = func_02093a2c_inline(&data_020f44bc->mUnk_04, 0x3fff) - 0x1fff;
            a->mShakeZ = func_02093a2c_inline(&data_020f44bc->mUnk_04, 0x3fff) - 0x1fff;
        }
    }
}

void func_020937bc(Yakumono *a) {
    s32 i;
    if (func_02093818_inline(a) != 0) {
        for (i = 0; i < 3; i++) {
            if (a->mScatterBillboards[i] != 0) {
                a->mScatterBillboards[i]->Billboard::Draw();
            }
        }
    }
}

void func_02093704(Yakumono *a, s32 b) {
    PlayerRecord *p;
    if (b == -1) {
        return;
    }
    if (a->func_020022cc() == 0) {
        return;
    }
    p = &gGameData->mPlayerRecords[gGameData->mUnk_56e6[b]];
    func_02019210(p, a->func_020022cc());
    if (a->mYakumonoData != 0 && a->mYakumonoData->mUnk_00 != 0) {
        func_02019210(&gGameData->mPlayerRecords[gGameData->mUnk_56e6[b]], a->mYakumonoData->mUnk_00);
    }
}

void func_020936cc(Yakumono *a, s32 b) {
    if (b < 200) {
        ((HSN::FgmHandle *) &a->mUnk_4d0)->func_v2(b);
    } else {
        PlaySharedStream(&a->mUnk_4f0, b, 1);
    }
}

void func_02093698(Yakumono *a, s32 b) {
    ((HSN::FgmHandle *) &a->mUnk_4d0)->func_v4(b);
    StopSharedStream(&a->mUnk_4f0, b);
}

enum Unk020935ecA { Unk020935ecA_0 = 10000 };

void func_020935ec(Yakumono *a) {
    Unk02040018F q = GetMapScreenPosition(&a->MapAccess::mUnk_00, a->vfunc_08());
    s32 x = q.mUnk_00 - 128;
    s32 y;
    if (x < 0) {
        x = -x;
    }
    y = q.mUnk_04 - 96;
    if (y < 0) {
        y = -y;
    }
    if (x <= y) {
        x = y;
    }
    if (x < 80) {
        x = 127;
    } else if (x > 200) {
        x = 0;
    } else {
        Unk020935ecA t = Unk020935ecA_0;
        x = (x - 200) * 127 * t / -1200000;
    }
    ((HSN::FgmHandle *) &a->mUnk_4d0)->func_v8(x);
}
#pragma thumb on
