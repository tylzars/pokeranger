#include "main/code_020af688.h"
#include "main/code_02002e90.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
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
#include "main/code_020b090c.h"
#include "main/code_020b0a74.h"
#include "main/code_02003e88.h"

#pragma thumb on

static inline s32 func_020b0838_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static UnkStruct_020b0a74 *data_020f4fcc;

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

static char data_020effd4[] = "mission/message_freenpcnorth.dat";
static char data_020efff8[] = "mission/message_freenpcsouth.dat";
static char data_020eff54[] = "mission/message_freenpccity.dat";
static char data_020eff74[] = "mission/message_freenpcwest.dat";
static char data_020eff94[] = "mission/message_missionex1a.dat";
static char data_020effb4[] = "mission/message_missionex1b.dat";
static char data_020efeb4[] = "mission/message_dictionary.dat";
static char data_020efed4[] = "mission/message_mcharapper.dat";
static char data_020efef4[] = "mission/message_mission100.dat";
static char data_020eff14[] = "mission/message_rangertest.dat";
static char data_020eff34[] = "mission/message_nameselect.dat";
static char data_020efe74[] = "mission/message_powerline.dat";
static char data_020efe94[] = "mission/message_shoptrial.dat";
static char data_020efb14[] = "mission/message_m004m005.dat";
static char data_020efb34[] = "mission/message_m006m007.dat";
static char data_020efdf4[] = "mission/message_wslot384.dat";
static char data_020efb54[] = "mission/message_pokewaza.dat";
static char data_020efb74[] = "mission/message_yakumono.dat";
static char data_020efb94[] = "mission/message_m009m010.dat";
static char data_020efd74[] = "mission/message_m003m004.dat";
static char data_020efbb4[] = "mission/message_m010m011.dat";
static char data_020efbd4[] = "mission/message_mcfisher.dat";
static char data_020efbf4[] = "mission/message_m012m013.dat";
static char data_020efc14[] = "mission/message_m013m014.dat";
static char data_020efc34[] = "mission/message_m014m016.dat";
static char data_020efc54[] = "mission/message_m016m018.dat";
static char data_020efc74[] = "mission/message_m011m012.dat";
static char data_020efc94[] = "mission/message_m018m020.dat";
static char data_020efcb4[] = "mission/message_m008mex1.dat";
static char data_020efcd4[] = "mission/message_m008m009.dat";
static char data_020efcf4[] = "mission/message_m007m008.dat";
static char data_020efd14[] = "mission/message_mex1m009.dat";
static char data_020efd34[] = "mission/message_m005m006.dat";
static char data_020efd54[] = "mission/message_wslot151.dat";
static char data_020efd94[] = "mission/message_wslot382.dat";
static char data_020efdb4[] = "mission/message_tutorial.dat";
static char data_020efdd4[] = "mission/message_wslot383.dat";
static char data_020efe14[] = "mission/message_m000m001.dat";
static char data_020efe34[] = "mission/message_m001m002.dat";
static char data_020efe54[] = "mission/message_m002m003.dat";
static char data_020efac0[] = "mission/message_contest.dat";
static char data_020efadc[] = "mission/message_opening.dat";
static char data_020efaf8[] = "mission/message_browser.dat";
static char data_020efa88[] = "mission/message_mcarena.dat";
static char data_020efaa4[] = "mission/message_operate.dat";
static char data_020efa6c[] = "mission/message_ending.dat";
static char data_020efa34[] = "mission/message_system.dat";
static char data_020efa50[] = "mission/message_record.dat";
static char data_020ef98c[] = "mission/message_arena.dat";
static char data_020ef9fc[] = "mission/message_title.dat";
static char data_020ef9a8[] = "mission/message_astro.dat";
static char data_020ef9c4[] = "mission/message_debug.dat";
static char data_020ef9e0[] = "mission/message_field.dat";
static char data_020efa18[] = "mission/message_commu.dat";
static char data_020ef970[] = "mission/message_menu.dat";
static char data_020ef910[] = "text/pokemon_bunrui.dat";
static char data_020ef928[] = "mission/message_tap.dat";
static char data_020ef940[] = "text/trial_typename.dat";
static char data_020ef958[] = "text/trial_rankname.dat";
static char data_020ef8b0[] = "text/scenario_name.dat";
static char data_020ef898[] = "text/yakumono_name.dat";
static char data_020ef8c8[] = "mission/message_rb.dat";
static char data_020ef8f8[] = "text/scenario_text.dat";
static char data_020ef8e0[] = "text/yakumono_text.dat";
static char data_020ef880[] = "text/pokemon_name.dat";
static char data_020ef858[] = "text/trial_text.dat";
static char data_020ef86c[] = "text/trial_name.dat";
static char data_020ef844[] = "text/item_name.dat";
static char data_020ef830[] = "text/item_text.dat";
static char data_020ef81c[] = "text/map_name.dat";
static char data_020ef808[] = "text/map_text.dat";
static char data_020ef7f4[] = "text/npc_name.dat";

static const Unk020df260 data_020df260[] = {
    {500, data_020ef7f4}, {501, data_020ef898}, {502, data_020ef8b0}, {503, data_020ef880}, {504, data_020ef910},
    {505, data_020ef81c}, {506, data_020ef844}, {507, data_020ef86c}, {508, data_020ef958}, {509, data_020ef940},
    {22, data_020eff94},  {23, data_020effb4},  {50, data_020efe14},  {51, data_020efe34},  {52, data_020efe54},
    {53, data_020efd74},  {54, data_020efb14},  {55, data_020efd34},  {56, data_020efb34},  {57, data_020efcf4},
    {58, data_020efcd4},  {59, data_020efb94},  {60, data_020efbb4},  {61, data_020efc74},  {62, data_020efbf4},
    {63, data_020efc14},  {64, data_020efc34},  {65, data_020efc54},  {66, data_020efc94},  {67, data_020efcb4},
    {68, data_020efd14},  {100, data_020efef4}, {200, data_020eff14}, {201, data_020ef98c}, {202, data_020ef98c},
    {203, data_020efaa4}, {204, data_020efac0}, {205, data_020ef9a8}, {998, data_020ef9c4}, {206, data_020eff34},
    {207, data_020efdb4}, {208, data_020efadc}, {224, data_020efa6c}, {209, data_020ef8c8}, {210, data_020ef928},
    {211, data_020ef9fc}, {212, data_020ef970}, {213, data_020efa18}, {214, data_020efe74}, {215, data_020efb54},
    {216, data_020efeb4}, {217, data_020efbd4}, {218, data_020efa88}, {217, data_020efbd4}, {219, data_020efed4},
    {220, data_020eff54}, {221, data_020effd4}, {222, data_020efff8}, {223, data_020eff74}, {225, data_020efd54},
    {226, data_020efd94}, {227, data_020efdd4}, {228, data_020efdf4}, {232, data_020efe94}, {231, data_020efaf8},
    {300, data_020ef9e0}, {301, data_020efb74}, {302, data_020efa34}, {303, data_020efa50}, {400, data_020ef8e0},
    {401, data_020ef8f8}, {403, data_020ef808}, {404, data_020ef830}, {405, data_020ef858}, {0, ""},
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
