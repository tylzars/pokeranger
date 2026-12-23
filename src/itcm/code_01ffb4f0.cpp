#include "itcm/code_01ffb4f0.h"
#include "main/code_02053f70.h"
#include "main/code_0201d5c4.h"
#include "main/code_020b6508.h"
#include "main/code_02055b20.h"
#include "main/code_0201cf50.h"
#include "main/code_020586a8.h"
#include "main/code_02003260.h"
#include "main/code_02048acc.h"
#include "main/code_02057214.h"
#include "itcm/code_01ffe218.h"
#include "main/code_02008c90.h"
#include "main/code_020b132c.h"
#include "main/code_02057214.h"
#include "main/code_020b0be8.h"
#include "matrix_2x2_identity.h"
#include "fixed_vector_math.h"
#include "fixed_vector_math_4.h"
#include "registers.h"

#pragma thumb off

static inline s32 ComputeAbs(s32 x) {
    return x < 0 ? -x : x;
}

static inline s32 GetBgCellTiles(const Unk02096248C *info) {
    return info->mUnk_28;
}

extern "C" Unk01ffc46cA func_01ffc46c(void *probeArg) {
    Unk02058450E *probe = (Unk02058450E *) probeArg;
    Vec3 normal;
    s32 length;
    s32 scale;
    VEC_Subtract(&probe->mUnk_18, &probe->mUnk_24, &normal);
    length = VEC_Mag(&normal);
    if (length == 0) {
        normal.x = normal.y = normal.z = 0;
    } else {
        scale = FX_DivS32(0x1000000, length);
        normal.x = MUL_FIXED12_ROUNDED(normal.x, scale);
        normal.y = MUL_FIXED12_ROUNDED(normal.y, scale);
        normal.z = MUL_FIXED12_ROUNDED(normal.z, scale);
    }
    return (Unk01ffc46cA &) normal;
}

static inline BOOL IsBgAnimAbsentOrHeld(Unk02096248F *command) {
    s32 idle = TRUE;
    if (command != NULL) {
        if (command->mUnk_00 != 2) {
            idle = FALSE;
        }
    }
    return idle;
}

struct BgAnimBoundsData {
    s16 mValues[10];
};

struct BgAnimSlotSetup {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    union {
        /* 0c */ Unk02096248D mUnk_0c;
        /* 0c */ BgAnimBoundsData mUnk_0cA;
    };
    /* 20 */ Unk02096248H mUnk_20;
};

static inline Unk02003260C *FindProbeMapContaining(MapMgr *mapMgr, Vec3 *point) {
    for (s32 i = 0; i < 4; i++) {
        if (mapMgr->mUnk_6f1c[i] != NULL && mapMgr->mUnk_6f1c[i]->vfunc_34(point) != 0) {
            return mapMgr->mUnk_6f1c[i];
        }
    }
    return NULL;
}

static inline Vec3 GetProbeMapOrigin(Unk02003260C *map) {
    return map->mUnk_19ec;
}

extern "C" s32 IsProbeFreeAt(Unk02058450E *probe, Vec3 *position, s32 radius) {
    s32 localPos[2];
    s32 cell[2];
    Unk02003260C *map = probe->mUnk_44;
    if (map == NULL) {
        probe->mUnk_44 = FindProbeMapContaining(data_020f44bc, position);
        map = probe->mUnk_44;
    }
    if (map == NULL) {
        return FALSE;
    }
    Vec3 origin = GetProbeMapOrigin(map);
    s32 bounds[4];
    localPos[0] = position->x - origin.x;
    localPos[1] = position->z - origin.z;
    s32 minX = localPos[0];
    s32 minZ = localPos[1];
    s32 maxX = localPos[0];
    s32 maxZ = localPos[1];
    s32 margin = radius + 0x800;
    minX -= margin;
    minZ -= margin;
    maxX += margin;
    maxZ += margin;
    bounds[0] = minX >> 12;
    bounds[1] = minZ >> 12;
    bounds[2] = maxX >> 12;
    bounds[3] = maxZ >> 12;
    cell[0] = localPos[0] >> 12;
    cell[1] = localPos[1] >> 12;
    s32 outside = FALSE;
    Unk02058450M *header = map->mUnk_354;
    if (header != NULL) {
        if (cell[0] < 0) {
            cell[0] = 0;
            outside = TRUE;
        } else if (cell[0] > header->mUnk_04 - 1) {
            cell[0] = header->mUnk_04 - 1;
            outside = TRUE;
        }
        if (cell[1] < 0) {
            cell[1] = 0;
            outside = TRUE;
        } else if (cell[1] > header->mUnk_08 - 1) {
            cell[1] = header->mUnk_08 - 1;
            outside = TRUE;
        }
    }
    if (outside != 0) {
        return FALSE;
    }
    Unk02058450D attr = GetMaskedCellAttr(probe, cell[0], cell[1]);
    if (attr.mUnk_00 != 0 || attr.mUnk_04 != 0) {
        return FALSE;
    }
    if (radius > 0) {
        if (GetWallOverlapSides(probe, localPos, bounds, cell, radius) != 0) {
            return FALSE;
        }
    }
    return TRUE;
}

