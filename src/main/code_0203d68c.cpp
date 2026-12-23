#include "main/code_0203d68c.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_02007bc4.h"
#include "main/code_02040018.h"
#include "main/code_0203ce74.h"
#include "main/code_0203d61c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203ff9c.h"
#include "main/code_0203ffe0.h"
#include "main/code_0203f27c.h"
#include "main/code_02041f44.h"
#include "main/code_02042ab4.h"
#include "main/code_0204307c.h"
#include "main/code_02042d84.h"
#include "main/code_02044ab4.h"
#include "main/code_0204487c.h"
#include "main/code_02058084.h"
#include "main/code_02090a0c.h"
#include "main/code_0206b4ac.h"
#include "main/code_0206eb40.h"
#include "main/code_0206ec18.h"
#include "main/code_02022808.h"
#include "main/code_0206efd8.h"

#pragma thumb on

void UnkStruct_020346f0::func_0203e130() {
    for (s32 b = 0; b < mUnk_5f0; b++) {
        Vec3 *c = vfunc_80();
        Vec3 d;
        d.x = c->x;
        d.y = c->y;
        d.z = c->z;
        if (IsEffectAlive(&mUnk_574[b]) == 0) {
            Unk0206a318C e;
            SpawnKindFlagEffect(&e, this, 0x127, &d, 0, 0xffff);
            mUnk_574[b].mUnk_00 = e.mUnk_00;
            mUnk_574[b].mUnk_04 = e.mUnk_04;
        }
    }
}

void UnkStruct_020346f0::func_0203e0cc(Vec3 *b) {
    if (mUnk_418 & 0x10) {
        func_0203d758();
        if (mSlowed != 0 && (mUpdateFrames & 31) == 0) {
            SpawnSlowedEffect();
        }
        if (mUnk_626 != 0) {
            func_0203d86c();
        } else {
            func_0203dde4(b);
            func_0203daa0();
        }
    }
}

void UnkStruct_020346f0::func_0203dde4(Vec3 *b) {
    s32 c = 0;
    s32 d = 0;
    s32 e = GetProbeTerrainAt(&mUnk_2fc, vfunc_76());
    switch (e) {
        case 0x100:
            if (vfunc_76()->y == 0) {
                if ((mUpdateFrames & 15) == 0) {
                    func_020428ec();
                }
                c = 1;
                d = c;
            }
            break;
        case 8:
        case 16:
            if (vfunc_76()->y == 0) {
                if (mMoveKind != 26) {
                    if ((mUpdateFrames & 15) == 0) {
                        if (b->x != 0 || b->z != 0) {
                            func_02042818();
                        }
                    }
                    d = 1;
                }
            }
            break;
        default:
            if (vfunc_76()->y == 0) {
                if (mFootstepsEnabled != 0) {
                    if ((mUpdateFrames & 15) == 0) {
                        if (b->x != 0 || b->z != 0) {
                            SpawnFootstepEffect();
                        }
                    }
                }
            }
            break;
    }
    if (d == 0) {
        switch (mMoveKind) {
            case 11:
                if (mKind != 1) {
                    func_0203dc48(b);
                }
                break;
            case 9:
                func_0203db0c(b, mUpdateFrames);
                break;
        }
    }
    if (mKind == 2 && mMoveKind == 39 && (mUpdateFrames & 31) == 0) {
        Vec3 f;
        func_020b1468(&f, 0, GetEffectHeight(), 4);
        Vec3 *g = vfunc_76();
        Vec3 h;
        h.x = g->x;
        h.y = g->y;
        h.z = g->z;
        Unk0206a318C i;
        SpawnPlainEffect(&i, this, 0x148, &h, 0, &f, 0xffff);
    }
    if (mKind == 2 && vfunc_4() == 137) {
        if (mUnk_706 != 0) {
            mUnk_706--;
            if (mUnk_706 == 0) {
                mUnk_706 = mUnk_704;
                mUnk_704 += mUnk_704 * 100 / 110;
                if (mUnk_704 > 0x320) {
                    mUnk_704 = 0x320;
                }
                Vec3 *f = vfunc_76();
                Vec3 g;
                g.x = f->x;
                g.y = f->y;
                g.z = f->z;
                Unk0206a318C h;
                SpawnKindFlagEffect(&h, this, 0x11e, &g, 0, 0xffff);
                Unk0206a318C i;
                SpawnKindFlagEffect(&i, this, 0x187, &g, 0, 0xffff);
            }
        }
    }
    func_0203d8fc(c);
    if (vfunc_7() == 82) {
        if (mAnimation == 12) {
            s32 f = -vfunc_76()->y << 7 >> 16;
            mUnk_8a = f;
            mUnk_8c |= 2;
            if (f >= -96 && (mUpdateFrames & 15) == 0) {
                s32 g = vfunc_76()->x;
                s32 h = vfunc_76()->z + 0x1000;
                Vec3 i;
                func_020b1468(&i, g, 0, h);
                SpawnEffectPairAt(&i);
                Vec3 j;
                func_020b1468(&j, g - 0x2000, 0, h);
                SpawnEffectPairAt(&j);
                Vec3 k;
                func_020b1468(&k, g + 0x2000, 0, h);
                SpawnEffectPairAt(&k);
            }
        } else {
            mUnk_8c &= ~2;
        }
    }
}

