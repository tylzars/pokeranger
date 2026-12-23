#include "main/code_02095d48.h"
#include "itcm/code_01ffa148.h"
#include "registers.h"
#include "main/code_020415d8.h"
#include "main/code_02091280.h"
#include "main/code_0203f27c.h"
#include "main/code_020295fc.h"
#include "main/code_0202ac88.h"
#include "main/code_02029284.h"
#include "main/code_02029c5c.h"
#include "main/code_0202ac08.h"
#include "code_020c1504.h"
#include "code_020c1734.h"
#include "main/code_020b6508.h"
#include "main/code_02001afc.h"
#include "code_020c4fd4.h"
#include "code_020c5034.h"

#include "main/code_020621d8.h"
#include "main/code_02026570.h"
#include "main/code_02048acc.h"
#include "main/code_020b132c.h"
#include "main/code_0206facc.h"
#include "main/code_0204307c.h"
#include "main/code_02003260.h"
#include "fixed_arctangent.h"
#include "main/code_0201dba4.h"
#include "main/code_0206fd84.h"
#include "main/code_02007bc4.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02047210.h"

#pragma thumb off

const s32 data_020dd7cc[16] = {
    0, 1, 2, 3, 4, 5, 6, 7, 7, 6, 5, 4, 3, 2, 1, 0,
};
u8 data_020e6460[3][4] = {
    {8, 16, 32, 64},
    {8, 8, 16, 32},
    {16, 32, 32, 64},
};
u8 data_020e646c[3][4] = {
    {8, 16, 32, 64},
    {16, 32, 32, 64},
    {8, 8, 16, 32},
};

extern "C" void func_01ffb280(Pokemon *a) {
    Vec3 *p;
    s32 x, z, h;
    s32 c, d, e, f, b, g;
    s32 i;

    if (a->mCaptureRingVisible != 0 || a->mShrinkRingVisible != 0) {
        reg_G3_MTX_PUSH = 0;
        reg_G3_MTX_MODE = 2;
        p = a->vfunc_08();
        x = p->z;
        h = p->y;
        z = a->mRecord->mUnk_24->mUnk_07;
        i = h + (z << 9);
        reg_G3_MTX_TRANS = p->x;
        reg_G3_MTX_TRANS = i;
        reg_G3_MTX_TRANS = x;
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_POLYGON_ATTR = 0x120000c0 | ((data_020dd7cc[a->mUpdateFrames & 15] * 2 + 4) << 16);
        c = (a->mRecord->mUnk_24->mUnk_06 << 9) * a->mRingScale >> 12;
        d = 0;
        if (a->func_0200234c() != 0) {
            e = 0x421f;
        } else if (a->mShrinkRingVisible == 0) {
            e = 0x3ff;
        } else {
            e = 0x7e10;
        }
        reg_G3_BEGIN_VTXS = 0;
        b = -c;
        for (f = 0; f < 32; f++) {
            reg_G3_COLOR = 0x7fff;
            g = ((d & 0xffff) >> 4) * 2;
            reg_G3_VTX_16 = 0;
            reg_G3_VTX_16 = 0;
            reg_G3_COLOR = e;
            d += 0x800;
            reg_G3_VTX_XY = (u16) (b * gSinCosTable[g] * 16 >> 16) | ((u16) (c * gSinCosTable[g + 1] * 16 >> 16) << 16);
            g = ((d & 0xffff) >> 4) * 2;
            reg_G3_VTX_XY = (u16) (b * gSinCosTable[g] * 16 >> 16) | ((u16) (c * gSinCosTable[g + 1] * 16 >> 16) << 16);
        }
        reg_G3_END_VTXS = 0;
        reg_G3_MTX_POP = 1;
    }
}

struct Unk01ffb1d4A {
    s32 mUnk_00[3];
};
extern "C" void func_01ffb1d4(Pokemon *a) {
    Vec3 v;
    s32 b, c;

    if ((a->mCharacterFlags & 0x10) != 0 && a->mHiddenInObject == 0) {
        *(Unk01ffb1d4A *) &v = *(Unk01ffb1d4A *) a->vfunc_08();
        b = a->mRecord->mUnk_24->mUnk_04;
        c = a->mRecord->mUnk_24->mUnk_05;
        if ((u32) a->GetFacing() >= 2) {
            b = -b;
        }
        b += a->mAnim.mOffsetX >> 8;
        v.y = 0;
        v.x += b << 9;
        v.z += c << 9;
        a->mShadow.mPosition = v;
        DrawShadowQuad(&a->mShadow);
    }
}