extern "C" s32 func_01ffbe68(void *probeArg, Vec3 *start, Vec3 *target, Vec3 *result) {
    Unk02058450E *probe = (Unk02058450E *) probeArg;
    Vec3 from = *start;
    Vec3 wanted;
    Vec3 normal;
    Vec3 slide;
    Vec3 cross;
    Vec3 move;
    s32 height;
    s32 tries;
    s32 hit;
    s32 length;
    s32 crossLength;
    s32 sidestepped;
    s32 reverse;
    wanted = *target;
    height = wanted.y;
    hit = FALSE;
    if (func_020587ec(probe) != 0) {
        sidestepped = hit;
        reverse = -0x1000;
        tries = sidestepped;
        while (func_01ffc51c(probe, &from, &wanted) != 0) {
            hit = TRUE;
            if (tries > 20) {
                Vec3 startCopy;
                startCopy = *start;
                func_020b144c(&wanted, &startCopy);
                break;
            }
            if (sidestepped != 0) {
                Vec3 hitCopy;
                Vec3 hitPos = probe->mUnk_18;
                hitCopy = hitPos;
                func_020b144c(&wanted, &hitCopy);
                break;
            }
            Vec3 nextFrom = probe->mUnk_18;
            from = nextFrom;
            Unk01ffc46cA hitNormal = func_01ffc46c(probe);
            normal = hitNormal;
            Vec3 slidePos = probe->mUnk_30;
            slide = slidePos;
            Vec3 fromCopy;
            fromCopy = from;
            func_020b141c(&slide, &fromCopy);
            length = VEC_Mag(&slide);
            if (length == 0) {
                Vec3 stopPos;
                stopPos = from;
                func_020b144c(&wanted, &stopPos);
                break;
            }
            func_020b132c(&slide);
            Vec3 normalCopy;
            normalCopy = normal;
            VEC_CrossProduct(&normalCopy, &slide, &normalCopy);
            cross = normalCopy;
            crossLength = VEC_Mag(&cross);
            if (crossLength == 0) {
                func_020b13b4(&slide, reverse);
                if (func_0205777c(probe, &from, &slide, &slide) != 0) {
                    Vec3 sidePos;
                    Vec3 sideBase;
                    Vec3 sideStep;
                    Vec3 sideDir;
                    sideDir = slide;
                    sideStep = *func_020b13b4(&sideDir, length);
                    sideBase = from;
                    sidePos = *func_020b1434(&sideBase, &sideStep);
                    func_020b144c(&wanted, &sidePos);
                } else {
                    Vec3 fromStop;
                    fromStop = from;
                    func_020b144c(&wanted, &fromStop);
                    break;
                }
            } else {
                Vec3 slideDir;
                Vec3 slideCross;
                Vec3 slideEnd;
                Vec3 slideBase;
                Vec3 slideStep;
                Vec3 slideUnit;
                func_020b132c(&cross);
                slideCross = cross;
                VEC_CrossProduct(&slideCross, &normal, &slideCross);
                slideDir = slideCross;
                func_020b144c(&slide, &slideDir);
                func_020b132c(&slide);
                slideUnit = slide;
                slideStep = *func_020b13b4(&slideUnit, length);
                slideBase = from;
                slideEnd = *func_020b1434(&slideBase, &slideStep);
                func_020b144c(&wanted, &slideEnd);
                sidestepped = TRUE;
            }
            tries++;
        }
        func_020587e8(probe);
    }
    wanted.y = height;
    *result = wanted;
    return hit;
}

