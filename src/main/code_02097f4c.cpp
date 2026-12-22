#include "main/code_02097f4c.h"
#include "main/code_0206fd84.h"
#include "main/code_020d59ac.h"
#include "main/code_0201c21c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b447c.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "code_020d3510.h"
#include "main/code_02003260.h"
#include "main/code_020194b0.h"
#include "main/code_020147d4.h"
#include "main/code_0201a654.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static const Unk020deac8 data_020deac8[24] = {
    {0, 0, 0},        {0, 0x1f5, 0x10}, {1, 0x190, 0x10}, {0, 0x1fa, 0x10}, {1, 0x194, 0x10}, {0, 0x1f9, 0x10},
    {1, 0x193, 0x10}, {1, 0x1f6, 0x10}, {1, 0x191, 0x10}, {0, 0x1f4, 0x10}, {1, 0x12d, 0x10}, {1, 0, 0},
    {0, 0x1fb, 0x10}, {0, 0x1fc, 0x10}, {0, 0x1fd, 0x10}, {1, 0x195, 0x10}, {0, 0xd3, 0x10},  {1, 0xd5, 0x10},
    {0, 0xd8, 0x10},  {1, 0x12f, 0x10}, {1, 0xd7, 0x10},  {1, 0xce, 0x10},  {0, 0xd4, 0x10},  {0, 0x12e, 0x10},
};

