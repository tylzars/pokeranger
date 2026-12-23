#include "main/code_0201a654.h"
#include "types.h"
#include "main/code_0201b854.h"
#include "main/code_02053f70.h"
#include "main/code_020d580c.h"
#include "main/code_020d59ac.h"
#include "cpu_copy_fill_2.h"
#include "flush_memcmp_raise_and_string_copy.h"
#include "main/code_02003260.h"
#include "main/code_020147d4.h"
#include "main/code_0201a5c8.h"
#include "main/code_0201b174.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02059db8.h"
#include "main/code_02092d04.h"
#include "main/code_0200f410.h"
#include "main/code_0201c424.h"
#include "main/code_02002398.h"
#include "main/code_02007bc4.h"
#include "main/code_02003e88.h"
#include "main/code_0201950c.h"

#pragma explicit_zero_data on
static char data_020e5220[] = "";
#pragma explicit_zero_data reset
static char data_020e5224[] = "mission/";

s32 func_0201b088(MissionData *a) {
    Unk020f18b4 *g;
    s32 c;
    Unk0201a654A *p;

    UnloadMissionFile(a);
    a->mMissionId = a->mUnk_002;
    if (a->mMissionId != -1) {
        if (a->mMissionId >= 0x1000) {
            if (a->mMissionId < DELIVERY_MISSION_FIRST_ID || a->mMissionId > DELIVERY_MISSION_LAST_ID) {
                g = gMissionData;
                c = a->mMissionId - 0x1000;
                if (c < 0) {
                    c = 0;
                }
                p = g->mUnk_144 + c;
                func_020d59ac(a->mUnk_164, data_020e5224);
                func_020d5918(a->mUnk_164, p->mUnk_2c);
                func_020d59ac(a->mUnk_1a4, "mission/script_");
                func_020d5918(a->mUnk_1a4, p->mUnk_2c);
                func_020d59ac(a->mUnk_1e4, "mission/param_");
                func_020d5918(a->mUnk_1e4, p->mUnk_2c);
            } else {
                g = gMissionData;
                c = a->mMissionId - 0x1000;
                if (c < 0) {
                    c = 0;
                }
                p = g->mUnk_144 + c;
                func_020d59ac(a->mUnk_164, data_020e5224);
                func_020d5918(a->mUnk_164, p->mUnk_2c);
            }
        }
        return LoadMissionFile(a);
    }
    return 0;
}

void func_0201afe4(MissionData *a, s32 b, s32 c) {
    char d[64];
    char e[64];
    char f[64];

    UnloadMissionFile(a);
    a->mMissionId = 0x1000;
    func_0201a904(gMissionData, b, c, d, e, f);
    if (strlen((const u8 *) d) != 0) {
        func_020d59ac(a->mUnk_164, data_020e5224);
        func_020d5918(a->mUnk_164, d);
    }
    if (strlen((const u8 *) e) != 0) {
        func_020d59ac(a->mUnk_1a4, data_020e5224);
        func_020d5918(a->mUnk_1a4, e);
    }
    if (strlen((const u8 *) f) != 0) {
        func_020d59ac(a->mUnk_1e4, data_020e5224);
        func_020d5918(a->mUnk_1e4, f);
    }
    LoadMissionFile(a);
}

s32 func_0201af48(Unk020f18b4 *a, s32 b, s32 c, u32 *d) {
    Unk0201a654C *p;
    s32 i;

    if (a->mUnk_134 != 0 && a->mUnk_134->mUnk_2a != 0) {
        p = a->mUnk_134->mUnk_04;
        for (i = 0; i < a->mUnk_134->mUnk_2a; i++, p++) {
            if (p->mUnk_00 == b && (p->mUnk_04 == -2 || p->mUnk_04 == c) &&
                CheckCondition(gMissionState, &p->mUnk_0c) && CheckCondition(gMissionState, &p->mUnk_18) &&
                CheckCondition(gMissionState, &p->mUnk_24) && CheckCondition(gMissionState, &p->mUnk_30)) {
                *d = p->mUnk_02;
                return 1;
            }
        }
    }
    return 0;
}