extern "C" s32 func_01ffbab0(void *probeArg, Vec3 *start, Vec3 *target, Vec3 *result) {
    Unk02058450E *probe = (Unk02058450E *) probeArg;
    Vec3 from = *start;
    Vec3 wanted;
    Vec3 normal;
    Vec3 slide;
    Vec3 cross;
    Vec3 move;
    s32 height;
    s32 tries;
    s32 hit;
    s32 length;
    s32 along;
    s32 slid;
    wanted = *target;
    height = wanted.y;
    hit = FALSE;
    if (func_020587ec(probe) != 0) {
        slid = FALSE;
        tries = 0;
        while (func_01ffc51c(probe, &from, &wanted) != 0) {
            hit = TRUE;
            if (tries > 20) {
                Vec3 startCopy;
                startCopy = *start;
                func_020b144c(&wanted, &startCopy);
                break;
            }
            if (slid != 0) {
                Vec3 hitCopy;
                Vec3 hitPos = probe->mUnk_18;
                hitCopy = hitPos;
                func_020b144c(&wanted, &hitCopy);
                break;
            }
            Vec3 nextFrom = probe->mUnk_18;
            from = nextFrom;
            Unk01ffc46cA hitNormal = func_01ffc46c(probe);
            normal = hitNormal;
            Vec3 slidePos = probe->mUnk_30;
            slide = slidePos;
            Vec3 fromCopy;
            fromCopy = from;
            func_020b141c(&slide, &fromCopy);
            length = VEC_Mag(&slide);
            if (length == 0) {
                Vec3 stopPos;
                stopPos = from;
                func_020b144c(&wanted, &stopPos);
                break;
            }
            func_020b132c(&slide);
            Vec3 normalCopy;
            normalCopy = normal;
            VEC_CrossProduct(&normalCopy, &slide, &normalCopy);
            cross = normalCopy;
            along = VEC_Mag(&cross);
            if (along == 0) {
                Vec3 headOnStop;
                headOnStop = from;
                func_020b144c(&wanted, &headOnStop);
                break;
            }
            Vec3 wantedCopy;
            Vec3 fromBase;
            Vec3 alongCross;
            Vec3 crossCopy;
            Vec3 slideEnd;
            Vec3 slideBase;
            Vec3 slideStep;
            Vec3 slideUnit;
            fromBase = from;
            wantedCopy = wanted;
            move = *func_020b141c(&wantedCopy, &fromBase);
            func_020b132c(&cross);
            crossCopy = cross;
            VEC_CrossProduct(&crossCopy, &normal, &crossCopy);
            alongCross = crossCopy;
            func_020b144c(&slide, &alongCross);
            func_020b132c(&slide);
            along = VEC_DotProduct(&move, &slide);
            slideUnit = slide;
            slideStep = *func_020b13b4(&slideUnit, along);
            slideBase = from;
            slideEnd = *func_020b1434(&slideBase, &slideStep);
            func_020b144c(&wanted, &slideEnd);
            slid = TRUE;
            tries++;
        }
        func_020587e8(probe);
    }
    wanted.y = height;
    *result = wanted;
    return hit;
}