static char data_020ec12c[] = "text/npc_name.dat";
static char data_020ec200[] = "text/scenario_text.dat";
static char data_020ec1d0[] = "text/yakumono_name.dat";
static char data_020ec1b8[] = "text/pokemon_name.dat";
static char data_020ec260[] = "mission/message_tap.dat";
static char data_020ec140[] = "text/map_text.dat";
static char data_020ec168[] = "text/item_text.dat";
static char data_020ec190[] = "text/trial_text.dat";
static char data_020ec290[] = "text/pokemon_bunrui.dat";
static char data_020ec278[] = "text/trial_rankname.dat";
static char data_020ed50c[] = "mission/message_missionex1a.dat";
static char data_020ed52c[] = "mission/message_missionex1b.dat";
static char data_020ed24c[] = "mission/message_mission001.dat";
static char data_020ed26c[] = "mission/message_mission002.dat";
static char data_020ed28c[] = "mission/message_mission003.dat";
static char data_020ed2ac[] = "mission/message_mission004.dat";
static char data_020ed38c[] = "mission/message_mission011.dat";
static char data_020ed2cc[] = "mission/message_mission005.dat";
static char data_020ed2ec[] = "mission/message_mission006.dat";
static char data_020ed30c[] = "mission/message_mission007.dat";
static char data_020ed32c[] = "mission/message_mission008.dat";
static char data_020ed34c[] = "mission/message_mission009.dat";
static char data_020ed36c[] = "mission/message_mission010.dat";
static char data_020ed3ac[] = "mission/message_mission012.dat";
static char data_020ed3cc[] = "mission/message_mission013.dat";
static char data_020ed3ec[] = "mission/message_mission014.dat";
static char data_020ed40c[] = "mission/message_mission015.dat";
static char data_020ed42c[] = "mission/message_mission016.dat";
static char data_020ed44c[] = "mission/message_mission017.dat";
static char data_020ed46c[] = "mission/message_mission018.dat";
static char data_020ed48c[] = "mission/message_mission019.dat";
static char data_020ed4ac[] = "mission/message_mission020.dat";
static char data_020ec7ac[] = "mission/message_quest039.dat";
static char data_020ed16c[] = "mission/message_quest068.dat";
static char data_020ed14c[] = "mission/message_quest013.dat";
static char data_020ed12c[] = "mission/message_quest078.dat";
static char data_020ed10c[] = "mission/message_quest070.dat";
static char data_020ed0ec[] = "mission/message_m001m002.dat";
static char data_020ed0cc[] = "mission/message_m002m003.dat";
static char data_020ed0ac[] = "mission/message_m003m004.dat";
static char data_020ed08c[] = "mission/message_m004m005.dat";
static char data_020ed06c[] = "mission/message_m005m006.dat";
static char data_020ed04c[] = "mission/message_m006m007.dat";
static char data_020ed02c[] = "mission/message_m007m008.dat";
static char data_020ed00c[] = "mission/message_m008m009.dat";
static char data_020ecfec[] = "mission/message_m009m010.dat";
static char data_020ecfcc[] = "mission/message_m010m011.dat";
static char data_020ece6c[] = "mission/message_quest021.dat";
static char data_020ecf8c[] = "mission/message_m012m013.dat";
static char data_020ecf6c[] = "mission/message_m013m014.dat";
static char data_020ecf4c[] = "mission/message_quest054.dat";
static char data_020ed1ac[] = "mission/message_mission100.dat";
static char data_020ed1cc[] = "mission/message_rangertest.dat";
static char data_020ec350[] = "mission/message_arena.dat";
static char data_020ec414[] = "mission/message_opening.dat";
static char data_020ec3c0[] = "mission/message_mcarena.dat";
static char data_020ec2fc[] = "mission/message_commu.dat";
static char data_020ec334[] = "mission/message_astro.dat";
static char data_020ed1ec[] = "mission/message_nameselect.dat";
static char data_020ece2c[] = "mission/message_quest053.dat";
static char data_020ec430[] = "mission/message_operate.dat";
static char data_020ec3a4[] = "mission/message_ending.dat";
static char data_020ec230[] = "text/scenario_name.dat";
static char data_020ec248[] = "text/trial_typename.dat";
static char data_020ec2e0[] = "mission/message_field.dat";
static char data_020ec2a8[] = "mission/message_menu.dat";
static char data_020ec318[] = "mission/message_debug.dat";
static char data_020ed18c[] = "mission/message_powerline.dat";
static char data_020ecd0c[] = "mission/message_quest051.dat";
static char data_020ed20c[] = "mission/message_dictionary.dat";
static char data_020ec62c[] = "mission/message_quest029.dat";
static char data_020ec3f8[] = "mission/message_browser.dat";
static char data_020ed22c[] = "mission/message_mcharapper.dat";
static char data_020ed4cc[] = "mission/message_freenpccity.dat";
static char data_020ed54c[] = "mission/message_freenpcnorth.dat";
static char data_020ed570[] = "mission/message_freenpcsouth.dat";
static char data_020ed4ec[] = "mission/message_freenpcwest.dat";
static char data_020ecbec[] = "mission/message_quest074.dat";
static char data_020ec5ec[] = "mission/message_quest031.dat";
static char data_020ec6ac[] = "mission/message_quest025.dat";
static char data_020ecb8c[] = "mission/message_quest012.dat";
static char data_020ec2c4[] = "mission/message_title.dat";
static char data_020ecb4c[] = "mission/message_wslot382.dat";
static char data_020ec388[] = "mission/message_record.dat";
static char data_020ec36c[] = "mission/message_system.dat";
static char data_020ec218[] = "mission/message_rb.dat";
static char data_020ec1e8[] = "text/yakumono_text.dat";
static char data_020ec154[] = "text/map_name.dat";
static char data_020ec17c[] = "text/item_name.dat";
static char data_020ec1a4[] = "text/trial_name.dat";
static char data_020ec3dc[] = "mission/message_contest.dat";
static char data_020eca2c[] = "mission/message_quest008.dat";
static char data_020eca0c[] = "mission/message_quest045.dat";
static char data_020ecc2c[] = "mission/message_quest050.dat";
static char data_020ec92c[] = "mission/message_quest007.dat";
static char data_020ec94c[] = "mission/message_quest005.dat";
static char data_020ec98c[] = "mission/message_quest002.dat";
static char data_020ec9ac[] = "mission/message_quest001.dat";
static char data_020eca4c[] = "mission/message_quest003.dat";
static char data_020eca6c[] = "mission/message_quest009.dat";
static char data_020ecacc[] = "mission/message_yakumono.dat";
static char data_020ecaec[] = "mission/message_quest067.dat";
static char data_020ecb2c[] = "mission/message_quest049.dat";
static char data_020ecbac[] = "mission/message_quest077.dat";
static char data_020ecc6c[] = "mission/message_quest033.dat";
static char data_020eccac[] = "mission/message_quest032.dat";
static char data_020ecd2c[] = "mission/message_quest017.dat";
static char data_020ecd4c[] = "mission/message_quest018.dat";
static char data_020ecdac[] = "mission/message_tutorial.dat";
static char data_020ecdcc[] = "mission/message_quest027.dat";
static char data_020ece0c[] = "mission/message_quest020.dat";
static char data_020ece8c[] = "mission/message_m016m018.dat";
static char data_020ec78c[] = "mission/message_quest062.dat";
static char data_020ecf2c[] = "mission/message_quest022.dat";
static char data_020ecf0c[] = "mission/message_m018m020.dat";
static char data_020ec46c[] = "mission/message_quest026.dat";
static char data_020ec70c[] = "mission/message_quest037.dat";
static char data_020ece4c[] = "mission/message_m014m016.dat";
static char data_020ec6cc[] = "mission/message_quest024.dat";
static char data_020ec4cc[] = "mission/message_quest030.dat";
static char data_020ec68c[] = "mission/message_quest061.dat";
static char data_020ec66c[] = "mission/message_quest057.dat";
static char data_020eccec[] = "mission/message_quest016.dat";
static char data_020ec54c[] = "mission/message_quest073.dat";
static char data_020ec60c[] = "mission/message_quest036.dat";
static char data_020ec58c[] = "mission/message_quest060.dat";
static char data_020ecc0c[] = "mission/message_m000m001.dat";
static char data_020ec72c[] = "mission/message_wslot383.dat";
static char data_020ec7cc[] = "mission/message_quest040.dat";
static char data_020ec7ec[] = "mission/message_quest063.dat";
static char data_020ec82c[] = "mission/message_quest042.dat";
static char data_020ec84c[] = "mission/message_quest064.dat";
static char data_020ec8ac[] = "mission/message_quest044.dat";
static char data_020ec8cc[] = "mission/message_quest065.dat";
static char data_020ecb0c[] = "mission/message_quest011.dat";
static char data_020ecaac[] = "mission/message_quest010.dat";
static char data_020ec9cc[] = "mission/message_quest004.dat";
static char data_020ec96c[] = "mission/message_quest006.dat";
static char data_020ecfac[] = "mission/message_m011m012.dat";
static char data_020ecb6c[] = "mission/message_wslot151.dat";
static char data_020ecccc[] = "mission/message_quest015.dat";
static char data_020ecd6c[] = "mission/message_quest052.dat";
static char data_020ecdec[] = "mission/message_quest019.dat";
static char data_020eceac[] = "mission/message_quest055.dat";
static char data_020ec76c[] = "mission/message_quest038.dat";
static char data_020ec74c[] = "mission/message_wslot384.dat";
static char data_020ec6ec[] = "mission/message_quest023.dat";
static char data_020ec4ec[] = "mission/message_quest058.dat";
static char data_020ec52c[] = "mission/message_quest059.dat";
static char data_020ec64c[] = "mission/message_quest028.dat";
static char data_020ecc4c[] = "mission/message_mcfisher.dat";
static char data_020ec5cc[] = "mission/message_pokewaza.dat";
static char data_020ec80c[] = "mission/message_quest041.dat";
static char data_020ec86c[] = "mission/message_quest075.dat";
static char data_020ec8ec[] = "mission/message_quest066.dat";
static char data_020ec9ec[] = "mission/message_quest047.dat";
static char data_020eca8c[] = "mission/message_quest048.dat";
static char data_020ecbcc[] = "mission/message_quest014.dat";
static char data_020ecd8c[] = "mission/message_quest069.dat";
static char data_020ececc[] = "mission/message_mex1m009.dat";
static char data_020ec48c[] = "mission/message_quest056.dat";
static char data_020ec4ac[] = "mission/message_quest072.dat";
static char data_020ec56c[] = "mission/message_quest034.dat";
static char data_020ec5ac[] = "mission/message_quest035.dat";
static char data_020ec88c[] = "mission/message_quest043.dat";
static char data_020ec90c[] = "mission/message_quest076.dat";
static char data_020ec44c[] = "mission/message_quest071.dat";
static char data_020eceec[] = "mission/message_m008mex1.dat";
static char data_020ec50c[] = "mission/message_quest079.dat";
static char data_020ecc8c[] = "mission/message_quest046.dat";
#pragma explicit_zero_data on
static char data_020ec128[] = "";
#pragma explicit_zero_data reset

