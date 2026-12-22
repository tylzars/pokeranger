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
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "main/code_020058f0.h"
#include "main/code_020567c4.h"
#include "main/code_02046d9c.h"
#include "main/code_020053c8.h"
#include "main/code_02004058.h"
#include "main/code_0200405c.h"
#include "main/code_02004768.h"
#include "main/code_02020478.h"
#include "main/code_02017b34.h"
#include "main/code_02019288.h"
#include "main/code_0201950c.h"
#include "main/code_0206fd84.h"
#include "main/code_020b132c.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_0201a654.h"
#include "main/code_020b0820.h"
#include "main/code_020b0a74.h"
#include "main/code_02003e88.h"

#pragma thumb on

static inline s32 func_020b0838_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020b0838_inline2(FSFile *f, s32 n) {
    return func_020b4554(f) * n;
}

UnkStruct_020b0a74 *data_020f4fcc;

UnkStruct_020b0a74::UnkStruct_020b0a74(s32 a) {
    data_020f4fcc = this;
    mUnk_058 = mUnk_05c = mUnk_060 = 0;
    mUnk_064 = mUnk_068 = 0;
    mUnk_06c = mUnk_070 = 0;
    mUnk_044 = -1;
    mUnk_040 = (u8 *) func_020b20e8(a);
}

UnkStruct_020b0a74::~UnkStruct_020b0a74() {
    data_020f4fcc = 0;
    func_020b20b0(mUnk_040);
}

static const Unk020df260 data_020df260[] = {
    {500, "text/npc_name.dat"},
    {501, "text/yakumono_name.dat"},
    {502, "text/scenario_name.dat"},
    {503, "text/pokemon_name.dat"},
    {504, "text/pokemon_bunrui.dat"},
    {505, "text/map_name.dat"},
    {506, "text/item_name.dat"},
    {507, "text/trial_name.dat"},
    {508, "text/trial_rankname.dat"},
    {509, "text/trial_typename.dat"},
    {22, "mission/message_missionex1a.dat"},
    {23, "mission/message_missionex1b.dat"},
    {50, "mission/message_m000m001.dat"},
    {51, "mission/message_m001m002.dat"},
    {52, "mission/message_m002m003.dat"},
    {53, "mission/message_m003m004.dat"},
    {54, "mission/message_m004m005.dat"},
    {55, "mission/message_m005m006.dat"},
    {56, "mission/message_m006m007.dat"},
    {57, "mission/message_m007m008.dat"},
    {58, "mission/message_m008m009.dat"},
    {59, "mission/message_m009m010.dat"},
    {60, "mission/message_m010m011.dat"},
    {61, "mission/message_m011m012.dat"},
    {62, "mission/message_m012m013.dat"},
    {63, "mission/message_m013m014.dat"},
    {64, "mission/message_m014m016.dat"},
    {65, "mission/message_m016m018.dat"},
    {66, "mission/message_m018m020.dat"},
    {67, "mission/message_m008mex1.dat"},
    {68, "mission/message_mex1m009.dat"},
    {100, "mission/message_mission100.dat"},
    {200, "mission/message_rangertest.dat"},
    {201, "mission/message_arena.dat"},
    {202, "mission/message_arena.dat"},
    {203, "mission/message_operate.dat"},
    {204, "mission/message_contest.dat"},
    {205, "mission/message_astro.dat"},
    {998, "mission/message_debug.dat"},
    {206, "mission/message_nameselect.dat"},
    {207, "mission/message_tutorial.dat"},
    {208, "mission/message_opening.dat"},
    {224, "mission/message_ending.dat"},
    {209, "mission/message_rb.dat"},
    {210, "mission/message_tap.dat"},
    {211, "mission/message_title.dat"},
    {212, "mission/message_menu.dat"},
    {213, "mission/message_commu.dat"},
    {214, "mission/message_powerline.dat"},
    {215, "mission/message_pokewaza.dat"},
    {216, "mission/message_dictionary.dat"},
    {217, "mission/message_mcfisher.dat"},
    {218, "mission/message_mcarena.dat"},
    {217, "mission/message_mcfisher.dat"},
    {219, "mission/message_mcharapper.dat"},
    {220, "mission/message_freenpccity.dat"},
    {221, "mission/message_freenpcnorth.dat"},
    {222, "mission/message_freenpcsouth.dat"},
    {223, "mission/message_freenpcwest.dat"},
    {225, "mission/message_wslot151.dat"},
    {226, "mission/message_wslot382.dat"},
    {227, "mission/message_wslot383.dat"},
    {228, "mission/message_wslot384.dat"},
    {232, "mission/message_shoptrial.dat"},
    {231, "mission/message_browser.dat"},
    {300, "mission/message_field.dat"},
    {301, "mission/message_yakumono.dat"},
    {302, "mission/message_system.dat"},
    {303, "mission/message_record.dat"},
    {400, "text/yakumono_text.dat"},
    {401, "text/scenario_text.dat"},
    {403, "text/map_text.dat"},
    {404, "text/item_text.dat"},
    {405, "text/trial_text.dat"},
    {0, ""},
};