s32 func_0201ae9c(Unk020f18b4 *a, s32 b, s32 c, u32 *d, u8 *e) {
    Unk0201a654C *p;
    s32 i;

    if (a->mUnk_134 != 0 && a->mUnk_134->mUnk_2a != 0) {
        p = a->mUnk_134->mUnk_04;
        for (i = 0; i < a->mUnk_134->mUnk_2a; i++, p++) {
            if (p->mUnk_00 == b && (p->mUnk_06 == -2 || p->mUnk_06 == c) &&
                CheckCondition(gMissionState, &p->mUnk_0c) && CheckCondition(gMissionState, &p->mUnk_18) &&
                CheckCondition(gMissionState, &p->mUnk_24) && CheckCondition(gMissionState, &p->mUnk_30)) {
                *d = p->mUnk_02;
                *e = p->mUnk_08 != 0 ? 1 : 0;
                return 1;
            }
        }
    }
    return 0;
}

s32 func_0201ad40(Unk020f18b4 *a, Unk02003260A *b) {
    s32 i;
    s32 z0 = 0;
    s32 z1 = 0;
    s32 z2 = 0;
    s32 z3 = 0;
    s32 z4 = 0;
    s32 r;
    s32 t;
    Unk0201a654B *e;

    if (b != 0 && a->mUnk_134 != 0 && a->mUnk_134->mUnk_2c != 0) {
        e = a->mUnk_134->mUnk_08;
        for (i = 0; i < a->mUnk_134->mUnk_2c; i++, e++) {
            if (e->mUnk_08 == 0) {
                continue;
            }
            t = b->mUnk_2f8 != 0 ? b->mUnk_2f8->mUnk_08 : z0;
            if (e->mUnk_04 != 0 && e->mUnk_04 != t) {
                continue;
            }
            if (e->mUnk_02 != 0 && (b->vfunc_08() == 3 || b->vfunc_08() == 4)) {
                if (e->mUnk_02 >= 0x4000) {
                    r = e->mUnk_02 == b->mUnk_478 ? 1 : z1;
                } else {
                    r = e->mUnk_02 == b->vfunc_10() ? 1 : z2;
                }
                if (r != 0) {
                    goto L_match;
                }
            }
            if (e->mUnk_00 != 0 && b->vfunc_08() == 5) {
                if (e->mUnk_00 >= 0x4000) {
                    r = e->mUnk_00 == b->mUnk_478 ? 1 : z3;
                } else {
                    r = e->mUnk_00 == b->vfunc_10() ? 1 : z4;
                }
                if (r != 0) {
                    goto L_match;
                }
            }
            if (e->mUnk_0e == 0 || e->mUnk_0e != b->mUnk_478) {
                continue;
            }
        L_match:
            if (CheckCondition(gMissionState, &e->mUnk_10) && CheckCondition(gMissionState, &e->mUnk_1c) &&
                CheckCondition(gMissionState, &e->mUnk_28) && CheckCondition(gMissionState, &e->mUnk_34)) {
                return e->mUnk_08;
            }
        }
    }
    return 0;
}

s32 func_0201abe4(Unk020f18b4 *a, Character *b) {
    s32 i;
    s32 z0 = 0;
    s32 z1 = 0;
    s32 z2 = 0;
    s32 z3 = 0;
    s32 z4 = 0;
    s32 r;
    s32 t;
    Unk0201a654B *e;

    if (b != 0 && a->mUnk_134 != 0 && a->mUnk_134->mUnk_2c != 0) {
        e = a->mUnk_134->mUnk_08;
        for (i = 0; i < a->mUnk_134->mUnk_2c; i++, e++) {
            if (e->mUnk_06 == 0) {
                continue;
            }
            t = b->MapAccess::mUnk_00 != 0 ? b->MapAccess::mUnk_00->mUnk_08 : z0;
            if (e->mUnk_04 != 0 && e->mUnk_04 != t) {
                continue;
            }
            if (e->mUnk_02 != 0 && (b->func_02002290() == 3 || b->func_02002290() == 4)) {
                if (e->mUnk_02 >= 0x4000) {
                    r = e->mUnk_02 == b->mUnk_478 ? 1 : z1;
                } else {
                    r = e->mUnk_02 == b->func_020022a4() ? 1 : z2;
                }
                if (r != 0) {
                    goto L_match;
                }
            }
            if (e->mUnk_00 != 0 && b->func_02002290() == 5) {
                if (e->mUnk_00 >= 0x4000) {
                    r = e->mUnk_00 == b->mUnk_478 ? 1 : z3;
                } else {
                    r = e->mUnk_00 == b->func_020022a4() ? 1 : z4;
                }
                if (r != 0) {
                    goto L_match;
                }
            }
            if (e->mUnk_0e == 0 || e->mUnk_0e != b->mUnk_478) {
                continue;
            }
        L_match:
            if (CheckCondition(gMissionState, &e->mUnk_10) && CheckCondition(gMissionState, &e->mUnk_1c) &&
                CheckCondition(gMissionState, &e->mUnk_28) && CheckCondition(gMissionState, &e->mUnk_34)) {
                return e->mUnk_06;
            }
        }
    }
    return 0;
}