static const Unk020debe8 data_020debe8[172] = {
    {0x1f4, data_020ec12c}, {0x1f5, data_020ec1d0}, {0x1f6, data_020ec230}, {0x1f7, data_020ec1b8},
    {0x1f8, data_020ec290}, {0x1f9, data_020ec154}, {0x1fa, data_020ec17c}, {0x1fb, data_020ec1a4},
    {0x1fc, data_020ec278}, {0x1fd, data_020ec248}, {0x16, data_020ed50c},  {0x17, data_020ed52c},
    {1, data_020ed24c},     {2, data_020ed26c},     {3, data_020ed28c},     {4, data_020ed2ac},
    {5, data_020ed2cc},     {6, data_020ed2ec},     {7, data_020ed30c},     {8, data_020ed32c},
    {9, data_020ed34c},     {0xa, data_020ed36c},   {0xb, data_020ed38c},   {0xc, data_020ed3ac},
    {0xd, data_020ed3cc},   {0xe, data_020ed3ec},   {0xf, data_020ed40c},   {0x10, data_020ed42c},
    {0x11, data_020ed44c},  {0x12, data_020ed46c},  {0x13, data_020ed48c},  {0x14, data_020ed4ac},
    {0x32, data_020ecc0c},  {0x33, data_020ed0ec},  {0x34, data_020ed0cc},  {0x35, data_020ed0ac},
    {0x36, data_020ed08c},  {0x37, data_020ed06c},  {0x38, data_020ed04c},  {0x39, data_020ed02c},
    {0x3a, data_020ed00c},  {0x3b, data_020ecfec},  {0x3c, data_020ecfcc},  {0x3d, data_020ecfac},
    {0x3e, data_020ecf8c},  {0x3f, data_020ecf6c},  {0x40, data_020ece4c},  {0x41, data_020ece8c},
    {0x42, data_020ecf0c},  {0x43, data_020eceec},  {0x44, data_020ececc},  {0x64, data_020ed1ac},
    {0xc8, data_020ed1cc},  {0xc9, data_020ec350},  {0xca, data_020ec350},  {0xcb, data_020ec430},
    {0xcc, data_020ec3dc},  {0xcd, data_020ec334},  {0x3e6, data_020ec318}, {0xce, data_020ed1ec},
    {0xcf, data_020ecdac},  {0xd0, data_020ec414},  {0xe0, data_020ec3a4},  {0xd1, data_020ec218},
    {0xd2, data_020ec260},  {0xd3, data_020ec2c4},  {0xd4, data_020ec2a8},  {0xd5, data_020ec2fc},
    {0xd6, data_020ed18c},  {0xd7, data_020ec5cc},  {0xd8, data_020ed20c},  {0xd9, data_020ecc4c},
    {0xda, data_020ec3c0},  {0xdb, data_020ed22c},  {0xdc, data_020ed4cc},  {0xdd, data_020ed54c},
    {0xde, data_020ed570},  {0xdf, data_020ed4ec},  {0xe1, data_020ecb6c},  {0xe2, data_020ecb4c},
    {0xe3, data_020ec72c},  {0xe4, data_020ec74c},  {0x12c, data_020ec2e0}, {0x12d, data_020ecacc},
    {0x12e, data_020ec36c}, {0x12f, data_020ec388}, {0x190, data_020ec1e8}, {0x191, data_020ec200},
    {0x193, data_020ec140}, {0x194, data_020ec168}, {0x195, data_020ec190}, {0xe7, data_020ec3f8},
    {0x385, data_020ec9ac}, {0x386, data_020ec98c}, {0x387, data_020eca4c}, {0x388, data_020ec9cc},
    {0x389, data_020ec94c}, {0x38a, data_020ec96c}, {0x38b, data_020ec92c}, {0x38c, data_020eca2c},
    {0x38d, data_020eca6c}, {0x38e, data_020ecaac}, {0x38f, data_020ecb0c}, {0x390, data_020ecb8c},
    {0x391, data_020ed14c}, {0x392, data_020ecbcc}, {0x393, data_020ecccc}, {0x394, data_020eccec},
    {0x395, data_020ecd2c}, {0x396, data_020ecd4c}, {0x397, data_020ecdec}, {0x398, data_020ece0c},
    {0x399, data_020ece6c}, {0x39a, data_020ecf2c}, {0x39b, data_020ec6ec}, {0x39c, data_020ec6cc},
    {0x39d, data_020ec6ac}, {0x39e, data_020ec46c}, {0x39f, data_020ecdcc}, {0x3a0, data_020ec64c},
    {0x3a1, data_020ec62c}, {0x3a2, data_020ec4cc}, {0x3a3, data_020ec5ec}, {0x3a4, data_020eccac},
    {0x3a5, data_020ecc6c}, {0x3a6, data_020ec56c}, {0x3a7, data_020ec5ac}, {0x3a8, data_020ec60c},
    {0x3a9, data_020ec70c}, {0x3aa, data_020ec76c}, {0x3ab, data_020ec7ac}, {0x3ac, data_020ec7cc},
    {0x3ad, data_020ec80c}, {0x3ae, data_020ec82c}, {0x3af, data_020ec88c}, {0x3b0, data_020ec8ac},
    {0x3b1, data_020eca0c}, {0x3b2, data_020ecc8c}, {0x3b3, data_020ec9ec}, {0x3b4, data_020eca8c},
    {0x3b5, data_020ecb2c}, {0x3b6, data_020ecc2c}, {0x3b7, data_020ecd0c}, {0x3b8, data_020ecd6c},
    {0x3b9, data_020ece2c}, {0x3ba, data_020ecf4c}, {0x3bb, data_020eceac}, {0x3bc, data_020ec48c},
    {0x3bd, data_020ec66c}, {0x3be, data_020ec4ec}, {0x3bf, data_020ec52c}, {0x3c0, data_020ec58c},
    {0x3c1, data_020ec68c}, {0x3c2, data_020ec78c}, {0x3c3, data_020ec7ec}, {0x3c4, data_020ec84c},
    {0x3c5, data_020ec8cc}, {0x3c6, data_020ec8ec}, {0x3c7, data_020ecaec}, {0x3c8, data_020ed16c},
    {0x3c9, data_020ecd8c}, {0x3ca, data_020ed10c}, {0x3cb, data_020ec44c}, {0x3cc, data_020ec4ac},
    {0x3cd, data_020ec54c}, {0x3ce, data_020ecbec}, {0x3cf, data_020ec86c}, {0x3d0, data_020ec90c},
    {0x3d1, data_020ecbac}, {0x3d2, data_020ed12c}, {0x3d3, data_020ec50c}, {0, data_020ec128},
};

