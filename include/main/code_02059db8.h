#pragma once

#include "types.h"
#include "main/code_02003260.h"
#include "main/code_02040018.h"
#include "main/code_0201c184.h"
#include "main/code_0205b6a0.h"
#include "main/code_0205a898.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"
#define SPAWN_RESPAWN_FRAMES 0x708

struct Unk02059db8H {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s16 mUnk_10;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ Unk0201c184 mUnk_20;
    /* 2c */ Unk0201c184 mUnk_2c;
    /* 38 */ Unk0201c184 mUnk_38;
    /* 44 */ Unk0201c184 mUnk_44;
};

struct Unk02059db8K {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 mUnk_03;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ u32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
};

struct Unk02059db8I {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 mUnk_06;
    /* 07 */ u8 mUnk_07;
    /* 08 */ Unk02059db8K mUnk_08[36];
};

struct Unk02059db8B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ s16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 pad_1c[0x8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ Unk0201c184 mUnk_2c;
    /* 38 */ Unk0201c184 mUnk_38;
    /* 44 */ Unk0201c184 mUnk_44;
    /* 50 */ Unk0201c184 mUnk_50;
};

struct Unk02059db8 {
    /* 00 */ Unk02059db8H *mUnk_00;
    /* 04 */ Unk02059db8B *mUnk_04;
    /* 08 */ u8 pad_08[0x4];
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ s16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u8 pad_1a[0x2];
    /* 1c */ Unk02003260G mUnk_1c;
};

struct Unk02059db8F {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 pad_09[0x3];
};

struct Unk02059db8D {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 mUnk_0a;
    /* 0b */ u8 mUnk_0b;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ Unk02059db8F *mUnk_10;
};

struct MapScreenPoint {
    /* 00 */ s32 mX;
    /* 04 */ s32 mY;
};

struct Unk02059db8J {
    /* 00 */ Unk02059db8D *mUnk_00;
    /* 04 */ u32 mUnk_04;
};

struct Unk02059db8E {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u8 mUnk_06[0x2];
    /* 08 */ Unk02059db8I mUnk_08;
    /* 250 */ Unk02059db8D *mUnk_250;
    /* 254 */ Unk02059db8 *mUnk_254;
    /* 258 */ u32 mUnk_258;
    /* 25c */ u32 mUnk_25c;
    /* 260 */ u32 mUnk_260;
    /* 264 */ Unk02059db8 *mUnk_264;
    /* 268 */ u16 mUnk_268;
    /* 26a */ u8 mUnk_26a[0x2];
    /* 26c */ Unk02059db8H *mUnk_26c;
    /* 270 */ s32 mUnk_270;
    /* 274 */ Unk02059db8B *mUnk_274;
    /* 278 */ s32 mUnk_278;
};

void func_02059db8(Unk02059db8 *slot, Unk02059db8E *manager, Unk02040018E *map, s32 ignoreScreen, u8 force);

static inline void func_02059db8_inline4(Vec3 *vec, const Vec3 *subtracted) {
    Vec3 copy;
    copy.x = subtracted->x;
    copy.y = subtracted->y;
    copy.z = subtracted->z;
    func_020b141c(vec, &copy);
}

static inline s32 IsNearAnyPlayer(const Vec3 *pos) {
    s32 i;
    s32 playerCount = data_020f18ac->mUnk_56e2;
    for (i = 0; i < playerCount; i++) {
        Vec3 offset;
        offset = func_0205b12c(i);
        func_02059db8_inline4(&offset, pos);
        s32 distance = offset.x;
        if (distance < 0) {
            distance = -distance;
        }
        if (distance < 0x40000) {
            distance = offset.z;
            if (distance < 0) {
                distance = -distance;
            }
            if (distance < 0x40000) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

static inline s32 IsNearAnyPlayerWrapper(const Vec3 *pos) {
    return IsNearAnyPlayer(pos);
}

static inline s32 IsNearAnyPlayerOuterWrapper(const Vec3 *pos) {
    return IsNearAnyPlayerWrapper(pos);
}

static inline MapScreenPoint MapToScreenPoint(Unk02040018E *map, s32 x, s32 y, s32 z) {
    MapScreenPoint point;
    s32 screenY = (z - map->mUnk_1a10.z - map->mUnk_19ec.z) >> 9;
    screenY -= (y - map->mUnk_1a10.y - map->mUnk_19ec.y) >> 9;
    point.mX = ((x - map->mUnk_1a10.x - map->mUnk_19ec.x) >> 9) + 128;
    point.mY = screenY + 96;
    return point;
}

static inline BOOL IsPointNearScreen(const MapScreenPoint &point) {
    if (point.mX < -64 || point.mX > 320 || point.mY < -64 || point.mY > 256) {
        return FALSE;
    }
    return TRUE;
}

static inline s32 IsXyzNearScreen(Unk02040018E *map, s32 x, s32 y, s32 z) {
    if (map != NULL) {
        return IsPointNearScreen(MapToScreenPoint(map, x, y, z));
    }
    return FALSE;
}

static inline s32 IsVecNearScreen(Unk02040018E *map, const Vec3 *pos) {
    if (map != NULL) {
        return IsPointNearScreen(MapToScreenPoint(map, pos->x, pos->y, pos->z));
    }
    return FALSE;
}
