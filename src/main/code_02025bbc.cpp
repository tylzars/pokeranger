#include "main/code_02025bbc.h"
#include "main/code_02026570.h"
#include "main/code_020b2bd4.h"
#include "main/code_02003260.h"
#include "main/code_0206a390.h"
#include "main/code_02007048.h"
#include "main/code_0204307c.h"
#include "main/code_02020478.h"
#include "fixed_vector_math.h"
#include "fixed_arctangent.h"
#include "code_020c1504.h"
#include "code_020c1b28.h"
#include "main/code_02007818.h"
#include "main/code_02047210.h"

#pragma thumb off

void func_020261d0(CaptureLine *a) {
    s32 i;
    s32 j;
    s32 k;
    Unk0206a318C p;
    Unk0206a318C q;
    Vec3 v;
    LineCharacter *r;
    LineCharacter *u;
    func_0202601c(a);
    if (a->mUnk_4c94 != 0) {
        v = a->mUnk_4cac;
        SetEffectHandle(&p, SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0xbb, 0, &v, 0, 0, 0xffff, 0, 0, 6));
        SetEffectHandle(&q, SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0xbc, 0, &v, 0, 0, 0xffff, 0, 0, 6));
        for (i = 0; i < a->mUnk_4c94; i++) {
            data_020f44bc->mUnk_6f2c->vfunc_61();
        }
        if (data_020f44bc->mUnk_6f2c != 0) {
            data_020f44bc->mUnk_6f2c->vfunc_70(2);
        }
    } else {
        data_020f44bc->mUnk_6f2c->vfunc_60();
    }
    func_02025bbc(a);
    for (j = 0; j < 10; j++) {
        r = &a->mUnk_4cb8[j];
        if (IsCharacterHandleValid(r) != 0) {
            UnkStruct_020346f0 *x;
            if (IsCharacterHandleValid(r) != 0) {
                x = (UnkStruct_020346f0 *) r->mCharacter.mUnk_00;
            } else {
                x = 0;
            }
            x->ReactToLineBreak();
            x->ResetCaptureCount();
            SetCharacterHandle(&r->mCharacter, 0);
        }
    }
    for (k = 0; k < 10; k++) {
        u = &a->mUnk_4d30[k];
        if (IsCharacterHandleValid(u) != 0) {
            SetCharacterHandle(&u->mCharacter, 0);
        }
    }
    func_02020478(a);
    a->mUnk_55cc.mUnk_84 |= 1;
    a->mUnk_5888.mUnk_84 |= 1;
    a->mUnk_1008 = 0;
    a->mUnk_1000 = -1;
}

void func_0202601c(CaptureLine *a) {
    s32 j = 4;
    s16 x;
    s16 y;
    s32 i;
    if (a->mUnk_4c94 > 0) {
        if (a->mUnk_4c94 <= 4) {
            j = 5;
        } else {
            j = 6;
        }
    }
    x = (s16) ((a->mUnk_4ca0.x - 128) << 5);
    y = (s16) ((a->mUnk_4ca0.z - 96) << 5);
    for (i = 0; i < 32; i++) {
        s32 e;
        s16 f;
        s32 g;
        s32 h;
        RandomState *p = &data_020f44bc->mUnk_04;
        s32 k = RandomBelow(p, 0x6488);
        RandomState *q;
        if (k >= 0) {
            e = gSinCosTable[(((k << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            e = -gSinCosTable[(((-k << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        e *= RandomBelow(p, 20) + 20;
        f = (s16) (e >> 12);
        q = &data_020f44bc->mUnk_04;
        h = RandomBelow(q, 0x6488);
        h = (h < 0) ? -h : h;
        g = RandomBelow(q, 20);
        h = gSinCosTable[(((h << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
        h *= g + 20;
        if (func_02026608(a, j, x, y, f, (s16) (h >> 12), 0) == -1) {
            break;
        }
    }
}

void func_02025bbc(CaptureLine *a) {
    s32 j = 0;
    s32 z = 0;
    s32 i;
    for (i = 1; i <= a->mUnk_1000; i++) {
        s32 k = j + a->mUnk_0400[i].mUnk_14;
        if (k >= 0x4000) {
            s32 t = j;
            j = k;
            s32 u = 0x4000;
            s32 l = (s16) ((a->mUnk_0400[i - 1].mUnk_00_s - 128) << 5);
            s32 m = (s16) ((a->mUnk_0400[i - 1].mUnk_02_s - 96) << 5);
            s32 m1 = (s16) ((a->mUnk_0400[i].mUnk_00_s - 128) << 5);
            s32 m2 = (s16) ((a->mUnk_0400[i].mUnk_02_s - 96) << 5);
            s32 n = FX_Atan2(l - m1, m - m2);
            s32 o;
            if (n >= 0) {
                o = gSinCosTable[(((n << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                o = -gSinCosTable[(((-n << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            s32 p = -(o << 5);
            s32 q = -(gSinCosTable[((((n < 0 ? -n : n) << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] << 5);
            s32 x = l << 12;
            s32 y = m << 12;
            n += 0x1922;
            if ((n < 0 ? -n : n) >= 0x6488) {
                n = n % 0x6488;
            }
            if (n > 0x3244) {
                n -= 0x6488;
            }
            if (n <= -0x3244) {
                n += 0x6488;
            }
            s32 f;
            if (n >= 0) {
                f = gSinCosTable[(((n << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                f = -gSinCosTable[(((-n << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            s32 r = -(f << 14) >> 12;
            if (n < 0) {
                n = -n;
            }
            s32 s = -(gSinCosTable[(((n << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] << 14) >> 12;
            s32 v = 1;
            if (a->mUnk_4c94 > 0) {
                if (a->mUnk_4c94 <= 4) {
                    v = 2;
                } else {
                    v = 3;
                }
            }
            s32 c0 = s << 3 >> 12;
            s32 c1 = r << 3 >> 12;
            s32 c2 = -s << 3 >> 12;
            s32 c3 = -r << 3 >> 12;
            while (t <= k) {
                t += 0x1000;
                x += p;
                y += q;
                if (t >= u) {
                    u += 0x4000;
                    j -= 0x4000;
                    s32 w = a->mUnk_4ca0.x - ((x >> 17) + 128);
                    s32 b = a->mUnk_4ca0.z - ((y >> 17) + 96);
                    u8 c = (u16) (FX_Sqrt((w * w + b * b) << 12) >> 12) >> 3;
                    if (z != 0) {
                        if (func_02026608(a, v, (s16) (x + r >> 12), (s16) (y + s >> 12), (s16) c1, (s16) c0, c) ==
                            -1) {
                            break;
                        }
                    } else {
                        if (func_02026608(a, v, (s16) (x - r >> 12), (s16) (y - s >> 12), (s16) c3, (s16) c2, c) ==
                            -1) {
                            break;
                        }
                    }
                    if (z == 0) {
                        z = 1;
                    } else {
                        z = 0;
                    }
                }
            }
        } else {
            j = k;
        }
    }
}