s32 func_0201aa88(Unk020f18b4 *a, Character *b) {
    s32 i;
    s32 z0 = 0;
    s32 z1 = 0;
    s32 z2 = 0;
    s32 z3 = 0;
    s32 z4 = 0;
    s32 r;
    s32 t;
    Unk0201a654B *e;

    if (b != 0 && a->mUnk_134 != 0 && a->mUnk_134->mUnk_2c != 0) {
        e = a->mUnk_134->mUnk_08;
        for (i = 0; i < a->mUnk_134->mUnk_2c; i++, e++) {
            if (e->mUnk_0a == 0) {
                continue;
            }
            t = b->MapAccess::mUnk_00 != 0 ? b->MapAccess::mUnk_00->mUnk_08 : z0;
            if (e->mUnk_04 != 0 && e->mUnk_04 != t) {
                continue;
            }
            if (e->mUnk_02 != 0 && (b->func_02002290() == 3 || b->func_02002290() == 4)) {
                if (e->mUnk_02 >= 0x4000) {
                    r = e->mUnk_02 == b->mUnk_478 ? 1 : z1;
                } else {
                    r = e->mUnk_02 == b->func_020022a4() ? 1 : z2;
                }
                if (r != 0) {
                    goto L_match;
                }
            }
            if (e->mUnk_00 != 0 && b->func_02002290() == 5) {
                if (e->mUnk_00 >= 0x4000) {
                    r = e->mUnk_00 == b->mUnk_478 ? 1 : z3;
                } else {
                    r = e->mUnk_00 == b->func_020022a4() ? 1 : z4;
                }
                if (r != 0) {
                    goto L_match;
                }
            }
            if (e->mUnk_0e == 0 || e->mUnk_0e != b->mUnk_478) {
                continue;
            }
        L_match:
            if (CheckCondition(gMissionState, &e->mUnk_10) && CheckCondition(gMissionState, &e->mUnk_1c) &&
                CheckCondition(gMissionState, &e->mUnk_28) && CheckCondition(gMissionState, &e->mUnk_34)) {
                return e->mUnk_0a;
            }
        }
    }
    return 0;
}

s32 func_0201a92c(Unk020f18b4 *a, Yakumono *b) {
    s32 i;
    s32 z0 = 0;
    s32 z1 = 0;
    s32 z2 = 0;
    s32 z3 = 0;
    s32 z4 = 0;
    s32 r;
    s32 t;
    Unk0201a654B *e;

    if (b != 0 && a->mUnk_134 != 0 && a->mUnk_134->mUnk_2c != 0) {
        e = a->mUnk_134->mUnk_08;
        for (i = 0; i < a->mUnk_134->mUnk_2c; i++, e++) {
            if (e->mUnk_0c == 0) {
                continue;
            }
            t = b->MapAccess::mUnk_00 != 0 ? b->MapAccess::mUnk_00->mUnk_08 : z0;
            if (e->mUnk_04 != 0 && e->mUnk_04 != t) {
                continue;
            }
            if (e->mUnk_02 != 0 && (b->func_02002290() == 3 || b->func_02002290() == 4)) {
                if (e->mUnk_02 >= 0x4000) {
                    r = e->mUnk_02 == b->mUnk_478 ? 1 : z1;
                } else {
                    r = e->mUnk_02 == b->func_020022a4() ? 1 : z2;
                }
                if (r != 0) {
                    goto L_match;
                }
            }
            if (e->mUnk_00 != 0 && b->func_02002290() == 5) {
                if (e->mUnk_00 >= 0x4000) {
                    r = e->mUnk_00 == b->mUnk_478 ? 1 : z3;
                } else {
                    r = e->mUnk_00 == b->func_020022a4() ? 1 : z4;
                }
                if (r != 0) {
                    goto L_match;
                }
            }
            if (e->mUnk_0e == 0 || e->mUnk_0e != b->mUnk_478) {
                continue;
            }
        L_match:
            if (CheckCondition(gMissionState, &e->mUnk_10) && CheckCondition(gMissionState, &e->mUnk_1c) &&
                CheckCondition(gMissionState, &e->mUnk_28) && CheckCondition(gMissionState, &e->mUnk_34)) {
                return e->mUnk_0c;
            }
        }
    }
    return 0;
}