static u16 data_020ed594[54] = {
    0x41, 0x61, 0x42, 0x62, 0x43, 0x63, 0x44, 0x64, 0x45, 0x65, 0x46, 0x66, 0x47, 0x67, 0x48, 0x68, 0x49, 0x69,
    0x4a, 0x6a, 0x4b, 0x6b, 0x4c, 0x6c, 0x4d, 0x6d, 0x4e, 0x6e, 0x4f, 0x6f, 0x50, 0x70, 0x51, 0x71, 0x52, 0x72,
    0x53, 0x73, 0x54, 0x74, 0x55, 0x75, 0x56, 0x76, 0x57, 0x77, 0x58, 0x78, 0x59, 0x79, 0x5a, 0x7a, 0,    0,
};

void func_020989b8(u16 *a) {
    s32 i;
    s32 j;
    for (i = 1; a[i] != 0; i++) {
        for (j = 0; data_020ed594[j * 2] != 0; j++) {
            if (a[i] == data_020ed594[j * 2]) {
                a[i] = data_020ed594[j * 2 + 1];
                break;
            }
        }
    }
    if (a[0] == 0x4d && a[1] == 0x72 && a[2] == 0x2d) {
        s32 k;
        s32 l;
        for (k = 3; a[k] != 0; k++) {
            for (l = 0; data_020ed594[l * 2] != 0; l++) {
                if (a[k] == data_020ed594[l * 2 + 1]) {
                    a[k] = data_020ed594[l * 2];
                    return;
                }
            }
        }
    }
}