extern "C" void func_01ffaf24(Obj *a, s32 b) {
    ObjDescStreamView *p;
    ObjStreamFrame *q;
    ObjStreamTiles *r;
    u32 *buf;
    s32 n, off, i, d;
    ObjStreamPart *e;
    s32 x, y, j, k, idx;
    u32 *w;
    s32 t, m;

    p = (ObjDescStreamView *) a->mDesc;
    buf = 0;
    n = 0;
    off = 0;
    q = *p->mFrameTable + b;
    r = *p->mTiles;
    d = q->mCount;
    for (i = 0; i < d; i++) {
        e = &q->mParts[i];
        if (e->mSizeShiftT == 3) {
            x = 8;
        } else if (e->mSizeShiftT != 0) {
            x = e->mSizeShiftT << 1;
        } else {
            x = 1;
        }
        if (e->mSizeShiftS == 3) {
            y = 8;
        } else if (e->mSizeShiftS != 0) {
            y = e->mSizeShiftS << 1;
        } else {
            y = 1;
        }
        for (j = 0; j < x; j++) {
            k = 0;
            t = y * (j * 8);
            for (; k < y; k++) {
                idx = k + t;
                w = TakeStagingWords(8);
                if (buf == 0) {
                    buf = w;
                }
                if (w == gStagingWords && n != 0) {
                    n <<= 2;
                    DC_FlushRange(buf, n);
                    if ((a->mFlags & OBJ_FLAG_SUB_SCREEN) != 0) {
                        QueueCallFourArgs(gCallQueue, 150, (s32) GXS_LoadOBJ, (s32) buf,
                                          off + a->mCharsVram->mBlock->mStart, n);
                    } else {
                        QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) buf,
                                          off + a->mCharsVram->mBlock->mStart, n);
                    }
                    off += n;
                    n = 0;
                    buf = w;
                }
                for (m = 0; m < 8; m++) {
                    n++;
                    w[m] = r[e->mTileIndex].mWords[idx];
                    idx += y;
                }
            }
        }
    }
    n <<= 2;
    DC_FlushRange(buf, n);
    if ((a->mFlags & OBJ_FLAG_SUB_SCREEN) != 0) {
        QueueCallFourArgs(gCallQueue, 150, (s32) GXS_LoadOBJ, (s32) buf, off + a->mCharsVram->mBlock->mStart, n);
    } else {
        QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) buf, off + a->mCharsVram->mBlock->mStart, n);
    }
}

static inline void func_01ffabfc_inline(ObjEntry *o, u32 x, u32 y, u32 p, u32 m, u32 z, u32 s, u32 w, u32 u, u32 t,
                                        u32 f) {
    if (s == 0x100 || s == 0x300) {
        o->mUnk_00_w = s | (w | ((f << 25) | (y & 0xff) | (m << 10) | (z << 12)) | ((x & 0x1ff) << 16));
    } else {
        o->mUnk_00_w = s | (w | ((y & 0xff) | (m << 10) | (z << 12)) | ((x & 0x1ff) << 16));
    }
    o->mAttr2 = u | (p << 10) | (t << 12);
}