void UnkStruct_020346f0::func_0203dc48(Vec3 *b) {
    s32 c = 0;
    switch (vfunc_7()) {
        case 55:
            c = 100;
            break;
        case 56:
            c = 0x176;
            break;
        case 117:
            c = 0x13f;
            break;
        case 118:
            c = 0x179;
            break;
    }
    if (c != 0) {
        if ((mUpdateFrames & 31) == 0) {
            if (b->x != 0 || b->z != 0) {
                if (vfunc_76()->y == 0) {
                    s32 d = FX_Atan2(b->x, b->z);
                    d = func_0204487c(d + (func_02044ab4(2) != 0 ? 0x1922 : -0x1922));
                    s32 e = func_02044ab4(0x400);
                    Vec3 *f = vfunc_76();
                    Vec3 g;
                    g.x = f->x;
                    g.y = f->y;
                    g.z = f->z;
                    s32 h;
                    if (d >= 0) {
                        h = data_020df688[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        h = -data_020df688[(((-d << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    g.x += -(e * h) >> 12;
                    if (d < 0) {
                        d = -d;
                    }
                    g.z += -(e * data_020df688[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 12;
                    Unk0206a318C i;
                    SpawnKindFlagEffect(&i, this, c, &g, 0, 0xffff);
                }
            }
        }
    } else {
        switch (vfunc_7()) {
            case 72:
            case 73:
                if (vfunc_76()->y == 0) {
                    if ((mUpdateFrames & 15) == 0) {
                        if (b->x != 0 || b->z != 0) {
                            func_02042818();
                        }
                    }
                }
                break;
        }
    }
}

void UnkStruct_020346f0::func_0203db0c(Vec3 *b, int c) {
    s32 d = 0;
    if (vfunc_76()->y == 0) {
        switch (vfunc_7()) {
            case 28:
            case 29:
                d = 1;
                break;
            default:
                if (mKind != 1 && mUnk_65d != 0) {
                    d = 1;
                }
                break;
        }
    }
    if (d != 0 && (c & 7) == 0) {
        if (b->x != 0 || b->z != 0) {
            s32 f = FX_Atan2(b->x, b->z);
            f = func_0204487c(f + (func_02044ab4(2) != 0 ? 0x1922 : -0x1922));
            s32 g = func_02044ab4(0x800);
            Vec3 *h = vfunc_76();
            Vec3 i;
            i.x = h->x;
            i.y = h->y;
            i.z = h->z;
            s32 j;
            if (f >= 0) {
                j = data_020df688[(((f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                j = -data_020df688[(((-f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            i.x += -(g * j) >> 12;
            if (f < 0) {
                f = -f;
            }
            i.z += -(g * data_020df688[(((f << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 12;
            Unk0206a318C k;
            SpawnPlainEffect(&k, this, 0x65, &i, 0, 0, 0xffff);
        }
    }
}

void UnkStruct_020346f0::func_0203daa0() {
    if (mUnk_520.mHidden == 0) {
        s32 b = vfunc_76()->y;
        if (mMoveKind == 20) {
            b = 0;
        } else if (mUnk_4a8 & 0x80) {
            b = 0;
        }
        s32 c = 32 - (b >> 31);
        if (c < 0) {
            c = 0;
        }
        if (c > 32) {
            c = 32;
        }
        if ((u32) c < mUnk_41f) {
            SetShadowAlphaRate(&mUnk_520, c);
        }
    }
}

void UnkStruct_020346f0::func_0203d8fc(int b) {
    mUnk_665 = 0;
    u8 c = mUnk_65d;
    if (c != 0 || b != 0) {
        if (c != 0) {
            mUnk_8c |= 1;
        } else if (mRecord->mUnk_13 == 1) {
            s32 d = GetRampedTerrainHeight(&mUnk_2fc, vfunc_76());
            s32 e = d - (vfunc_76()->y >> 9);
            if (e > 0) {
                mUnk_8a = e;
                mUnk_8c |= 2;
            } else {
                mUnk_8c &= ~2;
            }
            mUnk_8c &= ~1;
        } else {
            mUnk_8c |= 1;
            mUnk_665 = 1;
        }
        mUnk_520.mHidden = 1;
    } else {
        mUnk_8c &= ~2;
        mUnk_8c &= ~1;
        u32 f = mState;
        if (f == 43 || f == 52 || f == 54) {
            mUnk_520.mHidden = 1;
        } else {
            mUnk_520.mHidden = 0;
        }
    }
    if (mUnk_8c & 2) {
        if (IsEffectAlive(&mUnk_554) == 0) {
            SpawnEffectBelow(&mUnk_554);
        }
        if (IsEffectAlive(&mUnk_554) != 0) {
            Vec3 g;
            func_020b1468(&g, 0, mUnk_8a << 9, 0);
            SetEffectOffset(&mUnk_554, &g);
        }
    } else if (IsEffectAlive(&mUnk_554) != 0) {
        StopEffectBySerial(&mUnk_2f8->mUnk_19b0, &mUnk_554);
        Unk0206a318B *g = 0;
        mUnk_554.mUnk_00 = g;
        if (g != 0) {
            mUnk_554.mUnk_04 = g->mUnk_4c;
        } else {
            mUnk_554.mUnk_04 = (s32) g;
        }
    }
}

void UnkStruct_020346f0::func_0203d86c() {
    if (mUnk_65d != 0) {
        mUnk_8c |= 1;
        mUnk_520.mHidden = 1;
    } else {
        mUnk_8c &= ~1;
        if (mMoveKind != 28) {
            mUnk_520.mHidden = 0;
        }
    }
    if (mUnk_65d != 0) {
        if (vfunc_76()->y <= 0) {
            if ((mUpdateFrames & 31) == 0) {
                SetGroundEffect(1);
            }
            SetGroundEffectLevel(mUnk_41f);
        }
    }
}

void UnkStruct_020346f0::func_0203d758() {
    s32 d;
    s32 e;
    s32 f;
    s32 h;
    s32 b;
    for (b = 0; b < mUnk_5f0; b++) {
        Vec3 *c = vfunc_80();
        d = c->x;
        e = c->y;
        f = c->z;
        if (IsEffectAlive(&mUnk_574[b]) != 0) {
            Vec3 g;
            g.x = d;
            g.y = e;
            g.z = f;
            h = func_0204487c(mUnk_5ec + b * (0x6488 / mUnk_5f0));
            s32 i;
            if (h >= 0) {
                i = data_020df688[(((h << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                i = -data_020df688[(((-h << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            g.x += -(i * 0x3000) >> 12;
            if (h < 0) {
                h = -h;
            }
            g.z += -(data_020df688[(((h << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 0x1800) >> 12;
            Unk0206a318C *j = (Unk0206a318C *) ((u8 *) mUnk_574 + b * 8);
            g.y = GetEffectPos(j)->y;
            SetEffectPos(j, &g);
        }
    }
    mUnk_5ec = func_0204487c(mUnk_5ec + 0x8e);
}

void UnkStruct_020346f0::func_0203d708(Vec3 *b) {
    if (mUnk_680 != 0) {
        if (mMoveKind == 18) {
            func_0203d68c();
            return;
        }
        switch (GetIdleAction()) {
            case 8:
                if ((mUpdateFrames & 3) == 0) {
                    AdvanceFade();
                }
                break;
            case 9:
                DecrementActionEffectTimer(this);
                break;
        }
    }
}

void UnkStruct_020346f0::func_0203d68c() {
    if ((mUpdateFrames & 3) == 0) {
        u32 b = mUnk_41f;
        switch (mUnk_680) {
            case 1:
                if (b > 1) {
                    mUnk_41f = b - 1;
                    b = b - 1;
                    SetShadowAlphaRate(&mUnk_520, b);
                }
                if (b <= 1) {
                    mUnk_680 = 2;
                }
                break;
            case 2:
                if (b < 31) {
                    mUnk_41f = b + 1;
                    b = b + 1;
                    SetShadowAlphaRate(&mUnk_520, b);
                }
                if (b >= 31) {
                    mUnk_41f = 30;
                    mUnk_680 = 0;
                }
                break;
        }
    }
}