s32 func_0201a904(Unk020f18b4 *a, s32 b, s32 c, char *d, char *e, char *f) {
    func_020d59ac(d, data_020e5220);
    func_020d59ac(e, data_020e5220);
    func_020d59ac(f, data_020e5220);
    return 1;
}

s32 func_0201a8a8(Unk020f18b4 *a, s32 b, s32 c, s32 d) {
    char e[64];
    char f[64];
    char g[64];
    char h[64];
    char i[64];
    char j[64];

    func_0201a904(a, b, c, e, f, g);
    func_0201a904(a, b, d, h, i, j);
    return func_020d580c(e, h) != 0 || func_020d580c(f, i) != 0 || func_020d580c(g, j) != 0;
}

void func_0201a7d8(Unk020f18b4 *a) {
    DeliveryMission *p = gGameData->mDeliveryMissions.mUnk_00;
    s32 i;
    for (i = 0; i < 7; i++) {
        a->mUnk_144[i + 57] = *(Unk0201a654A *) &p[i];
    }
}

s32 func_0201a7b0(s64 a) {
    s64 b = (a >> 9) / 32;
    if ((u64) b > 0x7fffffff) {
        return 0x7fffffff;
    }
    return b;
}

s32 func_0201a788(s64 a) {
    s64 b = (a >> 9) / 48;
    if ((u64) b > 0x7fffffff) {
        return 0x7fffffff;
    }
    return b;
}

s32 func_0201a764(s64 a) {
    return (u64) ((a >> 12) * 62) / 0xa00;
}

void func_0201a74c(Unk02014c24M *a) {
    MI_CpuFill8(a, 0, 0x4fc);
    a->mUnk_000 = 0;
}

void func_0201a6cc(PlayStats *a, SaveData *b) {
    RefreshAllTotalStats(a);
    b->mUnk_07bc.mUnk_000 = 1;
    MI_CpuCopy8(a, &b->mUnk_07bc.mUnk_004, 0xac);
    MI_CpuCopy8(a->mUnk_ac, &b->mUnk_07bc.mUnk_0b0, 0x4c);
    MI_CpuCopy8(a->mUnk_f8, &b->mUnk_07bc.mUnk_0fc, 0x358);
    MI_CpuCopy8(a->mUnk_450, &b->mUnk_07bc.mUnk_454, 0x74);
    MI_CpuCopy8(a->mUnk_4c4, &b->mUnk_07bc.mUnk_4c8, 0x31);
}

void func_0201a654(PlayStats *a, SaveData *b) {
    MI_CpuCopy8(&b->mUnk_07bc.mUnk_004, a, 0xac);
    MI_CpuCopy8(&b->mUnk_07bc.mUnk_0b0, a->mUnk_ac, 0x4c);
    MI_CpuCopy8(&b->mUnk_07bc.mUnk_0fc, a->mUnk_f8, 0x358);
    MI_CpuCopy8(&b->mUnk_07bc.mUnk_454, a->mUnk_450, 0x74);
    MI_CpuCopy8(&b->mUnk_07bc.mUnk_4c8, a->mUnk_4c4, 0x31);
    RefreshAllTotalStats(a);
}