extern "C" void func_01ffabfc(Obj *a) {
    s32 u;
    s32 t;
    u32 g;
    ObjStreamPart *e;
    s32 f2;
    s32 cnt;
    ObjStreamFrame *q;
    s32 w;
    s32 f1;
    s32 y;
    s32 k;
    s32 s;
    s32 i;
    s32 idx;
    s32 x;
    ObjEntry *o;

    idx = a->mAnim.mCellIndex;
    cnt = (*((ObjDescStreamView *) a->mDesc)->mFrameTable)[idx].mCount;
    switch (a->mFlags & 2) {
        default:
            f1 = 1;
            break;
        case 0:
            f1 = 0;
            break;
    }
    f2 = a->mMatrixIndex;
    if (f2 == -1) {
        f2 = 0;
    }
    q = &(*((ObjDescStreamView *) a->mDesc)->mFrameTable)[idx];
    k = 0;
    if ((a->mFlags & OBJ_FLAG_REVERSE_PARTS) != 0) {
        for (i = 0; i < cnt; i++) {
            e = &q->mParts[i];
            if (e->mSizeShiftT == 3) {
                x = 8;
            } else if (e->mSizeShiftT != 0) {
                x = e->mSizeShiftT << 1;
            } else {
                x = 1;
            }
            if (e->mSizeShiftS == 3) {
                y = 8;
            } else if (e->mSizeShiftS != 0) {
                y = e->mSizeShiftS << 1;
            } else {
                y = 1;
            }
            k += x * y;
        }
    }
    for (i = 0; i < cnt; i++) {
        if (a->mPaletteVram == 0) {
            g = 0;
        } else {
            g = (u32) a->mPaletteVram->mEntry->mBlock->mStart / (a->mPaletteVram->mEntry->mColorCount << 1);
        }
        o = TakeObjOamEntry(a);
        if ((a->mFlags & OBJ_FLAG_REVERSE_PARTS) != 0) {
            e = &q->mParts[cnt - 1 - i];
        } else {
            e = &q->mParts[i];
        }
        if (e->mSizeShiftT == 3) {
            x = 8;
        } else if (e->mSizeShiftT != 0) {
            x = e->mSizeShiftT << 1;
        } else {
            x = 1;
        }
        if (e->mSizeShiftS == 3) {
            y = 8;
        } else if (e->mSizeShiftS != 0) {
            y = e->mSizeShiftS << 1;
        } else {
            y = 1;
        }
        s = *(u32 *) &a->mAttrBits;
        if (s != 0x100 && s != 0x300) {
            switch (e->mFlipBits & 3) {
                case 1:
                    s = 0x10000000;
                    break;
                case 2:
                    s = 0x20000000;
                    break;
                case 3:
                    s = 0x30000000;
                    break;
                default:
                    s = *(u32 *) &a->mAttrBits;
                    break;
            }
        } else {
            s = a->mAttrBits;
        }
        if ((a->mFlags & OBJ_FLAG_REVERSE_PARTS) != 0) {
            k -= x * y;
        }
        t = a->mPaletteOffset + (g + ((u32) e->mPaletteByteOffset >> 5));
        u = k + ((u32) a->mCharsVram->mBlock->mStart >> 5);
        w = GetObjSizeBits(e->mSizeShiftS, e->mSizeShiftT);
        s32 n = e->mY + a->mY;
        s32 p = e->mX + a->mX;
        func_01ffabfc_inline(o, p + (a->mAnim.mOffsetX >> 8), n + (a->mAnim.mOffsetY >> 8), a->mUnk_2c, a->mUnk_2e, f1,
                             s, w, u, t, f2);
        if ((a->mFlags & OBJ_FLAG_REVERSE_PARTS) == 0) {
            k += x * y;
        }
    }
}