u8 *func_020b090c(UnkStruct_020b0a74 *a, s32 b, s32 c) {
    Unk020f18b4 *q;
    char d[64];
    FSFile f;
    Unk020af688A h;
    u8 *e;
    s32 g;
    s32 j;
    s32 s;
    if (c == -1) {
        c = b >> 16;
        if (c == 0) {
            Unk020f18b4 *const r = data_020f18b4;
            q = r;
            c = q->mUnk_000;
            if (c >= 0x1000) {
                g = c - 0x1000;
                if (g < 0) {
                    g = 0;
                }
                c = *(u16 *) (q->mUnk_144 + g * 100 + 0x2a);
            }
        }
    }
    __clear(d, 0x40);
    if (c >= 1 && c <= 20) {
        sprintf((char *) d, "mission/message_mission%03d.dat", c);
    } else if (c >= 0x385 && c < 0x3d3) {
        sprintf((char *) d, "mission/message_quest%03d.dat", c - 0x384);
    } else {
        for (j = 0; data_020df260[j].mUnk_00 != 0; j++) {
            if (c == data_020df260[j].mUnk_00) {
                func_020d59ac(d, data_020df260[j].mUnk_04);
                break;
            }
        }
    }
    a->mUnk_040[1] = 0;
    a->mUnk_040[0] = a->mUnk_040[1];
    func_020cbe2c(&f);
    h.mUnk_000 = 0;
    if (func_020b45b8(&f, d) != 0) {
        func_020b44a0(&f, &h.mUnk_000, 4);
        func_020b44a0(&f, h.mUnk_004, h.mUnk_000);
        s = 1;
    } else {
        s = 0;
    }
    if (s != 0) {
        e = a->mUnk_040;
        b &= 0xffff;
        j = (h.mUnk_004[b + 1] - h.mUnk_004[b]) << 2;
        func_020b447c(&f, h.mUnk_000 + (h.mUnk_004[b] << 2) + 4);
        func_020b44a0(&f, e, j);
    }
    e = a->mUnk_040;
    h.mUnk_000 = 0;
    if (func_020b0838_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
    return e;
}

Unk020f4fc8 *func_020b0838(Unk020f4fc8 *a) {
    Unk020b4f84 u;
    FSFile f;
    s32 i;
    s32 n;
    u8 *p;
    a->mUnk_10 = 0;
    data_020f4fc8 = a;
    func_020b46d8(&f, "item/item_csv.dat");
    a->mUnk_08 = func_020b20e8(func_020b0838_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_08, 0);
    DC_FlushRange(a->mUnk_08, func_020b4554(&f));
    n = func_020b4554(&f);
    p = (u8 *) a->mUnk_08;
    func_020b5124(&u);
    func_020b5148(&u, p, n);
    a->mUnk_0c = (Unk020f4fc8C *) func_020b4fb0(&u, "itemflag");
    a->mUnk_10 = (Unk020f4fc8B *) func_020b4fb0(&u, "param");
    a->mUnk_00 = *(s32 *) func_020b4fb0(&u, "max");
    a->mUnk_04 = 0;
    for (i = 1; i < a->mUnk_00; i++) {
        if (a->mUnk_10[i].mUnk_13 != 0) {
            a->mUnk_04++;
        }
    }
    if (func_020b0838_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
    return a;
}

Unk020f4fc8 *data_020f4fc8;

Unk020f4fc8 *func_020b0820(Unk020f4fc8 *a) {
    data_020f4fc8 = 0;
    func_020b20b0(a->mUnk_08);
    return a;
}