extern "C" void func_01ffb8b4(MapBg *mapBg) {
    s32 i;
    u32 changed;
    if (mapBg->mUnk_0c != 0) {
        for (i = 0; i < 16; i++) {
            BgAnimSlotSetup setup;
            if (mapBg->mUnk_10.mUnk_00 != 0) {
                setup.mUnk_00 = mapBg->mUnk_10.mUnk_14;
                setup.mUnk_04 = mapBg->mUnk_10.mUnk_1c;
                setup.mUnk_08 = mapBg->mUnk_10.mUnk_08;
                setup.mUnk_0c = mapBg->mUnk_e4;
                setup.mUnk_20.mUnk_00 = mapBg->mUnk_64;
                setup.mUnk_20.mUnk_04 = mapBg->mUnk_68;
                setup.mUnk_20.mUnk_08 = mapBg->mUnk_60;
                setup.mUnk_20.mUnk_0c = mapBg->mUnk_10.mUnk_20;
                setup.mUnk_20.mUnk_0e = mapBg->mUnk_10.mUnk_10;
            } else {
                setup.mUnk_00 = (u32) mapBg->mUnk_64;
                setup.mUnk_04 = (u32) mapBg->mUnk_68;
                setup.mUnk_08 = (u32) mapBg->mUnk_60;
                setup.mUnk_0c = mapBg->mUnk_e4;
                setup.mUnk_20.mUnk_00 = (void *) mapBg->mUnk_10.mUnk_14;
                setup.mUnk_20.mUnk_04 = (void *) mapBg->mUnk_10.mUnk_1c;
                setup.mUnk_20.mUnk_08 = (void *) mapBg->mUnk_10.mUnk_08;
                setup.mUnk_20.mUnk_0c = mapBg->mUnk_10.mUnk_20;
                setup.mUnk_20.mUnk_0e = mapBg->mUnk_10.mUnk_10;
            }
            mapBg->mUnk_f8[i].mUnk_00 = setup.mUnk_00;
            mapBg->mUnk_f8[i].mUnk_04 = setup.mUnk_04;
            mapBg->mUnk_f8[i].mUnk_08 = setup.mUnk_08;
            *(BgAnimBoundsData *) &mapBg->mUnk_f8[i].mUnk_0c = setup.mUnk_0cA;
            mapBg->mUnk_f8[i].mUnk_20 = setup.mUnk_20;
            if (!IsBgAnimAbsentOrHeld(mapBg->mUnk_f8[i].mUnk_34)) {
                changed =
                    AdvanceBgAnim((BgAnim *) &mapBg->mUnk_f8[(u32) i], mapBg->mUnk_46, func_0201cf50(mapBg->mUnk_0c));
                if (changed & BG_ANIM_PALETTE_CHANGED) {
                    func_020541e0(mapBg);
                    mapBg->mUnk_42 = TRUE;
                }
                if (changed & BG_ANIM_MAP_CHANGED) {
                    mapBg->mUnk_43 = TRUE;
                }
            }
        }
    }
}