extern "C" void func_01ffa804(Obj *a) {
    ObjPartAttr *e;
    s32 n1;
    ObjEntry *o;
    s16 x, y;
    s32 f1, g, i, v, r, y2, x2;
    ObjMatrix *c;
    s32 k;
    s32 f2;
    u32 q1;
    s32 s;
    u32 w;
    float f3, f4, z1, z2;
    u8 b1, b2, b3;

    q1 = a->mFlags;
    k = a->mAnim.mCellIndex;
    n1 = (*((ObjDescFrameView *) a->mDesc)->mFrameTable)[k].mCount;
    switch (q1 & 2) {
        default:
            f1 = 1;
            break;
        case 0:
            f1 = 0;
            break;
    }
    f2 = a->mMatrixIndex;
    if (f2 == -1) {
        f2 = 0;
    }
    e = (*((ObjDescFrameView *) a->mDesc)->mFrameTable)[k].mParts;
    if (a->mCharsVram != 0) {
        w = a->mCharsVram->mBlock->mStart;
    } else {
        w = 0;
    }
    if (a->mPaletteVram == 0) {
        g = 0;
    } else {
        g = (u32) a->mPaletteVram->mEntry->mBlock->mStart / (a->mPaletteVram->mEntry->mColorCount << 1);
    }
    if ((q1 & OBJ_FLAG_REVERSE_PARTS) != 0) {
        e = (ObjPartAttr *) ((u16 *) e + (n1 - 1) * 3);
    }
    z1 = 0;
    z2 = 0;
    for (i = 0; i < n1; i++) {
        o = TakeObjOamEntry(a);
        x = 0;
        y = x;
        if (a->mMatrixIndex != -1) {
            c = &GetObjMgr(a)->mUnk_0008[a->mMatrixIndex];
            v = c->mEntries[0].mMatrixElement << 4;
            r = c->mEntries[3].mMatrixElement << 4;
            if ((e->mAttr0 & 0x80) != 0) {
                y2 = (e->mAttr0 & 0xff) - 0x100;
            } else {
                y2 = e->mAttr0 & 0xff;
            }
            if ((e->mAttr1 & 0x100) != 0) {
                x2 = (e->mAttr1 & 0x1ff) - 0x200;
            } else {
                x2 = e->mAttr1 & 0x1ff;
            }
            b1 = (e->mAttr0 & 0xc000) >> 14;
            b2 = (e->mAttr1 & 0xc000) >> 14;
            x2 = x2 + (data_020e646c[b1][b2] >> 1);
            y2 = y2 + (data_020e6460[b1][b2] >> 1);
            if (x2 != 0) {
                f3 = (float) (x2 * (v - 0x1000)) / (float) v;
                if (f3 >= z1) {
                    x = (s32) (1.0f + f3);
                } else {
                    x = (s32) (f3 - 1.0f);
                }
            }
            if (y2 != 0) {
                f4 = (float) (y2 * (r - 0x1000)) / (float) r;
                if (f4 >= z2) {
                    y = (s32) (1.0f + f4);
                } else {
                    y = (s32) (f4 - 1.0f);
                }
            }
        }
        s32 n = a->mY + ((e->mAttr0 & 0xff) - y);
        o->mAttr0 = (e->mAttr0 & 0xff00) | ((n + (a->mAnim.mOffsetY >> 8)) & 0xff);
        s32 p = a->mX + ((e->mAttr1 & 0x1ff) - x);
        o->mAttr1 = (e->mAttr1 & 0xfe00) | ((p + (a->mAnim.mOffsetX >> 8)) & 0x1ff);
        o->mAttr2 = e->mAttr2 & 0xf3ff;
        o->mAttr2 += (w >> 5) | ((g + a->mPaletteOffset) << 12);
        if ((a->mFlags & OBJ_FLAG_REVERSE_PARTS) != 0) {
            e--;
        } else {
            e++;
        }
        if (f1 != 0) {
            o->mUnk_00_w |= 0x1000;
        } else {
            o->mUnk_00_w &= ~0x1000;
        }
        o->mAttr2 = (o->mAttr2 & ~0xc00) | (a->mUnk_2c << 10);
        b3 = a->mUnk_2e;
        if (b3 != 0) {
            o->mUnk_00_w = (o->mUnk_00_w & ~0xc00) | (b3 << 10);
        }
        if (*(u32 *) &a->mAttrBits == 0x100 || *(u32 *) &a->mAttrBits == 0x300) {
            s = a->mAttrBits;
            if (s != 0x100 && s != 0x300) {
                o->mUnk_00_w = (o->mUnk_00_w & 0xc1fffcff) | s;
            } else {
                o->mUnk_00_w = ((o->mUnk_00_w & 0xc1fffcff) | s) | (f2 << 25);
            }
        }
    }
}

extern "C" s32 func_01ffa668(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h) {
    s32 i;
    s32 j;
    s32 l;
    s32 k;
    s32 m;
    s32 n;
    s32 o;
    s32 p;
    s32 q;

    i = c - a;
    j = d - b;
    if (i == 0 && j == 0) {
        return 0;
    }
    k = f - b;
    l = e - a;
    m = g - c;
    n = h - d;
    o = i * k - j * l;
    p = i * n - j * m;
    p = p < 0 ? -1 : 1;
    q = o < 0 ? -1 : 1;
    if (q != p) {
        s32 r, t, u, v;

        r = e - c;
        t = f - d;
        u = g - e;
        v = h - f;
        if (u == 0 && v == 0) {
            return 0;
        }
        o = u * k - v * l;
        p = u * t - v * r;
        p = p < 0 ? -1 : 1;
        o = o < 0 ? -1 : 1;
        if (o != p) {
            return 1;
        }
    } else if (j == 0 && k == 0 && n == 0) {
        if (a < c) {
            o = a;
            p = c;
        } else {
            o = c;
            p = a;
        }
        if ((e > o && e < p) || (g > o && g < p)) {
            return 1;
        }
    } else if (i == 0 && l == 0 && m == 0) {
        if (b < d) {
            o = b;
            p = d;
        } else {
            o = d;
            p = b;
        }
        if ((f > o && f < p) || (h > o && h < p)) {
            return 1;
        }
    }
    return 0;
}

