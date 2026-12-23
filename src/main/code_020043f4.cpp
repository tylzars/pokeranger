#include "main/code_020043f4.h"
#include "main/code_02040018.h"
#include "main/code_01ff8000.h"
#include "main/code_02003260.h"
#include "main/code_02005214.h"
#include "main/code_02006fc8.h"
#include "main/code_02007010.h"
#include "main/code_020071b0.h"
#include "main/code_02047210.h"
#include "main/code_02040018.h"
#include "main/code_02002398.h"
#include "main/code_02007bc4.h"
#include "main/code_02005fe8.h"

#pragma thumb on

void Character::func_02004718() {
    mUnk_39c.x = mUnk_384.x + mBodyOffsetX;
    mUnk_39c.y = mUnk_384.y + mBodyOffsetY;
    mUnk_39c.z = mUnk_384.z + mBodyOffsetZ;
}

void Character::func_0200465c() {
    mUnk_390.x = mUnk_384.x;
    mUnk_390.y = mUnk_384.y;
    mUnk_390.z = mUnk_384.z;
    mUnk_3b4.x += mUnk_3c0;
    mUnk_3b4.y += mUnk_3c4;
    mUnk_3b4.z += mUnk_3c8;
    mUnk_3c8 = 0;
    mUnk_3c4 = mUnk_3c8;
    mUnk_3c0 = mUnk_3c4;
    mUnk_384.x += mUnk_3b4.x;
    mUnk_384.y += mUnk_3b4.y;
    mUnk_384.z += mUnk_3b4.z;
}

void Character::func_020045d4() {
    Billboard *s;
    s32 a;
    u32 b;
    if ((mCharacterFlags & 0x400) != 0) {
        if (func_02002290() != 3 && func_02002290() != 4 && mUnk_3f0 == 0) {
            b = mFacing;
            a = func_02005214(b, func_020024a0(), mUnk_404);
            if (a != mFacing) {
                func_02003d04((Unk02003260A *) this, a, 0);
            }
        }
        s = (Billboard *) ((u8 *) this + 8);
        AdvanceBillboardAnim(s);
        func_02006c08(this);
    }
}

void Character::func_020045c0() {
    SetBillboardPosition((u8 *) this + 8, &mUnk_384);
}

void Character::func_0200455c() {
    if ((mCharacterFlags & 0xe000) == 0) {
        SetZSortPolygonAttr((ZSort *) ((u8 *) this + 8), 0, 0, 3, 0, mAlpha, 0);
        SetBillboardColor((u8 *) this + 8, 0x7fff);
        DrawOrAddZSort((u8 *) this + 8, vfunc_08()->z, 3);
    }
}

s32 func_0200446c(Character *a) {
    u32 f = a->mCharacterFlags;
    s32 k;
    if ((f & 0x80) != 0) {
        return GetVramPaletteOffset(&data_020f1884->mUnk_94[2]);
    }
    if ((f & 0x100) != 0) {
        return GetVramPaletteOffset(&data_020f1884->mUnk_94[3]);
    }
    if ((f & 0x20) != 0) {
        k = a->func_02002294();
        if (k == 4 || k == 0) {
            return GetVramPaletteOffset(&data_020f1884->mUnk_94[1]);
        }
        if (k == 5) {
            return GetVramPaletteOffset(&data_020f1884->mUnk_94[3]);
        }
        if (k == 6) {
            return GetVramPaletteOffset(&data_020f1884->mUnk_94[3]);
        }
        if (k == 2) {
            return GetVramPaletteOffset(&data_020f1884->mUnk_94[3]);
        }
        if ((a->mCharacterFlags & 0x80000) != 0) {
            return GetVramPaletteOffset(&data_020f1884->mUnk_94[3]);
        }
        return GetVramPaletteOffset(&data_020f1884->mUnk_94[0]);
    }
    if ((f & 0x40) != 0) {
        return GetVramPaletteOffset(&data_020f1884->mUnk_94[1]);
    }
    if ((f & 0x200) != 0) {
        return GetVramPaletteOffset(&data_020f1884->mUnk_94[4]);
    }
    return 0;
}

s32 Character::func_020043f4(Vec3 *a, s32 b) {
    if (MapAccess::mUnk_00 != 0) {
        Vec3 v = *a;
        Vec3 p;
        Vec3 q;
        if (b > 0) {
            p.x = v.x + b;
            p.y = v.y;
            p.z = v.z + b;
            q.x = v.x - b;
            q.y = v.y;
            q.z = v.z - b;
        } else {
            p.x = v.x + 0x3000;
            p.y = v.y;
            p.z = v.z + 0x3000;
            q.x = v.x - 0x3000;
            q.y = v.y;
            q.z = v.z - 0x3000;
        }
        if (func_0204fe18(MapAccess::mUnk_00, &p, &q) == 0) {
            return 0;
        }
    }
    return 1;
}