const char *func_0209898c(u32 a) {
    u32 k = a >> 16;
    s32 i;
    for (i = 0; data_020debe8[i].mUnk_00 != 0; i++) {
        if (k == data_020debe8[i].mUnk_00) {
            return data_020debe8[i].mUnk_04;
        }
    }
    return data_020debe8[0].mUnk_04;
}

void func_02098974(u16 *a, char *b) {
    while (*b != 0) {
        *a++ = *b++;
    }
    *a = 0;
}

void func_02098950(Unk02097f4c *a) {
    a->mUnk_0a = 0;
    a->mUnk_08 = a->mUnk_0a;
    a->mUnk_0c = 0;
    a->mUnk_14 = 0;
    a->mUnk_10 = a->mUnk_14;
    a->mUnk_1c = 0;
    a->mUnk_18 = a->mUnk_1c;
    a->mUnk_24 = 0;
    a->mUnk_20 = a->mUnk_24;
    a->mUnk_00 = 1;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void func_0209892c(Unk02097f4c *a) {
    a->mUnk_0a = 0;
    a->mUnk_08 = a->mUnk_0a;
    a->mUnk_0c = 0;
    a->mUnk_14 = 0;
    a->mUnk_10 = a->mUnk_14;
    a->mUnk_1c = 0;
    a->mUnk_18 = a->mUnk_1c;
    a->mUnk_24 = 0;
    a->mUnk_20 = a->mUnk_24;
    a->mUnk_00 = 1;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

u16 *func_02098914(void *a, u16 *b, u16 *c) {
    while (*c != 0) {
        *b++ = *c++;
    }
    *b = 0;
    return b;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

u16 *func_02098900(void *a, u16 *b, u16 *c) {
    while (*b != 0) {
        b++;
    }
    return func_02098914(a, b, c);
}

#pragma thumb on

s32 func_02098814(void *a, s32 b) {
    switch (b) {
        case 0xfff0:
            return 4;
        case 0xfff5:
            return 3;
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
        case 0x702:
        case 0xff08:
        case 0xff09:
        case 0xff0a:
        case 0xff0c:
        case 0xff0d:
        case 0xff10:
        case 0xff28:
        case 0xff29:
        case 0xfff1:
        case 0xfff2:
        case 0xfff4:
            return 2;
        default:
            return 1;
    }
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

u16 *func_02098448(Unk02097f4c *a, u16 *b, u16 *c) {
    s32 g;
    u16 *f;
    char *e;
    u16 *d = (u16 *) func_020b20e8(0x80);
    e = (char *) func_020b20e8(12);
    f = c;
    g = 0;
    char k[12];
    u16 l;
    Unk020194b0 *q;
    s32 m;
    for (; (l = *b) != 0; b++) {
        if (g == 0) {
            if (l == 2) {
                g = 1;
            } else {
                s32 n = func_02098814(a, l);
                for (m = 0; m < n; m++) {
                    *c++ = *b++;
                }
                b--;
            }
        } else {
            *c = 0;
            switch (*b) {
                case 3:
                    g = 0;
                    break;
                case 0x101:
                    q = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0];
                    c = func_02098448(a, &q->mUnk_002, c);
                    break;
                case 0x201:
                    func_0209836c(a, a->mUnk_08 | 0x01f70000, d);
                    func_020989b8(d);
                    c = func_02098900(a, c, d);
                    break;
                case 0x301:
                    func_0209836c(a, a->mUnk_0a | 0x01f70000, d);
                    func_020989b8(d);
                    c = func_02098900(a, c, d);
                    break;
                case 0x702:
                    b++;
                    func_0209836c(a, *b | 0x01f70000, d);
                    func_020989b8(d);
                    c = func_02098900(a, c, d);
                    break;
                case 0x401:
                    func_0209836c(a, a->mUnk_0c | 0x01f70000, d);
                    func_020989b8(d);
                    c = func_02098900(a, c, d);
                    break;
                case 0x501:
                    func_0209836c(a, a->mUnk_10 | 0x01f50000, d);
                    c = func_02098900(a, c, d);
                    break;
                case 0x601:
                    func_0209836c(a, a->mUnk_14 | 0x01f50000, d);
                    c = func_02098900(a, c, d);
                    break;
                case 0x801:
                    if (a->mUnk_00 == 1) {
                        sprintf(e, data_020ed600, a->mUnk_18);
                    } else {
                        func_020d59ac((char *) k, data_020ed604);
                        k[2] = a->mUnk_04 + 48;
                        sprintf(e, k, a->mUnk_18);
                    }
                    func_02098974(d, e);
                    c = func_02098900(a, c, d);
                    break;
                case 0x901:
                    if (a->mUnk_00 == 1) {
                        sprintf(e, data_020ed600, a->mUnk_1c);
                    } else {
                        func_020d59ac((char *) k, data_020ed604);
                        k[2] = a->mUnk_04 + 48;
                        sprintf(e, k, a->mUnk_1c);
                    }
                    func_02098974(d, e);
                    c = func_02098900(a, c, d);
                    break;
                case 0xff28:
                    b++;
                    func_0209836c(a, *b | 0x01f90000, d);
                    c = func_02098900(a, c, d);
                    break;
                case 0xff29:
                    b++;
                    func_0209836c(a, *b | 0x01f60000, d);
                    c = func_02098900(a, c, d);
                    break;
                case 0xff2a:
                    if (a->mUnk_20 != 0) {
                        c = func_02098900(a, c, (u16 *) a->mUnk_20);
                    }
                    break;
                case 0xff2b:
                    if (a->mUnk_24 != 0) {
                        c = func_02098900(a, c, (u16 *) a->mUnk_24);
                    }
                    break;
                case 0xff2c:
                    sprintf(e, data_020ed600, func_0201c21c(data_020f18b8, 0x10007e));
                    func_02098974(d, e);
                    c = func_02098900(a, c, d);
                    break;
                case 0xff2d:
                    sprintf(e, data_020ed600, func_0201c21c(data_020f18b8, 0x1000cf));
                    func_02098974(d, e);
                    c = func_02098900(a, c, d);
                    break;
                case 0xff2e:
                    sprintf(e, data_020ed600, func_0201c21c(data_020f18b8, 0x1000cd));
                    func_02098974(d, e);
                    c = func_02098900(a, c, d);
                    break;
            }
        }
    }
    *c = 0;
    a->mUnk_28 = (u32) ((u8 *) c - (u8 *) f) >> 1;
    func_020b20b0(e);
    func_020b20b0(d);
    return c;
}

static inline s32 func_020982c0_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

u32 func_0209836c(Unk02097f4c *a, u32 b, u16 *c) {
    FSFile f;
    Unk020982c0C d;
    u32 g = 0;
    s32 h;
    Unk020982c0B *p;
    if ((b >> 16) != 1000) {
        func_020cbe2c(&f);
        const char *q = func_0209898c(b);
        d.mUnk_00 = 0;
        if (func_020b45b8(&f, q) != 0) {
            func_020b44a0(&f, &d.mUnk_00, 4);
            func_020b44a0(&f, d.mUnk_04, d.mUnk_00);
            h = 1;
        } else {
            h = 0;
        }
        if (h != 0) {
            u32 i = b & 0xffff;
            u32 j = d.mUnk_04[i];
            g = (d.mUnk_04[i + 1] - j) << 2;
            func_020b447c(&f, d.mUnk_00 + (j << 2) + 4);
            func_020b44a0(&f, c, g);
        }
        d.mUnk_00 = 0;
        if (func_020982c0_inline(&f) != 0) {
            FS_CloseFile(&f);
        }
    } else {
        u32 i = b & 0xffff;
        u16 j;
        u16 *t;
        p = (Unk020982c0B *) data_020f18b4->mUnk_154;
        t = p->mUnk_04;
        j = t[i];
        g = (t[i + 1] - j) << 2;
        MIi_CpuCopy16((u8 *) p + (p->mUnk_00 + (j << 2) + 4), c, g + 2);
    }
    return g;
}

u16 *func_02098350(UnkStruct_02097f74 *a, Unk020982c0B *b, s32 c) {
    s32 d = b->mUnk_00;
    return (u16 *) ((u8 *) b + (d + (b->mUnk_04[c & 0xffff] << 2) + 4));
}

u32 func_020982c0(Unk02097f4c *a, u32 b, u16 *c) {
    u16 d[4098];
    u32 e;
    u16 *f;
    d[0] = 0;
    e = func_0209836c(a, b, d);
    f = (u16 *) func_020b20e8((e + 16) * 2);
    func_02098448(a, func_020981dc(a, f, d), d);
    MIi_CpuCopy16(d, c, a->mUnk_28 * 2 + 2);
    func_020b20b0(f);
    return e;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

u16 *func_020981dc(void *a, u16 *b, u16 *c, ...) {
    u16 *d = b;
    s32 e = 1;
    s32 f;
    s32 g;
    u16 *h;
    while (*c != 0) {
        switch (*c) {
            case 0xff27:
                h = c;
                c += 2;
                f = func_0201c21c(data_020f18b8, h[1] | 0x100000);
                break;
            case 0xff20:
                c++;
                break;
            default:
                if (func_0209814c(a, *c, 0, 0, 0) != 0) {
                    h = c;
                    c++;
                    g = *h;
                    c++;
                    if (func_0209814c(a, g, f, h[1], e) != 0) {
                        if (func_0209814c(a, *c, 0, 0, 0) == 0) {
                            func_020980fc(a, &b, &c);
                        }
                    } else {
                        func_02098084(a, &c);
                    }
                } else {
                    g = func_02098814(a, *c);
                    while (g-- != 0) {
                        *b++ = *c++;
                    }
                }
                break;
        }
    }
    *b = *c;
    return d;
}

#pragma thumb on

s32 func_0209814c(void *a, s32 b, s32 c, s32 d, s32 e) {
    s32 r = 1;
    switch (b) {
        case 0:
        case 0xff20:
        case 0xff27:
            if (e != 0) {
                r = 0;
            }
            break;
        case 0xff21:
            if (e != 0 && c != d) {
                r = 0;
            }
            break;
        case 0xff22:
            if (e != 0 && c >= d) {
                r = 0;
            }
            break;
        case 0xff23:
            if (e != 0 && c > d) {
                r = 0;
            }
            break;
        case 0xff24:
            if (e != 0 && c <= d) {
                r = 0;
            }
            break;
        case 0xff25:
            if (e != 0 && c < d) {
                r = 0;
            }
            break;
        case 0xff26:
            if (e != 0 && c == d) {
                r = 0;
            }
            break;
        default:
            r = 0;
            break;
    }
    return r;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void func_020980fc(void *a, u16 **b, u16 **c) {
    s32 z = 0;
    while (!func_0209814c(a, **c, z, z, z)) {
        s32 i;
        s32 n;
        n = func_02098814(a, **c);
        for (i = z; i < n; i++) {
            **b = **c;
            *b += 1;
            *c += 1;
        }
    }
}

void func_02098084(void *a, u16 **b) {
    s32 d = 0;
    s32 z = d;
    while (d == 0) {
        if (func_0209814c(a, **b, z, z, z)) {
            u16 v = **b;
            switch (v) {
                case 0xff27:
                    *b += 4;
                    break;
                case 0:
                case 0xff20:
                    d = 1;
                    break;
                default:
                    *b += 2;
                    break;
            }
        } else {
            d = 1;
        }
    }
    d = 0;
    while (!func_0209814c(a, **b, d, d, d)) {
        *b += 1;
    }
}

#pragma thumb on

UnkStruct_02097f74::UnkStruct_02097f74() {
    func_02098950(this);
    if (data_020f474c == 0) {
        data_020f474c = this;
    }
    mUnk_2c = (u16 *) func_020b20e8(0x800);
}

UnkStruct_02097f74::~UnkStruct_02097f74() {
    if (data_020f474c == this) {
        data_020f474c = 0;
    }
    func_020b20b0(mUnk_2c);
}

u16 *func_02098000(UnkStruct_02097f74 *a, u32 b, u8 c) {
    u32 t[4] = {
        0x01f700d5,
        0x01f700d6,
        0x01f700d7,
        0x01f700d8,
    };
    if (b == 0xd5) {
        b = t[c];
    }
    func_0209836c(a, b | 0x01f70000, a->mUnk_2c);
    return a->mUnk_2c;
}

u16 *func_02097fc4(UnkStruct_02097f74 *a, u32 b, u8 c) {
    u32 t[4] = {
        0x01f800d5,
        0x01f800d6,
        0x01f800d7,
        0x01f800d8,
    };
    if (b == 0xd5) {
        b = t[c];
    }
    func_0209836c(a, b | 0x01f80000, a->mUnk_2c);
    return a->mUnk_2c;
}

u16 *func_02097f74(UnkStruct_02097f74 *a, s32 b, u32 c) {
    if (data_020deac8[b].mUnk_00 == 0) {
        func_0209836c(a, c | (data_020deac8[b].mUnk_04 << data_020deac8[b].mUnk_08), a->mUnk_2c);
    } else {
        func_020982c0(a, c | (data_020deac8[b].mUnk_04 << data_020deac8[b].mUnk_08), a->mUnk_2c);
    }
    return a->mUnk_2c;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void func_02097f4c(Unk02097f4c *a, Unk02097f4c *b) {
    b->mUnk_08 = a->mUnk_08;
    b->mUnk_0a = a->mUnk_0a;
    b->mUnk_0c = a->mUnk_0c;
    b->mUnk_10 = a->mUnk_10;
    b->mUnk_14 = a->mUnk_14;
    b->mUnk_18 = a->mUnk_18;
    b->mUnk_1c = a->mUnk_1c;
    b->mUnk_20 = a->mUnk_20;
    b->mUnk_24 = a->mUnk_24;
}

#pragma thumb off
#pragma thumb on