extern "C" void AdvanceMapBgScroll(MapBg *mapBg) {
    s32 scrollX;
    s32 scrollY;
    if ((mapBg->mIsRegistered != 0) ? mapBg->mIsSetUp : 0) {
        Unk02053f70D dispCnt;
        volatile Unk02053f70D dispCntRead;
        dispCntRead.mUnk_00 = reg_GX_DISPCNT;
        dispCnt.mUnk_00 = dispCntRead.mUnk_00;
        if (mapBg->mUnk_46 == 2) {
            u32 layers = dispCnt.mUnk_00C.mUnk_00_8;
            if ((layers & 4) == 0) {
                func_020b6714(data_020f5008, 40, layers | 4);
            }
        }
    }
    scrollX = mapBg->mUnk_50;
    scrollY = mapBg->mUnk_52;
    if (scrollX < 0 || scrollY < 0 || scrollX >= (mapBg->mUnk_10.mUnk_20 << 3) ||
        scrollY >= (mapBg->mUnk_10.mUnk_22 << 3)) {
        return;
    }
    if (func_02054d94(mapBg)) {
        if (mapBg->mUnk_40 == 0) {
            ActivateBgHandle(mapBg);
            mapBg->mUnk_40 = TRUE;
        }
        if ((mapBg->mIsRegistered != 0) ? mapBg->mIsSetUp : 0) {
            s32 loaded = TRUE;
            if (func_0205459c(mapBg, scrollX, scrollY) == 0) {
                loaded = FALSE;
            }
            if (func_02054f8c(mapBg) == 0) {
                loaded = FALSE;
            }
            if (func_02054d9c(mapBg) == 0) {
                loaded = FALSE;
            }
            if (loaded != 0) {
                func_02054d80(mapBg);
            }
        }
    } else {
        if (func_02054d8c(mapBg)) {
            func_02054d9c(mapBg);
            func_02054d74(mapBg);
        }
        mapBg->mUnk_54 = scrollX - mapBg->mUnk_58;
        mapBg->mUnk_56 = scrollY - mapBg->mUnk_5a;
        if (mapBg->mUnk_10.mUnk_01 != 0 || GetBgCellTiles(&mapBg->mUnk_10) == 0) {
            if (mapBg->mUnk_43 != 0 || ComputeAbs(mapBg->mUnk_54) > (mapBg->mUnk_48 << 2) - 128 ||
                ComputeAbs(mapBg->mUnk_56) > (mapBg->mUnk_4a << 2) - 96) {
                func_0205459c(mapBg, scrollX, scrollY);
            }
        } else if (GetBgCellTiles(&mapBg->mUnk_10) > 0) {
            if (mapBg->mUnk_43 != 0 ||
                ComputeAbs(mapBg->mUnk_54) > ((mapBg->mUnk_84 * mapBg->mUnk_10.mUnk_28) << 2) - 128 ||
                ComputeAbs(mapBg->mUnk_56) > ((mapBg->mUnk_86 * mapBg->mUnk_10.mUnk_28) << 2) - 96) {
                func_0205459c(mapBg, scrollX, scrollY);
                func_02054f8c(mapBg);
            }
        }
    }
    if (mapBg->mUnk_10.mUnk_01 != 0) {
        scrollX = 128;
        scrollY = 96;
    } else if (mapBg->mUnk_10.mUnk_28 == 0) {
        scrollX = mapBg->mUnk_54 + (mapBg->mUnk_48 << 2);
        scrollY = mapBg->mUnk_56 + (mapBg->mUnk_4a << 2);
    } else {
        s32 cellTiles = GetBgCellTiles(&mapBg->mUnk_10);
        scrollX = mapBg->mUnk_54 + ((mapBg->mUnk_84 * cellTiles) << 2);
        scrollY = mapBg->mUnk_56 + ((mapBg->mUnk_86 * cellTiles) << 2);
    }
    if (mapBg->mUnk_46 == 2) {
        func_020c141c(gBg2Matrix.mUnk_00, mapBg->mUnk_e0, mapBg->mUnk_e0);
        func_020b65b4(data_020f5008, 99, (s32) &gBg2Matrix, scrollX, scrollY, scrollX - 128, scrollY - 96);
        Unk020f44cc *bgStates = data_020f44cc;
        bgStates->mUnk_60.mUnk_00[2] = gBg2Matrix;
        bgStates->mUnk_a0.mUnk_00[2] = scrollX;
        bgStates->mUnk_b0.mUnk_00[2] = scrollY;
        func_020b6714(data_020f5008, 87, mapBg->mUnk_10.mUnk_04);
    } else if (mapBg->mUnk_46 == 3) {
        func_020c141c(gBg3Matrix.mUnk_00, mapBg->mUnk_e0, mapBg->mUnk_e0);
        func_020b65b4(data_020f5008, 100, (s32) &gBg3Matrix, scrollX, scrollY, scrollX - 128, scrollY - 96);
        Unk020f44cc *bgStates = data_020f44cc;
        bgStates->mUnk_60.mUnk_00[3] = gBg3Matrix;
        bgStates->mUnk_a0.mUnk_00[3] = scrollX;
        bgStates->mUnk_b0.mUnk_00[3] = scrollY;
        func_020b6714(data_020f5008, 88, mapBg->mUnk_10.mUnk_04);
    }
}

#pragma explicit_zero_data on
#pragma define_section ITCM_DATA ".text"                                                                               \
                                 ".bss" abs32 RWX
#pragma section ITCM_DATA begin

Unk020c1404 gBg2Matrix = {0, 0, 0, 0};
Unk020c1404 gBg3Matrix = {0, 0, 0, 0};

#pragma section ITCM_DATA end
#pragma explicit_zero_data off