extern "C" s32 func_01ffa4f4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 *i, s32 *j) {
    s32 k, l, m, n, o, p, q, r, t;

    k = c - a;
    l = d - b;
    m = g - e;
    n = h - f;
    o = e - a;
    p = f - b;
    if (k == 0 && l == 0) {
        return 0;
    }
    if (m == 0 && n == 0) {
        return 0;
    }
    q = n << 12;
    r = m << 12;
    t = FX_Sqrt((s32) (((s64) r * r + 0x800) >> 12) + (s32) (((s64) q * q + 0x800) >> 12));
    r = DivideFixed(r, t);
    q = DivideFixed(q, t);
    t = DivideFixed((s32) (((s64) (l << 12) * (o << 12) + 0x800) >> 12) -
                        (s32) (((s64) (k << 12) * (p << 12) + 0x800) >> 12),
                    (s32) (((s64) (k << 12) * q + 0x800) >> 12) - (s32) (((s64) (l << 12) * r + 0x800) >> 12));
    *i = e + ((s32) (((s64) r * t + 0x800) >> 12) >> 12);
    *j = f + ((s32) (((s64) q * t + 0x800) >> 12) >> 12);
    return 1;
}

static inline Vec3 func_01ffa148_inline() {
    Vec3 u;
    if (data_020f44bc->mUnk_6f2c != 0) {
        return data_020f44bc->mUnk_6f2c->mUnk_19ec;
    }
    u.z = 0;
    u.y = 0;
    u.x = 0;
    return u;
}

extern "C" void func_01ffa148(CaptureLine *a, Pokemon *b) {
    Vec3 w, q;
    Vec3 *p;
    u8 ty;
    s32 u2, u3;
    s16 cx, cy;
    s32 sx, sy;
    s32 aa;
    s32 c, d, g, j, k, l, m, n, o, r, s, t, ab;
    s16 h, i, x, y;
    s32 dx, dy;
    s32 u0, u1;
    s32 x2, y2;

    c = a->mUnk_4c78;
    ty = b->IgnoresLoops() == 1 ? 8 : 7;
    const Vec3 &v = func_01ffa148_inline();
    u0 = v.x;
    u1 = v.z;
    p = b->vfunc_4();
    w.x = p->x;
    w.y = p->y;
    w.z = p->z;
    d = ((w.x - u0 - 0x1000) >> 9) - 0x80;
    g = ((w.z - w.y - u1 - 0x600) >> 9) - 0x60;
    h = d << 5;
    i = g << 5;
    j = 0;
    l = 0x10000;
    for (k = 1; k <= a->mUnk_4c14[c].mUnk_00; k++) {
        m = j + a->mUnk_1014[c][k].mUnk_14;
        if (m >= 0x10000) {
            x = (a->mUnk_1014[c][k - 1].mUnk_00_s - 0x80) << 5;
            y = (a->mUnk_1014[c][k - 1].mUnk_02_s - 0x60) << 5;
            dx = x - (s16) ((a->mUnk_1014[c][k].mUnk_00_s - 0x80) << 5);
            dy = y - (s16) ((a->mUnk_1014[c][k].mUnk_02_s - 0x60) << 5);
            n = j;
            j = m;
            o = l;
            r = x << 12;
            s = y << 12;
            t = FX_Atan2Idx(dx, dy) >> 4;
            u2 = -(gSinCosTable[t * 2] << 5);
            u3 = -(gSinCosTable[t * 2 + 1] << 5);
            while (n <= m) {
                n += 0x1000;
                r += u2;
                s += u3;
                if (n >= o) {
                    cx = r >> 12;
                    cy = s >> 12;
                    j -= 0x10000;
                    sx = cx - h;
                    sy = cy - i;
                    o += 0x10000;
                    aa = (u16) (FX_Sqrt((sx * sx + sy * sy) << 2) << 4 >> 16);
                    ab = FX_Atan2Idx(sx, sy) >> 4;
                    if (func_02026608(a, ty, cx, cy, -(gSinCosTable[ab * 2] >> 5), -(gSinCosTable[ab * 2 + 1] >> 5),
                                      aa >> 2) == -1) {
                        break;
                    }
                }
            }
        } else {
            j = m;
        }
    }
    if (b->IgnoresLoops() == 0) {
        func_02062d74(&data_020f4724->mUnk_0b4, &x2, &y2);
        x2 = u0 + ((x2 + 8) << 9);
        y2 = u1 + ((y2 + 3) << 9);
        SetVec(&q, x2, 0, y2);
        ((UnkStruct_0206facc *) &a->mUnk_01f8)->func_0206facc(&w, &q);
    }
}
