#include "main/code_0206fd84.h"
#include "main/code_02029ee4.h"
#include "main/code_02029d60.h"
#include "main/code_02029ab4.h"
#include "main/code_02029640.h"
#include "main/code_0202a088.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "main/code_020b44a0.h"
#include "main/code_02029f5c.h"
#include "main/code_0208fc40.h"
#include "main/code_020d93b4.h"
#include "main/code_02029e68.h"
#include "main/code_02090068.h"
#include "main/code_02006e80.h"
#include "main/code_02095d48.h"
#include "code_020c5034.h"
#include "code_020c4fd4.h"
#include "main/code_020b6508.h"
#include "main/code_0201dba4.h"
#include "main/code_02003260.h"
#include "main/code_0202a140.h"
#include "file_archive_access_7.h"
#include "main/code_020b20b0.h"
#include "main/code_0200140c.h"
#include "main/code_020b46d8.h"
#include "main/code_020296f4.h"
#include "main/code_02001af4.h"
#include "main/code_02001650.h"
#include "main/code_020b20e8.h"
#include "main/code_020020d4.h"
#include "main/code_020b7ac8.h"
#include "main/code_020201f0.h"
#include "main/code_020346f0.h"
#include "main/code_020b2624.h"
#include "main/code_020b2760.h"
#include "main/code_020b2690.h"
#include "main/code_02063534.h"
#include "main/code_02000b88.h"
#include "main/code_020202dc.h"
#include "main/code_02020294.h"
#include "main/code_020200cc.h"
#include "main/code_02020470.h"
#include "main/code_02065c30.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b688.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b708.h"
#include "main/code_0202c330.h"
#include "main/code_020179d8.h"
#include "main/code_02017b34.h"
#include "main/code_02016f20.h"
#include "main/code_02096248.h"
#include "registers.h"
#include "main/code_0206facc.h"
#include "main/code_020147d4.h"
#include "main/code_02047210.h"
#include "main/code_02007bc4.h"
#include "main/code_02001afc.h"
#include "main/code_02097e70.h"
#include "main/code_02098a3c.h"
#include "main/code_02062700.h"
#include "main/code_020203f8.h"
#include "main/code_0202a074.h"
#include "main/code_02029e84.h"
#include "main/code_0202c408.h"
#include "main/code_02097f4c.h"
#include "main/code_0201c21c.h"
#include "main/code_0204fef8.h"
#include "main/code_020194b0.h"
#include "main/code_0203f27c.h"
#include "main/code_02040018.h"
#include "main/code_02044bd4.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_02018fcc.h"
#include "main/code_0202b61c.h"
#include "main/code_0201950c.h"
#include "sound_archive_load.h"
#include "main/code_0202b680.h"
#include "main/code_02097b48.h"
#include "main/code_0209abc0.h"
#include "main/code_0201a5c8.h"
#include "main/code_02048acc.h"
#include "main/code_02019218.h"
#include "main/code_0201cf50.h"
#include "main/code_0201a654.h"
#include "main/code_02003e88.h"
#include "code_020c4954.h"
#include "main/code_0202025c.h"
#include "main/code_02029eb4.h"
#include "main/code_020c4000.h"
#include "main/code_020a8bb4.h"
#include "main/code_02012ef4.h"
#include "main/code_0201d5c4.h"
#include "main/code_02019208.h"
#include "code_020c1f28.h"
#include "main/code_02017a30.h"
#include "main/code_0201f150.h"
#include "main/code_02022808.h"
#include "main/code_020295fc.h"
#include "main/code_02090c28.h"
#include "main/code_0201d5a8.h"
#include "main/code_02065b34.h"
#include "main/code_02065d68.h"
#include "main/code_0201a3d8.h"
#include "main/code_02096af4.h"
#include "cpu_copy_fill_2.h"
#include "main/code_0206b4ac.h"
#include "main/code_02019288.h"
#include "main/code_0201a104.h"
#include "main/code_0201a2ec.h"
#include "main/code_02062970.h"
#include "main/code_020aee8c.h"
#include "main/code_0202ad04.h"
#include "main/code_0202c370.h"
#include "main/code_020627e0.h"
#include "main/code_02062958.h"
#include "main/code_02062718.h"
#include "main/code_02062ea0.h"
#include "main/code_02063260.h"
#include "main/code_02062d9c.h"
#include "main/code_02062244.h"
#include "main/code_0206efd8.h"
#include "main/code_0206e858.h"
#include "main/code_0206ec18.h"
#include "main/code_0206a390.h"
#include "main/code_020b2bd4.h"
#include "fixed_vector_math.h"

static char data_020e9094[] = "menubg/menu_capture3_nPalt.dat";
static char data_020e8d70[] = "menu/icon_profile.dat";
static char data_020e8e18[] = "mainmenu/icon_rnet8.dat";
static char data_020eb218[] = "menu/icon_zukanwaza.dat";
static char data_020eb2d8[] = "menubg/menu_back.dat";
static char data_020eb2f0[] = "menu_backDesc";
static char data_020eb550[] = "menubg/menu_toumei.dat";
static char data_020eb568[] = "menu_toumeiDesc";
static char data_020eb474[] = "menubg/menu_rangertest.dat";
static char data_020eb490[] = "menu_rangertestDesc";
static char data_020eb4a4[] = "menubg/menu_rangertest_b.dat";
static char data_020eb4c4[] = "menu_rangertest_bDesc";
static char data_020eb404[] = "menubg/menu_capturecompe.dat";
static char data_020eb424[] = "menu_capturecompeDesc";
static char data_020eb43c[] = "menubg/menu_capturecompe_b.dat";
static char data_020eb3c4[] = "menubg/menu_create.dat";
static char data_020eb3dc[] = "menu_createDesc";
static char data_020eb398[] = "menubg/menu_create2.dat";
static char data_020eb3b0[] = "menu_create2Desc";
static char data_020eb2a0[] = "menubg/menu_mes3x.dat";
static char data_020eb2b8[] = "menu_mes3xDesc";
static char data_020eb300[] = "poke_menuDesc";
static char data_020ead2c[] = "menu/pokemon_filename.dat";
static char data_020ead60[] = "pokemon_filename";

static char data_020ead1c[] = "standObjDesc";
static char data_020eb158[] = "menubg/poke_menu.dat";
static char data_020eb170[] = "menubg/menu_yaku.dat";

static const Unk0207e270B data_020de488 = {{0x32, 0x32, 0x32, 0x32}};
static u8 data_020e84d8[1] = {6};
static u8 data_020e84dc[1] = {0x22};
static u8 data_020e84e0[1] = {0x16};
static u8 data_020e84e4[1] = {0x18};
static u8 data_020e84e8[1] = {0x12};
static u8 data_020e84ec[1] = {0x20};
static u8 data_020e84f0[1] = {0xd};
static u16 data_020e84f4[1] = {0x10ee};
static u8 data_020e84f8[2] = {0xd, 6};
static u8 data_020e84fc[2] = {0x1b, 6};
static u8 data_020e8500[2] = {0x23, 0x24};
static u16 data_020e8504[1] = {0x1880};
static u8 data_020e8508[2] = {0x21, 6};
static u16 data_020e850c[1] = {0xae10};
static u8 data_020e8510[2] = {0x1c, 0x20};
static u16 data_020e8514[1] = {0xaeee};
static u8 data_020e8518[2] = {0xe, 0xf};
static u16 data_020e851c[1] = {0x9c80};
static u8 data_020e8520[2] = {0x1a, 6};
static u8 data_020e8524[3] = {0x16, 0x13, 0x18};
static u8 data_020e8528[3] = {0x1c, 0x1d, 0x20};
static u8 data_020e852c[3] = {0x16, 0x17, 0x18};
static Unk020ea5ccB data_020e8530[1] = {{0xb0, 0x85}};
static u16 data_020e8534[2] = {0x5c38, 0x5cc8};
static u16 data_020e8538[2] = {0x5438, 0x54c8};
static u32 data_020e853c[1] = {0xd40030};
static u8 data_020e8540[4] = {0x1c, 0x1d, 0x1e, 0x20};
static u16 data_020e8544[2] = {0x1c80, 0x9c80};
static u16 data_020e8548[2] = {0x20, 0};
static u16 data_020e854c[2] = {0x6e5a, 0x6ea4};
static u16 data_020e8550[3] = {0x3c38, 0x3cc8, 0x9c80};
static u16 data_020e8558[3] = {0xae10, 0xaeee, 0x10ee};
static u8 data_020e8560[6] = {4, 1, 0x14, 8, 2, 6};
static u8 data_020e8568[7] = {4, 1, 0x14, 8, 2, 5, 6};
static u8 data_020e8570[7] = {4, 1, 9, 0x14, 8, 2, 6};
static u8 data_020e8578[7] = {4, 1, 7, 0x14, 8, 2, 6};
static u8 data_020e8588[8] = {4, 1, 7, 9, 0x14, 8, 2, 6};
static u8 data_020e85a0[8] = {4, 1, 7, 0x14, 8, 2, 5, 6};
static u8 data_020e85a8[8] = {4, 1, 9, 0x14, 8, 2, 5, 6};
static u8 data_020e85c0[8] = {0x1b, 0x1c, 3, 0x1d, 0x16, 0x1e, 0x10, 0x1f};
static u16 data_020e85c8[4] = {0x1c80, 0x5c38, 0x5cc8, 0x9c80};
static u8 data_020e85dc[9] = {4, 1, 7, 9, 0x14, 8, 2, 5, 6};
static u8 data_020e8600[10] = {0, 0, 1, 2, 3, 4, 5, 6, 9, 0x10};
static u16 data_020e8660[6] = {0x7c42, 0x3c42, 0x1c80, 0x3cbe, 0x7cbe, 0x9c80};
static Unk020ea5ccB data_020e878c[3] = {{0xb0, 0x85}, {0xb0, 0x19}, {0xb0, 0x34}};
static Unk020ea5ccB data_020e87bc[3] = {{8, 0x85}, {8, 0x19}, {0x60, 0x19}};
static u16 data_020e883c[7] = {0x8449, 0x4f3a, 0x235f, 0x23a1, 0x4fc6, 0x84b7, 0x9c80};
static u16 data_020e88ec[8] = {0x894e, 0x5c38, 0x2f4e, 0x1c80, 0x2fb2, 0x5cc8, 0x89b2, 0x9c80};
static u32 data_020e895c[4] = {0xd4002f, 0xd40035, 0xd40042, 0xd40043};
static u32 data_020e896c[4] = {0xd4002f, 0xd40062, 0xd40063, 0xd40064};
static u32 data_020e897c[4] = {0xd4002f, 0xd40065, 0xd40066, 0xd40067};
static u32 data_020e898c[4] = {0xd4002f, 0xd40030, 0xd40033, 0xd40038};
static Unk020ea5ccB data_020e899c[4] = {{8, 0x85}, {8, 0x19}, {0x60, 0x19}, {0x60, 0x34}};
static u32 data_020e89ac[3] = {0xd4002f, 0xd4005f, 0xd40060};
static u16 data_020e8a50[9] = {0x8d52, 0x673a, 0x3c42, 0x2067, 0x2099, 0x3cbe, 0x67c6, 0x8dae, 0x9c80};
static u32 data_020e8bcc[5] = {0xd40068, 0xd40030, 0xd40031, 0xd40036, 0xd40032};
static u32 data_020e8bf4[5] = {0xd4002f, 0xd40030, 0xd40033, 0xd40035, 0xd40038};
static Unk020ea5ccB data_020e8c1c[5] = {{0xb0, 0x85}, {0xb0, 0x19}, {0xb0, 0x34}, {0xb0, 0x4f}, {0xb0, 0x6a}};
static Unk020ea5ccB data_020e8c30[5] = {{8, 0x85}, {8, 0x19}, {0x60, 0x19}, {0x60, 0x34}, {0x60, 0x4f}};
static u32 data_020e8e30[6] = {0xd4002f, 0xd40031, 0xd4005f, 0xd40037, 0xd40062, 0xd40065};
static Unk020ea5ccB data_020e8e60[6] = {{8, 0x85}, {8, 0x19}, {0x60, 0x19}, {0x60, 0x34}, {0x60, 0x4f}, {0x60, 0x6a}};
static u8 data_020e9074[32] = {0,    4,    0xf, 6,    6,   6,    0,   0xd, 0x13, 7,   1, 2, 3, 9, 0xc, 0x12,
                               0x11, 0x11, 5,   0x10, 0xa, 0x14, 0xb, 0xb, 0xe,  0xd, 8, 0, 0, 0, 0,   0};
static u32 data_020e9338[9] = {0xd40039, 0xd4003a, 0xd4003b, 0xd4003c, 0xd4003d,
                               0xd4003e, 0xd4003f, 0xd40040, 0xd40041};
static u32 data_020e935c[9] = {0xd4002f, 0xd40043, 0xd40049, 0xd40047, 0xd4004a,
                               0xd40048, 0xd40054, 0xd4004b, 0xd40051};
static Unk020ea5ccB data_020e9380[9] = {{8, 0x85},    {8, 0x19},    {0x60, 0x19}, {0x60, 0x34}, {0x60, 0x4f},
                                        {0x60, 0x6a}, {0xb0, 0x19}, {0xb0, 0x34}, {0xb0, 0x4f}};
static Unk020e93a4 data_020e93a4[20] = {{0, -1}, {1, 8},  {0, 2}, {1, 4},  {0, 4},  {1, 2},  {1, 6},
                                        {0, 8},  {0, -1}, {0, 0}, {0, 6},  {1, 10}, {0, 10}, {0, 12},
                                        {0, 14}, {0, -1}, {1, 0}, {0, -1}, {0, -1}, {0, 0}};
static u32 data_020e93cc[10] = {0xd4002f, 0xd40042, 0xd4004d, 0xd4004f, 0xd4004e,
                                0xd40050, 0xd40045, 0xd40046, 0xd40052, 0xd40055};
static Unk020ea5ccB data_020e93f4[10] = {{8, 0x85},    {8, 0x19},    {0x60, 0x19}, {0x60, 0x34}, {0x60, 0x4f},
                                         {0x60, 0x6a}, {0xb0, 0x19}, {0xb0, 0x34}, {0xb0, 0x4f}, {0xb0, 0x6a}};
static u32 data_020e941c[11] = {0xd4002f, 0xd40033, 0xd40039, 0xd4003a, 0xd4003b, 0xd4003c,
                                0xd4003d, 0xd4003e, 0xd4003f, 0xd40040, 0xd40041};
static u32 data_020e9448[11] = {0xd4002f, 0xd40038, 0xd40001, 0xd40001, 0xd40001, 0xd40001,
                                0xd40001, 0xd40001, 0xd40001, 0xd40001, 0xd40001};
static Unk020ea5ccB data_020e9474[11] = {{8, 0x85},    {8, 0x19},    {0x60, 0x19}, {0x60, 0x34},
                                         {0x60, 0x4f}, {0x60, 0x6a}, {0x60, 0x85}, {0xb0, 0x19},
                                         {0xb0, 0x34}, {0xb0, 0x4f}, {0xb0, 0x6a}};
static Unk020ea5ccB data_020e94a0[11] = {{8, 0x85},    {8, 0x19},    {0x60, 0x19}, {0x60, 0x34},
                                         {0x60, 0x4f}, {0x60, 0x6a}, {0x60, 0x85}, {0xb0, 0x19},
                                         {0xb0, 0x34}, {0xb0, 0x4f}, {0xb0, 0x6a}};
static u32 data_020e94d0[17] = {0xd40044, 0xd40045, 0xd40046, 0xd40047, 0xd40048, 0xd40049,
                                0xd4004a, 0xd4004b, 0xd4004c, 0xd4004d, 0xd4004e, 0xd4004f,
                                0xd40050, 0xd40051, 0xd40052, 0xd40053, 0xd40054};
static u32 data_020e9560[19] = {0xd40056, 0xd40045, 0xd40046, 0xd40047, 0xd40048, 0xd40049, 0xd4004a,
                                0xd4004b, 0xd4004c, 0xd4004d, 0xd4004e, 0xd4004f, 0xd40050, 0xd40051,
                                0xd40052, 0xd40053, 0xd40054, 0xd40055, 0xd40055};
static Unk020e95ac data_020e95ac[21] = {
    {0x28, 0x7b}, {0x2c, 0x67}, {0x15, 0x5c}, {0x3d, 0x7f}, {0x5e, 0x5c}, {0x8c, 0x5c}, {0xac, 0x64},
    {0xc5, 0x5c}, {0xc5, 0x6c}, {0xac, 0x7d}, {0xac, 0xb1}, {0x73, 0xa0}, {0x87, 0x9c}, {0x87, 0x90},
    {0x64, 0x84}, {0x64, 0x6c}, {0x64, 0x4c}, {0x68, 0x3c}, {0x6d, 0x27}, {0x62, 0x17}, {0x78, 0x17},
};
static const char *data_020e8580[2] = {"menubg/menu_capcolPalt.dat", "menubg/menu_capcol_bPalt.dat"};
static UnkStruct_020e89dc data_020e89dc[1] = {{0, "font10x11.dat", (s32) "ptbl10x11.dat", 0xa, 0xe, {0, 0}}};
static const char *data_020e9514[19] = {
    data_020e9094,
    "menubg/menu_capture3_fPalt.dat",
    "menubg/menu_capture3_pPalt.dat",
    "menubg/menu_capture3_gPalt.dat",
    "menubg/menu_capture3_fyPalt.dat",
    "menubg/menu_capture3_inPalt.dat",
    "menubg/menu_capture3_rPalt.dat",
    "menubg/menu_capture3_ghPalt.dat",
    data_020e9094,
    "menubg/menu_capture3_frPalt.dat",
    "menubg/menu_capture3_wPalt.dat",
    "menubg/menu_capture3_elPalt.dat",
    "menubg/menu_capture3_grPalt.dat",
    "menubg/menu_capture3_iPalt.dat",
    "menubg/menu_capture3_espPalt.dat",
    data_020e9094,
    "menubg/menu_capture3_evPalt.dat",
    data_020e9094,
    data_020e9094,
};
static UnkStruct_020e9c34 data_020e9c34[10] = {
    {0xd40007, 9, 2, 1, 6, 0}, {0xd4000b, 9, 2, 1, 6, 0}, {0xd4000e, 9, 2, 1, 6, 0}, {0xd40008, 4, 2, 1, 4, 0},
    {0xd40009, 4, 2, 1, 4, 0}, {0xd4000a, 4, 2, 1, 4, 0}, {0xd4000c, 7, 2, 1, 4, 0}, {0xd4000d, 7, 2, 1, 4, 0},
    {0xd4000f, 7, 2, 1, 4, 0}, {0xd40010, 7, 2, 1, 4, 0},
};
static Unk020ea2ec data_020ea2ec[18] = {
    {2, 0},  {3, 1},   {4, 2},   {5, 3},   {6, 4},   {7, 5},   {10, 6},  {9, 7},   {13, 8},
    {14, 9}, {28, 10}, {28, 11}, {17, 12}, {48, 13}, {18, 14}, {24, 15}, {23, 16}, {30, 17},
};
static Unk020ea5c4 data_020ea5c4[17] = {
    {0, 1, {0, 0, 0}, data_020e8530, data_020e853c},   {1, 5, {0, 0, 0}, data_020e8c1c, data_020e8bcc},
    {2, 5, {0, 0, 0}, data_020e8c30, data_020e8bf4},   {3, 11, {0, 0, 0}, data_020e9474, data_020e941c},
    {4, 4, {0, 0, 0}, data_020e899c, data_020e895c},   {5, 10, {0, 0, 0}, data_020e93f4, data_020e93cc},
    {6, 9, {0, 0, 0}, data_020e9380, data_020e935c},   {7, 11, {0, 0, 0}, data_020e9474, data_020e9448},
    {8, 6, {0, 0, 0}, data_020e8e60, data_020e8e30},   {9, 4, {0, 0, 0}, data_020e899c, data_020e896c},
    {10, 4, {0, 0, 0}, data_020e899c, data_020e897c},  {11, 3, {0, 0, 0}, data_020e878c, data_020e8bcc},
    {12, 4, {0, 0, 0}, data_020e8c30, data_020e898c},  {13, 11, {0, 0, 0}, data_020e9474, data_020e941c},
    {14, 11, {0, 0, 0}, data_020e94a0, data_020e9448}, {15, 3, {0, 0, 0}, data_020e87bc, data_020e8e30},
    {16, 3, {0, 0, 0}, data_020e87bc, data_020e89ac},
};
static Unk020ea6d4 data_020ea6d4[19] = {
    {0x12f0001, 0x12f0016, 0x3b9ac9ff, 0},       {0x12f0002, 0x12f0017, 0x1869f, 0x1100000b},
    {0x12f0003, 0x12f0017, 0x1869f, 0x1100000e}, {0x12f0004, 0x12f0017, 0x1869f, 0x11000000},
    {0x12f0006, 0x12f0018, 0x1869f, 0x11000002}, {0x12f0007, 0x12f0017, 0x1869f, 0x11000004},
    {0x12f0008, 0x12f0019, 0x98967f, 0},         {0x12f0009, 0x12f0017, 0x3b9ac9ff, 0x11000006},
    {0x12f000a, 0x12f0017, 0x1869f, 0x1100000a}, {0x12f000b, 0x12f0017, 0x1869f, 0},
    {0x12f000c, 0x12f0017, 0x1869f, 0x11000007}, {0x12f000d, 0x12f0017, 0x1869f, 0x11000013},
    {0x12f000f, 0x12f001b, 0x98967f, 0},         {0x12f0010, 0x12f001a, 0x98967f, 0x11200016},
    {0x12f0011, 0x12f0018, 0x270f, 0x11200017},  {0x12f0012, 0x12f001a, 0x98967f, 0x11200018},
    {0x12f0013, 0x12f0018, 0x270f, 0x11200019},  {0x12f0014, 0x12f001a, 0x98967f, 0x11200014},
    {0x12f0015, 0x12f0018, 0x270f, 0x11200015},
};
static Unk0208eb20B data_020ea804[33] = {
    {0, 0, 0, 1},
    {(u8 *) data_020e8660, data_020e8560, 6, 1},
    {(u8 *) data_020e883c, data_020e8578, 7, 1},
    {(u8 *) data_020e883c, data_020e8568, 7, 1},
    {(u8 *) data_020e88ec, data_020e85a0, 8, 1},
    {(u8 *) data_020e883c, data_020e8570, 7, 1},
    {(u8 *) data_020e88ec, data_020e8588, 8, 1},
    {(u8 *) data_020e88ec, data_020e85a8, 8, 1},
    {(u8 *) data_020e8a50, data_020e85dc, 9, 1},
    {(u8 *) data_020e851c, data_020e84d8, 1, 1},
    {(u8 *) data_020e8544, data_020e8508, 2, 1},
    {0, 0, 0, 1},
    {(u8 *) data_020e84f4, data_020e84e4, 1, 1},
    {(u8 *) data_020e8504, data_020e84f0, 1, 1},
    {0, 0, 0, 1},
    {(u8 *) data_020e8534, data_020e8518, 2, 1},
    {(u8 *) data_020e8558, data_020e8524, 3, 2},
    {(u8 *) data_020e8558, data_020e852c, 3, 2},
    {(u8 *) data_020e8504, data_020e84dc, 1, 2},
    {(u8 *) data_020e8514, data_020e84e8, 1, 2},
    {(u8 *) data_020e850c, data_020e84e0, 1, 2},
    {(u8 *) data_020e8544, data_020e84f8, 2, 1},
    {0, 0, 0, 1},
    {0, 0, 0, 1},
    {(u8 *) data_020e8544, data_020e8520, 2, 1},
    {(u8 *) data_020e8544, data_020e84fc, 2, 1},
    {(u8 *) data_020e854c, data_020e8518, 2, 0},
    {(u8 *) data_020e854c, data_020e8500, 2, 0},
    {(u8 *) data_020e8538, data_020e8518, 2, 0},
    {(u8 *) data_020e851c, data_020e84ec, 1, 1},
    {(u8 *) data_020e8544, data_020e8510, 2, 1},
    {(u8 *) data_020e8550, data_020e8528, 3, 1},
    {(u8 *) data_020e85c8, data_020e8540, 4, 1},
};
static UnkStruct_020ea990 data_020ea990[37] = {
    {data_020e8d70, 0, 0, 0, 0, 0, 0, 0, 0},
    {"menu/icon_memo.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {data_020e8d70, -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_poke2.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_config.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_save.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_return.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_mission.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_jiten.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_prize.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {data_020e8d70, -20, -20, 20, 20, 0, 1, 0, 0},
    {data_020e8d70, -20, -20, 20, 20, 0, 1, 0, 0},
    {data_020e8d70, -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_bye.dat", -20, -20, 20, 20, 2, 1, 0, 0},
    {"menu/icon_yes.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_no.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/cursor_bigarrow.dat", -16, -24, 16, 24, 0, 0, 0, 0},
    {"menu/cursor_bigarrowr.dat", -16, -24, 16, 24, 0, 0, 0, 0},
    {"menu/icon_escape.dat", -16, -16, 16, 16, 1, 0, 0, 0},
    {"menu/icon_pen.dat", -16, -16, 16, 16, 1, 0, 0, 0},
    {"menu/icon_poke.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_modoru.dat", -16, -16, 16, 16, 1, 0, 0, 0},
    {"menu/icon_escape2.dat", -16, -16, 16, 16, 1, 0, 0, 0},
    {"menu/icon_pen2.dat", -16, -16, 16, 16, 1, 0, 0, 0},
    {"menu/icon_modoru2.dat", -16, -16, 16, 16, 1, 0, 0, 0},
    {"menu/icon_rangermark.dat", -20, -20, 20, 20, 0, 0, 0, 0},
    {"menu/icon_rangertest.dat", -20, -20, 20, 20, 0, 0, 0, 0},
    {"menu/icon_capturecompe.dat", -20, -20, 20, 20, 0, 0, 0, 0},
    {"menu/icon_ringtown.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_folcity.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_samaland.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_wintown.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_yameru.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_retire.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_tukau.dat", -40, -20, 40, 20, 2, 1, 0, 0},
    {data_020e8e18, -24, -20, 24, 20, 2, 1, 0, 0},
    {data_020e8e18, -24, -20, 24, 20, 2, 1, 0, 0},
};
MenuMgr *data_020f4724;

struct Unk0208b920A {
    s32 mUnk_00;
    s16 mUnk_04;
    s16 mUnk_06;
};

static inline void func_02083114_inline(UnkStruct_0208eebc *p, s32 i, s32 x);

enum Unk0207f60cA { Unk0207f60cA_0 };

static inline Unk0207e270C *func_0207e270_inline5(s32 n);

static inline void func_0207e270_inline4(s32 c, u16 e, s32 d);

enum Unk0207e270E { Unk0207e270E_0 };

static inline Unk020f4734B *func_0207e270_inline6(Unk0207e270E n);

static inline void func_0207c108_inline(TouchShadowObj *a, s16 b);

static inline u32 func_020745ec_inline(FSFile *f, s32 n);

static inline s32 func_020721ec_inline(FSFile *f);

UnkStruct_0208fbf8::~UnkStruct_0208fbf8() {
    if (mUnk_0c90 != 0) {
        delete mUnk_0c90;
    }
    if (mUnk_0c94 != 0) {
        delete mUnk_0c94;
    }
}

void func_0208fbcc(UnkStruct_0208802cD *p, s32 q, s32 r) {
    func_02029f10(&p->mUnk_0c24, q, r);
    if (p->mUnk_c90 != 0) {
        func_02029f10(p->mUnk_c90, q, r);
    }
}

void UnkStruct_0208fbf8::func_0208fb60() {
    if (mUnk_0c94 != 0) {
        delete mUnk_0c94;
        mUnk_0c94 = 0;
    }
    func_02029de4(&mUnk_0c24);
    func_02029d60(&mUnk_0c24);
    if (mUnk_0c90 != 0) {
        func_02029de4(mUnk_0c90);
        func_02029d60(mUnk_0c90);
        delete mUnk_0c90;
        mUnk_0c90 = 0;
    }
    mUnk_0cc1 = 0;
}

static inline s32 func_0208f8c8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void UnkStruct_0208fbf8::func_0208f8c8(s32 a, s32 b, s32 c, u8 d, u8 e) {
    u8 k;
    Unk020b4f84 g;
    FSFile f;
    s32 i;
    func_020b5124(&g);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020ea990[a].mUnk_00);
    func_020b44a0(&f, &mUnk_0004, 0);
    DC_FlushRange(&mUnk_0004, func_020b4554(&f));
    func_020b5148(&g, &mUnk_0004, func_020b4554(&f));
    mUnk_0000 = (Unk0208fbf8B *) func_020b4fb0(&g, data_020ead1c);
    func_0202a088(&mUnk_0c24, (s32) mUnk_0000, 1, 0);
    if ((mUnk_0cc4 & 0x20) != 0) {
        func_02029b74((Unk02029ab4 *) &mUnk_0c24, mUnk_0000->mUnk_08->mUnk_00, mUnk_0000->mUnk_08->mUnk_04);
    } else {
        func_02029be8((Unk02029ab4 *) &mUnk_0c24, mUnk_0000->mUnk_08->mUnk_00, mUnk_0000->mUnk_08->mUnk_04);
    }
    func_0202a148(&mUnk_0c24, 0);
    func_02029640(&mUnk_0c24);
    func_02029eb4(&mUnk_0c24);
    func_02029f3c(&mUnk_0c24, 0);
    k = e;
    func_02029ee4(&mUnk_0c24, k);
    func_02029f1c(&mUnk_0c24, 1);
    MIi_CpuCopy16(mUnk_0000->mUnk_0c->mUnk_00, &mUnk_0c04, 0x20);
    for (i = 0; i < 16; i++) {
        u16 w = mUnk_0c04[i];
        mUnk_0c04[i] = (((w & 0x7c00) >> 11) << 10) | (((w & 0x1f) >> 1) | (((w & 0x3e0) >> 6) << 5));
    }
    {
        Unk0208f8c8E v;
        mUnk_0cc0 = data_020ea990[a].mUnk_15;
        if (mUnk_0c90 == 0) {
            mUnk_0c90 = new Obj(mUnk_0c24);
        }
        func_02029640(mUnk_0c90);
        func_02029eb4(mUnk_0c90);
        func_02029ee4(mUnk_0c90, k);
        if (mUnk_0cc0 == 1) {
            func_02029f3c(mUnk_0c90, 0);
            func_0202a148(mUnk_0c90, 1);
        } else {
            func_0202a148(mUnk_0c90, 0);
            func_02029f3c(mUnk_0c90, 1);
            func_0208f848((Unk0208f830 *) this, 1);
        }
        if (c != 0) {
            if (mUnk_0c94 == 0) {
                mUnk_0c94 = new TouchShadowObj(mUnk_0c24);
            }
            func_0202a148(mUnk_0c94, data_020ea990[a].mUnk_14);
            func_02029640(mUnk_0c94);
            func_02029eb4(mUnk_0c94);
            func_02029ee4(mUnk_0c94, k);
            if (data_020ea990[a].mUnk_14 == 0) {
                mUnk_0c94->mUnk_2d = b - mUnk_0c94->mUnk_24->mUnk_04->mUnk_00->mUnk_00_5;
            }
        }
        mUnk_0cc1 = 1;
        func_0208f674((Unk0208f674 *) this, d);
    }
    if (func_0208f8c8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_0208f878(Unk0208f878 *a, s32 b) {
    if (a->mUnk_c94 != 0) {
        func_02029f5c(a->mUnk_c94, b);
    }
    func_0208fdcc((TouchObj *) &a->mUnk_c24, b);
    if (a->mUnk_c90 != 0) {
        if (a->mUnk_cc0 != 0) {
            func_02029f5c(a->mUnk_c90, b);
        } else {
            func_02029f5c(a->mUnk_c90, 1);
        }
    }
}

void func_0208f848(Unk0208f830 *a, s32 b) {
    Obj *p = a->mUnk_c90;
    if (p != 0) {
        if (a->mUnk_cc0 != 0) {
            func_02029f5c(p, b);
        } else {
            func_02029f5c(p, 1);
        }
    }
}

void func_0208f830(Unk0208f830 *a, s32 b) {
    if (a->mUnk_c94 != 0) {
        func_02029f5c(a->mUnk_c94, b);
    }
}

void func_0208f7e8(Unk0208f7e8 *a, u8 b) {
    a->mUnk_0c24.mUnk_78 = b;
    func_0208fdb4(&a->mUnk_0c24, 1, data_020ea990[b].mUnk_04, data_020ea990[b].mUnk_08, data_020ea990[b].mUnk_0c,
                  data_020ea990[b].mUnk_10);
}

void func_0208f7d4(UnkStruct_0208802cD *p, u16 q, u16 r) {
    p->mUnk_ca8 = q;
    p->mUnk_caa = r;
}

void func_0208f75c(Unk0208f75c *a, s32 b, s32 c, s32 d) {
    s32 e[4];
    if (a->mUnk_0cc1 != 0) {
        a->mUnk_0cac = b;
        __clear(e, 16);
        e[0] = a->mUnk_0cac;
        e[3] = a->mUnk_0cac;
        func_02029640(&a->mUnk_0c24);
        func_0202967c(&a->mUnk_0c24, e);
        if (a->mUnk_0c24.mUnk_70 != 0) {
            func_02029640(a->mUnk_0c24.mUnk_70);
            func_0202967c(a->mUnk_0c24.mUnk_70, e);
        }
        a->mUnk_0cb4 = d;
        a->mUnk_0cb0 = c;
    }
}

void func_0208f724(UnkStruct_0208802cD *p, s32 q) {
    if (p->mUnk_cc1 == 1) {
        func_02029e7c(&p->mUnk_0c24, q);
        if (p->mUnk_c94 != 0) {
            func_02029e7c(p->mUnk_c94, q);
        }
    }
}

void func_0208f6ec(Unk0208f6ec *a, s32 b, s32 c, s32 d, signed char e) {
    func_0208fcd0(&a->mUnk_0c24, b, b, d, e, (signed char) (c - a->mUnk_0c24.mUnk_24->mUnk_04->mUnk_00->mUnk_00_5));
}

void func_0208f674(Unk0208f674 *a, u8 b) {
    if (a->mUnk_0cc1 == 1) {
        a->mUnk_0c8d = b;
        if ((a->mUnk_0cc4 & 0x20) != 0) {
            if (b == 0) {
                func_02029ab4(&a->mUnk_0c24, a->mUnk_0c04, 0x20);
            } else {
                func_02029ab4(&a->mUnk_0c24, a->mUnk_00->mUnk_0c->mUnk_00, 0x20);
            }
        } else {
            if (b == 0) {
                func_02029b14(&a->mUnk_0c24, a->mUnk_0c04, 0x20);
            } else {
                func_02029b14(&a->mUnk_0c24, a->mUnk_00->mUnk_0c->mUnk_00, 0x20);
            }
        }
    }
}

BOOL func_0208f614(UnkStruct_0208802cD *p) {
    if (p->mUnk_cc1 == 0) {
        return 0;
    }
    if (p->mUnk_c90 != 0) {
        s16 a = func_02029eec(&p->mUnk_0c24);
        s16 b = func_02029ef4(&p->mUnk_0c24);
        func_02029f10(p->mUnk_c90, b, a);
    }
    if (p->mUnk_c88 != 0) {
        return 1;
    }
    return 0;
}

void func_0208f600(UnkStruct_0208802cD *p, u16 q, u16 r) {
    p->mUnk_cbc = q;
    p->mUnk_cbe = r;
}

void func_0208f5ec(UnkStruct_0208802cD *p, s16 q, s16 r) {
    p->mUnk_cb8 = q;
    p->mUnk_cba = r;
}

int func_0208f0e8(UnkStruct_0208fbf8 *a) {
    s32 e = a->mUnk_0cb4;
    s32 v[4];
    s32 b;
    s32 c;
    s32 d;
    if (e != 0) {
        b = a->mUnk_0cb0;
        c = a->mUnk_0cac;
        if ((c > b && c + e <= b) || (c < b && c + e >= b)) {
            a->mUnk_0cac = b;
            a->mUnk_0cb0 = a->mUnk_0cb4 = 0;
        } else {
            a->mUnk_0cac += e;
        }
        __clear(v, 16);
        v[0] = a->mUnk_0cac;
        v[3] = a->mUnk_0cac;
        func_02029640(&a->mUnk_0c24);
        func_0202967c(&a->mUnk_0c24, v);
        if (a->mUnk_0c94 != 0) {
            func_02029640(a->mUnk_0c94);
            func_0202967c(a->mUnk_0c94, v);
        }
    }
    switch (a->mUnk_0ca0) {
        case 1:
            if (&data_020ea804[a->mUnk_0c98] != 0) {
                c = func_02090298((s16) func_02029ef4(&a->mUnk_0c24), a->mUnk_0cbc, a->mUnk_0ca8);
                d = func_02090298((s16) func_02029eec(&a->mUnk_0c24), a->mUnk_0cbe, a->mUnk_0ca8);
                func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
                if (a->mUnk_0ca8 == 0) {
                    if (a->mUnk_0cc1 == 1) {
                        a->mUnk_0ca0 = 2;
                    }
                    func_0208f724((UnkStruct_0208802cD *) a, 0);
                    if (a->mUnk_0c98 == 16 && func_02029e68(&a->mUnk_0c24) == 1) {
                    } else if (func_02029e68(&a->mUnk_0c24) == 0) {
                        func_0208f848((Unk0208f830 *) a, 0);
                    }
                    return 1;
                }
                a->mUnk_0ca8 -= 1;
            }
            break;
        case 3:
            c = func_02090298((s16) func_02029ef4(&a->mUnk_0c24), 24, a->mUnk_0ca8);
            d = func_02090298((s16) func_02029eec(&a->mUnk_0c24), -205, a->mUnk_0ca8);
            if (a->mUnk_0ca8 == 0) {
                func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
                if (a->mUnk_0cc1 == 1) {
                    a->mUnk_0ca0 = 0;
                }
                a->func_0208fb60();
                return 1;
            }
            if (a->mUnk_0caa != 0) {
                a->mUnk_0caa -= 1;
                break;
            }
            func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
            a->mUnk_0ca8 -= 1;
            if (d < -32) {
                if (a->mUnk_0cc1 == 1) {
                    a->mUnk_0ca0 = 0;
                }
                func_0208f878((Unk0208f878 *) a, 1);
                a->func_0208fb60();
                return 1;
            }
            break;
        case 4:
            if (&data_020ea804[a->mUnk_0c98] != 0) {
                c = func_02090298((s16) func_02029ef4(&a->mUnk_0c24), a->mUnk_0cb8, a->mUnk_0ca8);
                d = func_02090298((s16) func_02029eec(&a->mUnk_0c24), a->mUnk_0cba, a->mUnk_0ca8);
                if (a->mUnk_0ca8 == 0) {
                    func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
                    if (a->mUnk_0cc1 == 1) {
                        a->mUnk_0ca0 = 0;
                    }
                    return 1;
                }
                if (a->mUnk_0caa != 0) {
                    a->mUnk_0caa -= 1;
                    if (a->mUnk_0caa == 0) {
                        func_0208f848((Unk0208f830 *) a, 1);
                        func_0208f724((UnkStruct_0208802cD *) a, 0x100);
                        func_0208f75c((Unk0208f75c *) a, 0x1000, 0x5000, 0x800);
                    }
                    break;
                }
                func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
                a->mUnk_0ca8 -= 1;
                if (a->mUnk_0ca8 == 0) {
                    func_0208f724((UnkStruct_0208802cD *) a, 0);
                    func_0208f878((Unk0208f878 *) a, 1);
                }
            }
            break;
        case 5:
            if (&data_020ea804[a->mUnk_0c98] != 0) {
                c = func_02090298((s16) func_02029ef4(&a->mUnk_0c24), a->mUnk_0cb8, a->mUnk_0ca8);
                d = func_02090298((s16) func_02029eec(&a->mUnk_0c24), a->mUnk_0cba, a->mUnk_0ca8);
                if (a->mUnk_0ca8 == 0) {
                    func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
                    if (a->mUnk_0cc1 == 1) {
                        a->mUnk_0ca0 = 0;
                    }
                    return 1;
                }
                if (a->mUnk_0caa != 0) {
                    a->mUnk_0caa -= 1;
                    if (a->mUnk_0caa == 0) {
                        func_0208f848((Unk0208f830 *) a, 1);
                    }
                    break;
                }
                func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
                a->mUnk_0ca8 -= 1;
                if (a->mUnk_0ca8 == 0) {
                    func_0208f878((Unk0208f878 *) a, 1);
                }
            }
            break;
        case 6:
            if (&data_020ea804[a->mUnk_0c98] != 0) {
                c = func_02090298((s16) func_02029ef4(&a->mUnk_0c24), a->mUnk_0cb8, a->mUnk_0ca8);
                d = func_02090298((s16) func_02029eec(&a->mUnk_0c24), a->mUnk_0cba, a->mUnk_0ca8);
                if (a->mUnk_0ca8 == 0) {
                    func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
                    if (a->mUnk_0cc1 == 1) {
                        a->mUnk_0ca0 = 0;
                    }
                    a->mUnk_0c98 = 0;
                    func_0208f7e8((Unk0208f7e8 *) a, 0);
                    a->func_0208fb60();
                    return 1;
                }
                if (a->mUnk_0caa != 0) {
                    a->mUnk_0caa -= 1;
                    if (a->mUnk_0caa == 0) {
                        func_0208f848((Unk0208f830 *) a, 1);
                        func_0208f724((UnkStruct_0208802cD *) a, 0x100);
                        func_0208f75c((Unk0208f75c *) a, 0x1000, 0x5000, 0x800);
                    }
                    break;
                }
                func_0208fbcc((UnkStruct_0208802cD *) a, c, d);
                a->mUnk_0ca8 -= 1;
                if (a->mUnk_0ca8 == 0) {
                    func_0208f724((UnkStruct_0208802cD *) a, 0);
                    func_0208f878((Unk0208f878 *) a, 1);
                }
            }
            break;
        case 7:
            if (a->mUnk_0ca8 == 0) {
                if (a->mUnk_0cc1 == 1) {
                    a->mUnk_0ca0 = 0;
                }
                a->func_0208fb60();
                return 1;
            }
            if (a->mUnk_0ca8 != 0) {
                a->mUnk_0ca8 -= 1;
                if (a->mUnk_0ca8 == 0) {
                    func_0208f848((Unk0208f830 *) a, 1);
                    func_0208f830((Unk0208f830 *) a, 1);
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0208eebc::UnkStruct_0208eebc(u16 a, s32 b) {
    s32 i;
    s32 j;
    mUnk_40 = 0;
    mUnk_44 = 0;
    mUnk_6c = 0;
    for (i = 0; i < 9; i++) {
        mUnk_48[i] = 0;
    }
    for (j = 0; j < b; j++) {
        UnkStruct_0208fbf8 *p = new UnkStruct_0208fbf8(a);
        mUnk_48[j] = (UnkStruct_0208802cD *) p;
    }
    if (mUnk_40 == 0) {
        for (i = 0; i < 16; i++) {
            mUnk_00[i] = 0x2529;
        }
        if ((a & 0x20) != 0) {
            mUnk_40 = (Unk0208e938B *) func_02095e3c((Unk02095df8 *) ((u8 *) data_020f1984 + 0x3c3c),
                                                     (signed char *) this, 16, 32);
            DC_FlushRange(this, 32);
            func_020b6674(data_020f5008, 0x68, (s32) this, mUnk_40->mUnk_04->mUnk_00->mUnk_00, 32);
        } else {
            mUnk_40 = (Unk0208e938B *) func_02095e3c((Unk02095df8 *) ((u8 *) data_020f197c + 0x3c3c),
                                                     (signed char *) this, 16, 32);
            DC_FlushRange(this, 32);
            func_020b6674(data_020f5008, 0x37, (s32) this, mUnk_40->mUnk_04->mUnk_00->mUnk_00, 32);
        }
    }
    if (mUnk_44 == 0) {
        for (i = 0; i < 16; i++) {
            mUnk_20[i] = 0x7fff;
        }
        if ((a & 0x20) != 0) {
            mUnk_44 = (Unk0208e938B *) func_02095e3c((Unk02095df8 *) ((u8 *) data_020f1984 + 0x3c3c),
                                                     (signed char *) mUnk_20, 16, 32);
            DC_FlushRange(mUnk_20, 32);
            func_020b6674(data_020f5008, 0x68, (s32) mUnk_20, mUnk_44->mUnk_04->mUnk_00->mUnk_00, 32);
        } else {
            mUnk_44 = (Unk0208e938B *) func_02095e3c((Unk02095df8 *) ((u8 *) data_020f197c + 0x3c3c),
                                                     (signed char *) mUnk_20, 16, 32);
            DC_FlushRange(mUnk_20, 32);
            func_020b6674(data_020f5008, 0x37, (s32) mUnk_20, mUnk_44->mUnk_04->mUnk_00->mUnk_00, 32);
        }
    }
    for (i = 0; i < 9; i++) {
        if (mUnk_48[i] != 0) {
            func_0208f878((Unk0208f878 *) mUnk_48[i], 1);
        }
    }
}

UnkStruct_0208eebc::~UnkStruct_0208eebc() {
    s32 i;
    if (mUnk_40 != 0) {
        if (mUnk_40 != 0) {
            func_020961bc((Unk020961bc *) mUnk_40);
        }
    }
    if (mUnk_44 != 0) {
        if (mUnk_44 != 0) {
            func_020961bc((Unk020961bc *) mUnk_44);
        }
    }
    for (i = 0; i < 9; i++) {
        UnkStruct_0208fbf8 *p = (UnkStruct_0208fbf8 *) mUnk_48[i];
        if (p != 0) {
            if (p != 0) {
                p->~UnkStruct_0208fbf8();
                ::operator delete(p);
            }
        }
    }
}

enum Unk0208eb20A { Unk0208eb20A_0 };

static inline Unk0208eb20B *func_0208eb20_inline(s32 i) {
    return (Unk0208eb20B *) &data_020ea804[i];
}

void func_0208ee58(UnkStruct_0208eebc *a, s32 b, s16 c, s16 d, s32 e, u8 f) {
    a->mUnk_6c = e;
    func_0208ec74(a, b, c, d, 1, f);
}

void func_0208ee40(UnkStruct_0208eebc *a, s32 b, s32 c) {
    a->mUnk_6c = c;
    func_0208ec74(a, b, 0, 0, 0, 0);
}

void func_0208edf8(UnkStruct_0208eebc *a, s32 b, s32 c, u8 d, u8 e) {
    s32 f;
    UnkStruct_0208802cD *p = a->mUnk_48[b];
    if (p != 0) {
        if (a->mUnk_40 != 0) {
            f = a->mUnk_40->mUnk_04->mUnk_00->mUnk_00 / (((u8 *) a->mUnk_40->mUnk_04)[5] * 2);
        } else {
            f = 0;
        }
        ((UnkStruct_0208fbf8 *) p)->func_0208f8c8(c, (signed char) f, 1, d, e);
    }
}

void func_0208ec74(UnkStruct_0208eebc *a, s32 b, s16 c, s16 d, s32 e, s32 f) {
    s32 g;
    s32 h;
    u8 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    u8 n;
    s32 t;
    Unk0208eb20B *o;
    o = (Unk0208eb20B *) &data_020ea804[b];
    if (o != 0) {
        h = 0;
        i = 0;
        j = 0;
        k = 0;
        l = 0;
        for (g = 0; g < o->mUnk_08; g++) {
            m = func_0208eaf4(a);
            if (m != ~l) {
                if (f == o->mUnk_04[g] || f == 0) {
                    n = 1;
                } else {
                    n = i;
                }
                func_0208edf8(a, m, o->mUnk_04[g], n, o->mUnk_09);
                if (a->mUnk_48[m] != 0) {
                    func_0208f5ec(a->mUnk_48[m], c, d);
                }
                if (a->mUnk_48[m] != 0) {
                    func_0208f878((Unk0208f878 *) a->mUnk_48[m], j);
                }
                if (a->mUnk_48[m] != 0) {
                    a->mUnk_48[m]->mUnk_c98 = b;
                }
                u8 p = o->mUnk_04[g];
                if (a->mUnk_48[m] != 0) {
                    func_0208f7e8((Unk0208f7e8 *) a->mUnk_48[m], p);
                }
                if (e != 0) {
                    if (a->mUnk_48[m] != 0) {
                        func_0208fbcc(a->mUnk_48[m], c, d);
                    }
                    u8 r = *(o->mUnk_00 + g * 2 + 1);
                    u8 q = o->mUnk_00[g * 2];
                    if (a->mUnk_48[m] != 0) {
                        func_0208f600(a->mUnk_48[m], q, r);
                    }
                    if (a->mUnk_48[m] != 0) {
                        func_0208f848((Unk0208f830 *) a->mUnk_48[m], 1);
                    }
                    if (a->mUnk_48[m] != 0 && a->mUnk_48[m]->mUnk_cc1 == 1) {
                        a->mUnk_48[m]->mUnk_ca0 = 1;
                    }
                    if (a->mUnk_48[m] != 0) {
                        func_0208f7d4(a->mUnk_48[m], 8, h);
                    }
                    if (a->mUnk_48[m] != 0) {
                        func_0208f724(a->mUnk_48[m], 0x100);
                    }
                    if (a->mUnk_48[m] != 0) {
                        func_0208f75c((Unk0208f75c *) a->mUnk_48[m], 0x5000, 0x1000, -0x800);
                    }
                } else {
                    t = g * 2;
                    u8 r2 = *(o->mUnk_00 + t + 1);
                    u8 q2 = o->mUnk_00[t];
                    if (a->mUnk_48[m] != 0) {
                        func_0208fbcc(a->mUnk_48[m], q2, r2);
                    }
                    u8 r3 = *(o->mUnk_00 + t + 1);
                    u8 q3 = o->mUnk_00[t];
                    if (a->mUnk_48[m] != 0) {
                        func_0208f600(a->mUnk_48[m], q3, r3);
                    }
                    if (a->mUnk_48[m] != 0) {
                        func_0208f848((Unk0208f830 *) a->mUnk_48[m], k);
                    }
                    if (a->mUnk_48[m] != 0 && a->mUnk_48[m]->mUnk_cc1 == 1) {
                        a->mUnk_48[m]->mUnk_ca0 = 2;
                    }
                }
            }
        }
    }
}

void func_0208eb20(UnkStruct_0208eebc *a, s32 b) {
    u8 c[3];
    u8 d = 0;
    s32 i;
    s32 f;
    s32 g;
    s32 h;
    u8 j;
    Unk0208eb20B *k;
    s32 l;
    s32 e;
    u8 m;
    u8 o;
    __clear(c, 3);
    for (i = 0; i < 4; i++) {
        if (b != data_020e85c0[i * 2]) {
            c[d++] = *(data_020e85c0 + i * 2 + 1);
        }
    }

    Unk0208eb20A n = (Unk0208eb20A) 32;
    k = func_0208eb20_inline(n);
    if (k != 0) {
        f = 0;
        g = 0;
        h = 0;
        for (l = 0; l < k->mUnk_08; l++) {
            {
                e = func_0208eaf4(a);
                if (e != ~h) {
                    if (k->mUnk_04[l] == 32) {
                        j = 32;
                    } else {
                        j = c[l];
                    }
                    func_0208edf8(a, e, j, 1, k->mUnk_09);
                    if (a->mUnk_48[e] != 0) {
                        func_0208f5ec(a->mUnk_48[e], 128, 96);
                    }
                    if (a->mUnk_48[e] != 0) {
                        func_0208f878((Unk0208f878 *) a->mUnk_48[e], f);
                    }
                    if (a->mUnk_48[e] != 0) {
                        a->mUnk_48[e]->mUnk_c98 = 32;
                    }
                    if (a->mUnk_48[e] != 0) {
                        func_0208f7e8((Unk0208f7e8 *) a->mUnk_48[e], j);
                    }
                    if (a->mUnk_48[e] != 0) {
                        func_0208fbcc(a->mUnk_48[e], 128, 96);
                    }
                    o = *(k->mUnk_00 + l * 2 + 1);
                    m = k->mUnk_00[l * 2];
                    if (a->mUnk_48[e] != 0) {
                        func_0208f600(a->mUnk_48[e], m, o);
                    }
                    if (a->mUnk_48[e] != 0) {
                        func_0208f848((Unk0208f830 *) a->mUnk_48[e], 1);
                    }
                    if (a->mUnk_48[e] != 0 && a->mUnk_48[e]->mUnk_cc1 == 1) {
                        a->mUnk_48[e]->mUnk_ca0 = 1;
                    }
                    if (a->mUnk_48[e] != 0) {
                        func_0208f7d4(a->mUnk_48[e], 8, g);
                    }
                    if (a->mUnk_48[e] != 0) {
                        func_0208f724(a->mUnk_48[e], 0x100);
                    }
                    if (a->mUnk_48[e] != 0) {
                        func_0208f75c((Unk0208f75c *) a->mUnk_48[e], 0x5000, 0x1000, -0x800);
                    }
                }
            }
        }
    }
}

s32 func_0208eaf4(UnkStruct_0208eebc *p) {
    s32 i;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208802cD *o = p->mUnk_48[i];
        if (o != 0 && o->mUnk_ca0 == 0) {
            return i;
        }
    }
    return -1;
}

s32 func_0208eac8(UnkStruct_0208eebc *p, s32 q) {
    s32 i;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208802cD *o = p->mUnk_48[i];
        if (o != 0 && q == o->mUnk_c9c) {
            return i;
        }
    }
    return -1;
}

u8 func_0208ea70(UnkStruct_0208eebc *a, s32 b, s32 c) {
    u8 i;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208802cD *o = a->mUnk_48[i];
        if (o && o->mUnk_ca0 == 2 && func_0208fd3c((TouchObj *) &o->mUnk_0c24, b, c)) {
            return a->mUnk_48[i]->mUnk_c9c;
        }
    }
    return 0;
}

s32 func_0208ea0c(UnkStruct_0208eebc *a) {
    s32 r = 0;
    s32 i;
    s32 j = 0;
    s32 v;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208eebc *q = (UnkStruct_0208eebc *) ((u8 *) a + i * 4);
        if (q->mUnk_48[0] != 0 && func_0208f614(q->mUnk_48[0]) == 0) {
            v = q->mUnk_48[0]->mUnk_ca0;
            if (func_0208f0e8((UnkStruct_0208fbf8 *) q->mUnk_48[0]) != 0) {
                s32 k;
                for (k = j; k < 9; k++) {
                    if (v == q->mUnk_48[0]->mUnk_ca0) {
                        break;
                    }
                }
                if (k == 9) {
                    r = v;
                }
            }
        }
    }
    if (a->mUnk_6c != 0) {
        a->mUnk_6c--;
    }
    return r;
}

void func_0208e938(UnkStruct_0208eebc *a, s32 b, s32 c, s32 d, signed char e, signed char f, signed char g) {
    s32 h;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    UnkStruct_0208802cD *p;
    if (b != 0) {
        h = func_0208eac8(a, b);
    } else {
        h = -1;
    }
    j = 0;
    k = 0;
    for (i = 0; i < 9; i++) {
        p = a->mUnk_48[i];
        if (p != 0) {
            if (i == h) {
                if (a->mUnk_44 != 0) {
                    l = a->mUnk_44->mUnk_04->mUnk_00->mUnk_00 / (((u8 *) a->mUnk_44->mUnk_04)[5] * 2);
                } else {
                    l = j;
                }
                func_0208f6ec((Unk0208f6ec *) p, *OFFSET_PTR(s8, &e, 0), (signed char) l, *OFFSET_PTR(s8, &f, 0),
                              *OFFSET_PTR(s8, &g, 0));
                if (a->mUnk_48[i]->mUnk_cc1 == 1) {
                    a->mUnk_48[i]->mUnk_ca0 = c;
                }
                if (c == 3) {
                    func_0208f7d4(a->mUnk_48[i], 30, 8);
                } else if (c == 7) {
                    func_0208f7d4(a->mUnk_48[i], 9, k);
                } else {
                    func_0208f7d4(a->mUnk_48[i], 8, 8);
                }
            } else {
                if (p->mUnk_cc1 == 1) {
                    p->mUnk_ca0 = d;
                }
                func_0208f7d4(a->mUnk_48[i], 8, 1);
            }
        }
    }
}

s32 func_0208e910(UnkStruct_0208eebc *a) {
    s32 i;
    UnkStruct_0208802cD *p;
    for (i = 0; i < 9; i++) {
        p = a->mUnk_48[i];
        if (p != 0 && p->mUnk_c88 != 0) {
            return 1;
        }
    }
    return 0;
}

BOOL func_0208e8e8(UnkStruct_0208eebc *p) {
    s32 i;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208802cD *o = p->mUnk_48[i];
        if (o != 0 && o->mUnk_ca0 != 0) {
            return 1;
        }
    }
    return 0;
}

BOOL func_0208e8bc(UnkStruct_0208eebc *p) {
    u8 i;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208802cD *o = p->mUnk_48[i];
        if (o != 0 && o->mUnk_ca0 == 2) {
            return 1;
        }
    }
    return 0;
}

static inline s32 func_0208e818_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_0208e818(UnkStruct_0208e818 *a, s32 b) {
    Unk020b4f84 c;
    FSFile d;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, (const char *) b);
    func_020b44a0(&d, a, 0);
    DC_FlushRange(a, func_020b4554(&d));
    func_020b5148(&c, a, func_020b4554(&d));
    func_0202a088(&a->mUnk_0e00, (s32) func_020b4fb0(&c, data_020ead1c), 1, 1);
    func_0202a148(&a->mUnk_0e00, 0);
    func_02029640(&a->mUnk_0e00);
    func_02029eb4(&a->mUnk_0e00);
    func_02029f3c(&a->mUnk_0e00, 0);
    if (func_0208e818_inline(&d)) {
        FS_CloseFile(&d);
    }
}

void func_0208e6f4(UnkStruct_0208e818 *a) {
    s32 b;
    s32 c;

    if (a->mUnk_0e52 != 0) {
        a->mUnk_0e52 = a->mUnk_0e52 - 1;
        return;
    }
    switch (a->mUnk_0e4c) {
        case 3:
            if (a->mUnk_0e50 == 0) {
                func_02029f10(&a->mUnk_0e00, a->mUnk_0e54, a->mUnk_0e56);
                func_02029ee4(&a->mUnk_0e00, 1);
                a->mUnk_0e4c = 2;
                return;
            }
            b = func_02090298((s16) func_02029ef4(&a->mUnk_0e00), a->mUnk_0e54, *OFFSET_PTR(u16, a, 0xe50));
            c = func_02090298((s16) func_02029eec(&a->mUnk_0e00), a->mUnk_0e56, *OFFSET_PTR(u16, a, 0xe50));
            func_02029f10(&a->mUnk_0e00, b, c);
            if (c < 192) {
                func_02029f5c(&a->mUnk_0e00, 0);
            }
            a->mUnk_0e50 = a->mUnk_0e50 - 1;
            break;
        case 4:
            if (a->mUnk_0e50 == 0) {
                func_02029f10(&a->mUnk_0e00, 24, -32);
                a->mUnk_0e4c = 0;
                return;
            }
            b = func_02090298((s16) func_02029ef4(&a->mUnk_0e00), 24, *OFFSET_PTR(u16, a, 0xe50));
            c = func_02090298((s16) func_02029eec(&a->mUnk_0e00), -32, a->mUnk_0e50);
            func_02029f10(&a->mUnk_0e00, b, c);
            a->mUnk_0e50 = a->mUnk_0e50 - 1;
            break;
    }
}

void func_0208e6e0(UnkStruct_0208e818 *a, s16 b, s16 c) {
    a->mUnk_0e54 = b;
    a->mUnk_0e56 = c;
}

CursorObjBase *func_0208e698(CursorObjBase *a, s32 b) {
    func_02090068(a, b);
    *(void **) a = data_020e8fec;
    a->mUnk_6c = 0;
    a->mUnk_70 = 0;
    a->mUnk_72 = 0;
    a->mUnk_74 = 0;
    a->mUnk_76 = 0;
    a->mUnk_78 = 0;
    a->mUnk_7a = 0;
    a->mUnk_7b = 0;
    a->mUnk_7c = 0;
    return a;
}

CursorObjBase *func_0208e640(CursorObjBase *a, u8 b, s32 c, s32 d, s32 e, s32 f, u32 g) {
    func_0208ff78(a, b, c, d, e, f, g);
    *(void **) a = data_020e8fec;
    a->mUnk_6c = 0;
    a->mUnk_70 = 0;
    a->mUnk_72 = 0;
    a->mUnk_74 = 0;
    a->mUnk_76 = 0;
    a->mUnk_78 = 0;
    a->mUnk_7a = 0;
    a->mUnk_7b = 0;
    a->mUnk_7c = 0;
    return a;
}

CursorObjBase *func_0208e5cc(CursorObjBase *a, CursorObjBase *b) {
    func_0208fec8(a, b);
    *(void **) a = data_020e8fec;
    a->mUnk_6c = b->mUnk_6c;
    a->mUnk_70 = b->mUnk_70;
    a->mUnk_72 = b->mUnk_72;
    a->mUnk_74 = b->mUnk_74;
    a->mUnk_76 = b->mUnk_76;
    a->mUnk_78 = b->mUnk_78;
    a->mUnk_7a = b->mUnk_7a;
    a->mUnk_7b = b->mUnk_7b;
    a->mUnk_7c = b->mUnk_7c;
    return a;
}

void CursorObjBase::vfunc_08() {
    s16 b;
    s16 c;
    s32 d;
    s32 e;
    TouchObj::vfunc_08();
    if (mUnk_7c == 1) {
        if (mUnk_7a != 0) {
            mUnk_7a--;
            if (mUnk_7a == 0) {
                mUnk_7c = 0;
            }
        } else {
            mUnk_7c = 0;
        }
    } else if (mUnk_7b == 1) {
        b = func_02029ef4(this);
        c = func_02029eec(this);
        if (mUnk_74 != b || mUnk_76 != c) {
            if (mUnk_74 > b) {
                b = b + mUnk_78;
                if (mUnk_74 < b) {
                    b = mUnk_74;
                }
            } else if (mUnk_74 < b) {
                b = b - mUnk_78;
                if (mUnk_74 > b) {
                    b = mUnk_74;
                }
            }
            if (mUnk_76 > c) {
                c = c + mUnk_78;
                if (mUnk_76 < c) {
                    c = mUnk_76;
                }
            } else if (mUnk_76 < c) {
                c = c - mUnk_78;
                if (mUnk_76 > c) {
                    c = mUnk_76;
                }
            }
            func_02029f10(this, b, c);
            if (mUnk_74 == b && mUnk_76 == c) {
                mUnk_7b = 0;
            }
        } else {
            mUnk_7b = 0;
        }
    }
    if (mUnk_6c != 0) {
        d = func_02029ef4(this);
        e = func_02029eec(this);
        func_02029f10(mUnk_6c, mUnk_70 + d, mUnk_72 + e);
    }
}

void func_0208e468(CursorObjBase *a, s16 b, s16 c, u8 d, s16 e) {
    a->mUnk_74 = b;
    a->mUnk_76 = c;
    a->mUnk_78 = e;
    a->mUnk_7b = 1;
    if (d != 0) {
        a->mUnk_7a = d;
        a->mUnk_7c = 1;
    } else {
        a->mUnk_7c = 0;
    }
}

void func_0208e458(CursorObjBase *a) {
    a->mUnk_7b = 0;
    a->mUnk_7c = 0;
}

void func_0208e448(CursorObjBase *a, Obj *b, s32 c, s32 d) {
    a->mUnk_6c = b;
    a->mUnk_70 = c;
    a->mUnk_72 = d;
}

Unk0207e554D *func_0208e404(Unk0207e554D *a) {
    a->mUnk_00 = data_020e88e4;
    TouchShadowObj *p = a->mUnk_84;
    if (p != 0) {
        delete p;
        a->mUnk_84 = 0;
    }
    ((CursorObjBase *) ((u8 *) a + 4))->CursorObjBase::~CursorObjBase();
    return a;
}

Unk0207e554D *func_0208e3bc(Unk0207e554D *a) {
    a->mUnk_00 = data_020e88e4;
    TouchShadowObj *p = a->mUnk_84;
    if (p != 0) {
        delete p;
        a->mUnk_84 = 0;
    }
    ((CursorObjBase *) ((u8 *) a + 4))->CursorObjBase::~CursorObjBase();
    ::operator delete(a);
    return a;
}

void func_0208e350(Unk0207e554D *a, s32 b) {
    s32 c;
    TouchShadowObj *p;
    func_0202a148(OFFSET_PTR(Obj, a, 4), b);
    func_0202a148(a->mUnk_84, b);
    switch (b) {
        case 0:
            c = 5;
            break;
        case 1:
            c = 3;
            break;
        case 2:
            c = 4;
            break;
        case 3:
        case 6:
            c = 2;
            break;
        case 4:
        case 7:
            c = 1;
            break;
        case 5:
        case 8:
            c = 0;
            break;
    }
    a->mUnk_84->mUnk_2d = c;
    p = a->mUnk_84;
    p->mUnk_50 = 2;
    p->mUnk_52 = 2;
}

void func_0208e334(Unk0207e554D *a, s32 b) {
    func_0208fdcc(OFFSET_PTR(TouchObj, a, 4), b);
    func_02029f5c(a->mUnk_84, b);
}

void func_0208e2fc(Unk0207e554D *a, s32 b, s32 c) {
    TouchShadowObj *p;
    func_02029f10(OFFSET_PTR(Obj, a, 4), b, c);
    func_0202a140(a->mUnk_84);
    func_02029f10(a->mUnk_84, b + 2, c + 2);
    p = a->mUnk_84;
    p->mUnk_50 = 2;
    p->mUnk_52 = 2;
}

void func_0208e2c4(Unk0207e554D *a, u8 b) {
    func_02029ee4(OFFSET_PTR(Obj, a, 4), b);
    if (a->mUnk_70 != 0) {
        func_02029ee4(a->mUnk_70, b);
    }
    if (a->mUnk_84 != 0) {
        if (b == 3) {
            func_02029ee4(a->mUnk_84, b);
        } else {
            func_02029ee4(a->mUnk_84, b + 1);
        }
    }
}

void func_0208e2a8(Unk0207e554D *a, s32 b, s32 c) {
    func_0202a088(OFFSET_PTR(Obj, a, 4), b, c, 1);
    func_0208e238(a);
    func_0208e2c4(a, 1);
}

void func_0208e238(Unk0207e554D *a) {
    s32 b;
    s32 c;
    TouchShadowObj *p;
    if (a->mUnk_84 == 0) {
        p = new TouchShadowObj(*OFFSET_PTR(TouchObj, a, 4));
        a->mUnk_84 = p;
        b = func_02029eec(OFFSET_PTR(Obj, a, 4));
        c = func_02029ef4(OFFSET_PTR(Obj, a, 4));
        func_02029f10(a->mUnk_84, c + 2, b + 2);
        func_02029ee4(a->mUnk_84, 2);
    }
}

void func_0208e1d4(Unk0207e554D *a, s32 b, s32 c, s32 d, signed char e) {
    signed char f;
    switch (func_0202a140(OFFSET_PTR(Obj, a, 4))) {
        case 0:
            f = 6;
            break;
        case 1:
            f = 4;
            break;
        case 2:
            f = 4;
            break;
        case 3:
        case 6:
            f = 3;
            break;
        case 4:
        case 7:
            f = 2;
            break;
        case 5:
        case 8:
            f = 1;
            break;
    }
    func_0208fcd0(OFFSET_PTR(TouchObj, a, 4), b, c, d, e, f);
}

inline CursorObjBase::~CursorObjBase() {}

CursorObjBase *func_0208e19c(CursorObjBase *a) {
    TouchShadowObj *p = a->mUnk_80;
    if (p != 0) {
        delete p;
        a->mUnk_80 = 0;
    }
    a->CursorObjBase::~CursorObjBase();
    return a;
}

TouchShadowObj::~TouchShadowObj() {}

void func_0208e160(CursorObjBase *a, s32 b) {
    func_0202a148(a, b);
    if (a->mUnk_80 != 0) {
        func_0202a148(a->mUnk_80, b + 1);
    }
}

void func_0208e140(CursorObjBase *p, s32 q, s32 r) {
    func_02029f10(p, q, r);
    if (p->mUnk_80 != 0) {
        func_02029f10(p->mUnk_80, q + 2, r + 2);
    }
}

static inline s32 func_0208de18_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_0208e114(CursorObjBase *a, u32 b, s32 c) {
    func_02029ee4(a, b);
    if (a->mUnk_80 != 0) {
        if (c == 0 || b == 3) {
            func_02029ee4(a->mUnk_80, b);
        } else {
            func_02029ee4(a->mUnk_80, b + 1);
        }
    }
}

void func_0208e074(CursorObjBase *a, s32 b, s32 c, s32 d, s32 e, u8 f, u8 g) {
    s32 i;
    func_0208e040(a, b, c, d, e, f, g);
    for (i = 0; i < 16; i++) {
        OFFSET_PTR(u16, a, 0x84)[i] = 0x7fff;
    }
    DC_FlushRange(OFFSET_PTR(u16, a, 0x84), 32);
    if ((a->mUnk_1c != 0 && (a->mUnk_28 & 0x20) != 0 ? 1 : 0) == 0) {
        func_020b6674(data_020f5008, 0x37, (s32) OFFSET_PTR(u16, a, 0x84),
                      ((e - 1) << 5) + *(s32 *) a->mUnk_24->mUnk_04->mUnk_00, 32);
    } else {
        func_020b6674(data_020f5008, 0x68, (s32) OFFSET_PTR(u16, a, 0x84),
                      ((e - 1) << 5) + *(s32 *) a->mUnk_24->mUnk_04->mUnk_00, 32);
    }
}

void func_0208e040(CursorObjBase *a, s32 b, s32 c, s32 d, s32 e, u8 f, u8 g) {
    func_0202a088(a, b, e, f);
    func_02029f1c(a, 1);
    if (g != 0) {
        func_0208df64(a, c, d, -1);
    }
}

void func_0208e020(CursorObjBase *a, s32 b) {
    func_0208fdcc(a, b);
    if (a->mUnk_80 != 0) {
        func_02029f5c(a->mUnk_80, b);
    }
}

void func_0208df64(CursorObjBase *a, s32 b, s32 c, s32 d) {
    s32 e;
    s32 f;
    TouchShadowObj *p;
    TouchShadowObj *q;
    if (a->mUnk_80 == 0) {
        p = new TouchShadowObj(*(UnkStruct_0208fffc *) a);
        a->mUnk_80 = p;
        e = func_02029eec(a);
        f = func_02029ef4(a);
        func_02029f10(a->mUnk_80, f + 2, e + 2);
        func_02029ee4(a->mUnk_80, 1);
        if (d == -1) {
            func_0202a148(a->mUnk_80, func_0202a140(a) + 1);
        } else {
            func_0202a148(a->mUnk_80, d);
        }
        q = a->mUnk_80;
        q->mUnk_50 = b;
        q->mUnk_52 = c;
        a->mUnk_80->mUnk_2d = 0;
    }
}

void func_0208df44(CursorObjBase *a, s32 b, s32 c, signed char d, signed char e, u8 f) {
    func_0208fc94(a, b, c, 10, 5, d, e, f);
}

void func_0208df3c(CursorObjBase *a, u8 b) {
    func_0208fc8c(a, b);
}

void func_0208df34(CursorObjBase *a, s32 b) {
    a->mUnk_2d = b;
}

void func_0208df2c(CursorObjBase *a) {
    func_0208fc84(a);
}

void func_0208dea0(SubTextureObj *a, const char *b, const char *c, s32 d) {
    Unk020b4f84 e;
    FSFile f;
    func_020b5124(&e);
    a->mUnk_54 = 1;
    func_020b46d8(&f, b);
    if (func_020b4554(&f) <= a->mUnk_58) {
        func_020b44a0(&f, a->mUnk_4c, 0);
        DC_FlushRange(a->mUnk_4c, func_020b4554(&f));
        func_020b5148(&e, a->mUnk_4c, func_020b4554(&f));
        a->mUnk_50 = (s32) func_020b4fb0(&e, c);
    }
    func_0202a088(a, a->mUnk_50, d, 1);
    if (func_0208de18_inline(&f)) {
        FS_CloseFile(&f);
    }
}

void func_0208de18(SubTextureObj *a, const char *b, s32 c) {
    Unk020b4f84 d;
    FSFile e;
    func_020b5124(&d);
    a->mUnk_54 = 1;
    func_020b46d8(&e, b);
    if (func_020b4554(&e) <= a->mUnk_58) {
        func_020b44a0(&e, a->mUnk_4c, 0);
        DC_FlushRange(a->mUnk_4c, func_020b4554(&e));
        func_020b5148(&d, a->mUnk_4c, func_020b4554(&e));
        a->mUnk_50 = (s32) func_020b4f84(&d, 0);
    }
    func_0202a088(a, a->mUnk_50, c, 1);
    if (func_0208de18_inline(&e)) {
        FS_CloseFile(&e);
    }
}

void func_0208de00(SubTextureObj *a, s32 b) {
    a->mUnk_54 = 1;
    func_0202a088(a, a->mUnk_50, b, 1);
}

void SubTextureObj::vfunc_0c() {
    if (func_02029e68(this) == 0) {
        func_0202971c(this);
    }
}

void func_0208ddd4(SubTextureObj *a) {
    func_02029de4(a);
    func_02029d60(a);
    a->mUnk_54 = 0;
}

static inline u32 func_0208d814_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_0208d814_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_0208dc20(UnkStruct_020eb828 *a, s32 b, s32 c) {
    s32 d;
    s32 e;
    if (a->mUnk_19 != 0) {
        if (a->mUnk_18 != 0) {
            if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) == 0) {
                a->mUnk_18 = 0;
            }
            a->func_v2(0, c);
        } else {
            d = a->func_v4(b, c);
            switch (d) {
                case 0:
                    a->mUnk_18 = 1;
                    a->func_v2(d, c);
                    break;
                case 1:
                    if (func_0208dba8(a, 1) != 0) {
                        a->func_v2(d, c);
                        a->mUnk_04.func_v2(34);
                    }
                    break;
                case 2:
                    if (func_0208dbd4(a, 1) != 0) {
                        a->func_v2(d, c);
                        a->mUnk_04.func_v2(34);
                    }
                    break;
                case 3:
                    if (func_0208dba8(a, a->mUnk_16) != 0) {
                        a->func_v2(d, c);
                        a->mUnk_04.func_v2(34);
                    }
                    break;
                case 4:
                    if (func_0208dbd4(a, a->mUnk_16) != 0) {
                        a->func_v2(d, c);
                        a->mUnk_04.func_v2(34);
                    }
                    break;
            }
            e = a->func_v5(b, c);
            if (e != -1) {
                if (a->mUnk_17 == 0) {
                    if (e > a->mUnk_15) {
                        func_0208dbd4(a, 1);
                        a->mUnk_04.func_v2(37);
                        a->mUnk_17 = 2;
                    } else if (e < a->mUnk_15) {
                        func_0208dba8(a, 1);
                        a->mUnk_04.func_v2(37);
                        a->mUnk_17 = 1;
                    }
                } else if (a->mUnk_17 == 2) {
                    if (e > a->mUnk_15) {
                        func_0208dbd4(a, 1);
                        a->mUnk_04.func_v2(37);
                    }
                } else if (a->mUnk_17 == 1) {
                    if (e < a->mUnk_15) {
                        func_0208dba8(a, 1);
                        a->mUnk_04.func_v2(37);
                    }
                }
            }
        }
        if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) == 0) {
            a->mUnk_17 = 0;
        }
    }
}

void func_0208dc04(UnkStruct_020eb828 *a, u8 b, u8 c) {
    a->mUnk_14 = b;
    a->mUnk_15 = c;
    a->func_v3();
    a->func_v1(0);
}

s32 func_0208dbd4(UnkStruct_020eb828 *a, s32 b) {
    if (a->mUnk_15 < a->mUnk_14) {
        a->mUnk_15 = a->mUnk_15 + b;
        if (a->mUnk_15 > a->mUnk_14) {
            a->mUnk_15 = a->mUnk_14;
        }
        a->func_v3();
        return 1;
    }
    return 0;
}

s32 func_0208dba8(UnkStruct_020eb828 *a, s32 b) {
    if (a->mUnk_15 > 0) {
        a->mUnk_15 = a->mUnk_15 - b;
        if (a->mUnk_15 < 0) {
            a->mUnk_15 = 0;
        }
        a->func_v3();
        return 1;
    }
    return 0;
}

u8 func_0208db44(UnkStruct_020eb828 *a, u32 b, s32 c, s32 d) {
    s32 e;
    s32 f;
    if (b <= c) {
        return 0;
    }
    if (b >= d) {
        return a->mUnk_14;
    }
    e = a->mUnk_14;
    if (e != 0) {
        f = (s32) ((float) e * ((float) (b - c) / (float) (d - c)));
        if (e >= f) {
            return f;
        }
        return e;
    }
    return 0;
}

void UnkStruct_0206fe3c::vfunc_08() {
    TouchObj::vfunc_08();
    if (mUnk_64 == 0) {
        func_0202a148(this, mUnk_6c);
    }
}

void func_0208db1c(UnkStruct_0206fe3c *a, s32 b) {
    a->mUnk_6c = b;
    func_0202a148(a, a->mUnk_6c);
}

void func_0208daf4(UnkStruct_0206fe3c *a, s32 b, s32 c, s32 d) {
    func_0202a148(a, b);
    func_0208fcd0(a, c, d, 10, 5, 0);
}

ScrollBarCtrl::ScrollBarCtrl(s32 a) : UnkStruct_020eb828(a) {
    s32 i;
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_30 = 236;
    for (i = 0; i < 3; i++) {
        mUnk_24[i] = 0;
    }
}

ScrollBarCtrl::~ScrollBarCtrl() {
    s32 i;
    for (i = 2; i >= 0; i--) {
        if (mUnk_24[i] != 0) {
            if (mUnk_24[i] != 0) {
                ((Unk020f4724C *) mUnk_24[i])->vfunc_1();
            }
        }
    }
    if (mUnk_1c != 0) {
        func_020b20b0(mUnk_1c);
    }
}

void ScrollBarCtrl::func_v2(s32 a, s32 b) {
    switch (a) {
        case 0:
            if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) == 0) {
                func_0208db1c(mUnk_24[0], 4);
            } else {
                mUnk_15 = func_0208db44(this, b, 73, 150);
                if (mUnk_14 != 0) {
                    if ((u32) b < 73) {
                        func_02029f10(mUnk_24[0], mUnk_30, 73);
                    } else if ((u32) b > 150) {
                        func_02029f10(mUnk_24[0], mUnk_30, 150);
                    } else {
                        func_02029f10(mUnk_24[0], mUnk_30, b);
                    }
                }
                func_0208db1c(mUnk_24[0], 5);
            }
            break;
        case 1:
            func_0208daf4(mUnk_24[1], 1, 0, 0);
            break;
        case 2:
            func_0208daf4(mUnk_24[2], 3, 0, 0);
            break;
    }
}

void ScrollBarCtrl::func_v0() {
    Unk020b4f84 c;
    FSFile d;
    UnkStruct_0206fe3c *p;
    func_020b5124(&c);
    func_020cbe2c(&d);
    if (mUnk_1c == 0) {
        func_020b45b8(&d, "menu/icon_record3.dat");
        mUnk_1c = func_020b20e8(func_0208d814_inline(&d, 1));
        func_020b44a0(&d, mUnk_1c, 0);
        DC_FlushRange(mUnk_1c, func_020b4554(&d));
        func_020b5148(&c, mUnk_1c, func_020b4554(&d));
        mUnk_20 = func_020b4fb0(&c, data_020ead1c);
    }
    if (mUnk_24[0] == 0) {
        p = new UnkStruct_0206fe3c(0);
        mUnk_24[0] = p;
        func_0202a088(mUnk_24[0], (s32) mUnk_20, 3, 1);
        func_0208db1c(mUnk_24[0], 4);
        func_02029f10(mUnk_24[0], mUnk_30, 73);
        func_0208fdb4(mUnk_24[0], 1, -12, -8, 12, 8);
        *OFFSET_PTR(u8, mUnk_24[0], 0x69) = 1;
        func_0208fdcc(mUnk_24[0], 1);
        func_02029ee4(mUnk_24[0], 0);
    }
    if (mUnk_24[1] == 0) {
        p = new UnkStruct_0206fe3c(*mUnk_24[0]);
        mUnk_24[1] = p;
        func_0208db1c(mUnk_24[1], 0);
        func_02029f10(mUnk_24[1], mUnk_30, 53);
        func_0208fdb4(mUnk_24[1], 1, -12, -8, 12, 8);
    }
    if (mUnk_24[2] == 0) {
        p = new UnkStruct_0206fe3c(*mUnk_24[0]);
        mUnk_24[2] = p;
        func_0208db1c(mUnk_24[2], 2);
        func_02029f10(mUnk_24[2], mUnk_30, 171);
        func_0208fdb4(mUnk_24[2], 1, -12, -8, 12, 8);
    }
    if (func_0208d814_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

void ScrollBarCtrl::func_v1(s32 a) {
    func_0208fdcc(mUnk_24[0], a);
    func_0208fdcc(mUnk_24[1], a);
    func_0208fdcc(mUnk_24[2], a);
    mUnk_19 = a == 0 ? 1 : 0;
}

void ScrollBarCtrl::func_v3() {
    func_02029f10(mUnk_24[0], mUnk_30, mUnk_15 * 77 / mUnk_14 + 73);
}

s32 ScrollBarCtrl::func_v4(s32 a, s32 b) {
    s32 i;
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        if (func_0208fd3c(mUnk_24[0], a, b) != 0) {
            return 0;
        }
    }
    if ((mUnk_1a == 0 && (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) ||
        (mUnk_1a != 0 && (func_02001aec(&data_020f1878->mUnk_1c) & 0x4000) != 0)) {
        for (i = 1; i < 3; i++) {
            if (func_0208fd3c(mUnk_24[i], a, b) != 0) {
                mUnk_1a = 1;
                return i;
            }
        }
        mUnk_1a = 0;
    }
    if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) == 0) {
        mUnk_1a = 0;
    }
    if ((func_02001aec(&data_020f1878->mUnk_1c) & 0x40) != 0) {
        return 1;
    }
    if ((func_02001aec(&data_020f1878->mUnk_1c) & 0x80) != 0) {
        return 2;
    }
    if ((func_02001aec(&data_020f1878->mUnk_1c) & 0x20) != 0) {
        return 3;
    }
    if ((func_02001aec(&data_020f1878->mUnk_1c) & 0x10) != 0) {
        return 4;
    }
    return -1;
}

static inline u32 func_0208cca4_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_0208cca4_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

s32 ScrollBarCtrl::func_v5(u32 b, u32 c) {
    if ((mUnk_1b == 0 && (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) ||
        (mUnk_1b != 0 && (func_02001aec(&data_020f1878->mUnk_1c) & 0x4000) != 0)) {
        if (c >= 65 && c <= 158 && b >= mUnk_30 - 12 && b <= mUnk_30 + 12) {
            mUnk_1b = 1;
            return func_0208db44(this, c, 65, 158);
        }
        mUnk_1b = 0;
    }
    if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) == 0) {
        mUnk_1b = 0;
    }
    return -1;
}

DictionaryScrollBarCtrl::DictionaryScrollBarCtrl(s32 a) : UnkStruct_020eb828(a) {
    s32 i;
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_30 = 236;
    for (i = 0; i < 3; i++) {
        mUnk_24[i] = 0;
    }
}

DictionaryScrollBarCtrl::~DictionaryScrollBarCtrl() {
    s32 i;
    for (i = 2; i >= 0; i--) {
        if (mUnk_24[i] != 0) {
            if (mUnk_24[i] != 0) {
                ((Unk020f4724C *) mUnk_24[i])->vfunc_1();
            }
        }
    }
    if (mUnk_1c != 0) {
        func_020b20b0(mUnk_1c);
    }
}

void DictionaryScrollBarCtrl::func_v2(s32 a, s32 b) {
    switch (a) {
        case 0:
            mUnk_15 = func_0208db44(this, b, 65, 152);
            if (mUnk_14 != 0) {
                if ((u32) b < 65) {
                    func_02029f10(mUnk_24[0], mUnk_30, 65);
                } else if ((u32) b > 152) {
                    func_02029f10(mUnk_24[0], mUnk_30, 152);
                } else {
                    func_02029f10(mUnk_24[0], mUnk_30, b);
                }
            }
            break;
        case 1:
            func_0208daf4(mUnk_24[1], 3, 0, -2);
            break;
        case 2:
            func_0208daf4(mUnk_24[2], 4, 0, 2);
            break;
    }
}

void DictionaryScrollBarCtrl::func_v0() {
    Unk020b4f84 c;
    FSFile d;
    UnkStruct_0206fe3c *p;
    func_020b5124(&c);
    func_020cbe2c(&d);
    if (mUnk_1c == 0) {
        func_020b45b8(&d, "mainmenu/icon_rangerdict3.dat");
        mUnk_1c = func_020b20e8(func_0208cca4_inline(&d, 1));
        func_020b44a0(&d, mUnk_1c, 0);
        DC_FlushRange(mUnk_1c, func_020b4554(&d));
        func_020b5148(&c, mUnk_1c, func_020b4554(&d));
        mUnk_20 = func_020b4fb0(&c, data_020ead1c);
    }
    if (mUnk_24[0] == 0) {
        p = new UnkStruct_0206fe3c(0);
        mUnk_24[0] = p;
        func_0202a088(mUnk_24[0], (s32) mUnk_20, 2, 1);
        func_0208db1c(mUnk_24[0], 0);
        func_02029f10(mUnk_24[0], mUnk_30, 65);
        func_0208fdb4(mUnk_24[0], 1, -12, -8, 12, 8);
        *OFFSET_PTR(u8, mUnk_24[0], 0x69) = 1;
        func_0208fdcc(mUnk_24[0], 1);
        func_02029ee4(mUnk_24[0], 0);
    }
    if (mUnk_24[1] == 0) {
        p = new UnkStruct_0206fe3c(*mUnk_24[0]);
        mUnk_24[1] = p;
        func_0208db1c(mUnk_24[1], 1);
        func_02029f10(mUnk_24[1], mUnk_30, 46);
        func_0208fdb4(mUnk_24[1], 1, -12, -8, 12, 8);
    }
    if (mUnk_24[2] == 0) {
        p = new UnkStruct_0206fe3c(*mUnk_24[0]);
        mUnk_24[2] = p;
        func_0208db1c(mUnk_24[2], 2);
        func_02029f10(mUnk_24[2], mUnk_30, 171);
        func_0208fdb4(mUnk_24[2], 1, -12, -8, 12, 8);
    }
    if (func_0208cca4_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

void DictionaryScrollBarCtrl::func_v1(s32 a) {
    func_0208fdcc(mUnk_24[0], a);
    func_0208fdcc(mUnk_24[1], a);
    func_0208fdcc(mUnk_24[2], a);
    mUnk_19 = a == 0 ? 1 : 0;
}

void DictionaryScrollBarCtrl::func_v3() {
    func_02029f10(mUnk_24[0], mUnk_30, mUnk_15 * 87 / mUnk_14 + 65);
}

s32 DictionaryScrollBarCtrl::func_v4(s32 a, s32 b) {
    s32 i;
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        if (func_0208fd3c(mUnk_24[0], a, b) != 0) {
            return 0;
        }
    }
    if ((mUnk_1a == 0 && (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) ||
        (mUnk_1a != 0 && (func_02001aec(&data_020f1878->mUnk_1c) & 0x4000) != 0)) {
        for (i = 1; i < 3; i++) {
            if (func_0208fd3c((TouchObj *) mUnk_24[i], a, b) != 0) {
                mUnk_1a = 1;
                return i;
            }
        }
        mUnk_1a = 0;
    }
    if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) == 0) {
        mUnk_1a = 0;
    }
    if ((func_02001aec(&data_020f1878->mUnk_1c) & 0x40) != 0) {
        return 1;
    }
    if ((func_02001aec(&data_020f1878->mUnk_1c) & 0x80) != 0) {
        return 2;
    }
    if ((func_02001aec(&data_020f1878->mUnk_1c) & 0x20) != 0) {
        return 3;
    }
    if ((func_02001aec(&data_020f1878->mUnk_1c) & 0x10) != 0) {
        return 4;
    }
    return -1;
}

s32 DictionaryScrollBarCtrl::func_v5(u32 a, u32 b) {
    if ((mUnk_1b == 0 && (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) ||
        (mUnk_1b != 0 && (func_02001aec(&data_020f1878->mUnk_1c) & 0x4000) != 0)) {
        if (b >= 57 && b <= 160 && a >= mUnk_30 - 12 && a <= mUnk_30 + 12) {
            mUnk_1b = 1;
            return func_0208db44(this, b, 57, 160);
        }
        mUnk_1b = 0;
    }
    if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) == 0) {
        mUnk_1b = 0;
    }
    return -1;
}

MenuCompeTimer::MenuCompeTimer() : mUnk_04(0xf80) {
    s32 i;
    mUnk_3c = 0;
    mUnk_60 = -1;
    mUnk_61 = 0;
    mUnk_62 = 0;
    mUnk_64 = 0;
    for (i = 0; i < 7; i++) {
        mUnk_44[i] = 0;
    }
}

MenuCompeTimer::~MenuCompeTimer() {
    func_0208cd44(this);
    if (mUnk_3c != 0) {
        func_020b20b0(mUnk_3c);
    }
}

void func_0208cf98(MenuCompeTimer *a, s32 b) {
    s32 c;
    s32 d;
    s32 e;
    Obj *p = a->mUnk_44[0];
    if (p != 0) {
        c = b % 60;
        d = c * 100 / 60;
        b = b - c;
        e = b % 3600 / 60;
        func_0202a148(p, b / 3600);
        func_0202a148(a->mUnk_44[1], 11);
        func_0202a148(a->mUnk_44[2], e / 10);
        func_0202a148(a->mUnk_44[3], e % 10);
        func_0202a148(a->mUnk_44[4], 10);
        func_0202a148(a->mUnk_44[5], d / 10);
        func_0202a148(a->mUnk_44[6], d % 10);
    }
}

void MenuCompeTimer::func_v2() {
    if (mUnk_44[0] != 0) {
        func_0208cf98(this, data_020f18c8->vfunc_23(0));
        switch (mUnk_61) {
            case 0:
                mUnk_64 = 0;
                mUnk_62 = mUnk_64;
                break;
            case 1:
                if (mUnk_64 > 0) {
                    mUnk_64 = mUnk_64 - 3;
                    mUnk_62 = mUnk_62 - 3;
                } else {
                    mUnk_64 = 0;
                    mUnk_62 = 0;
                    mUnk_61 = 0;
                }
                break;
            case 2:
                break;
            case 3:
                if (mUnk_64 < 30) {
                    mUnk_64 = mUnk_64 + 3;
                    mUnk_62 = mUnk_62 + 3;
                } else {
                    mUnk_64 = 30;
                    mUnk_62 = 30;
                    mUnk_61 = 2;
                }
                break;
        }
        func_0208cd18(this);
    }
}

void func_0208ce24(MenuCompeTimer *a) {
    u32 v[3];
    Unk020b4f84 f;
    FSFile g;
    v[1] = (u32) OFFSET_PTR(u8, a, 4);
    v[0] = func_0200140c((u32 *) data_020f1864, &v[1]);
    if (a->mUnk_3c == 0) {
        func_020b5124(&f);
        func_020cbe2c(&g);
        func_020b45b8(&g, "menu/icon_capcompe.dat");
        a->mUnk_3c = func_020b20e8(func_0208cca4_inline(&g, 1));
        func_020b44a0(&g, a->mUnk_3c, 0);
        DC_FlushRange(a->mUnk_3c, func_020b4554(&g));
        func_020b5148(&f, a->mUnk_3c, func_020b4554(&g));
        a->mUnk_40 = func_020b4fb0(&f, data_020ead1c);
        if (func_0208cca4_inline2(&g)) {
            FS_CloseFile(&g);
        }
    }
    v[2] = v[0];
    func_0200140c((u32 *) data_020f1864, &v[2]);
}

void func_0208cd80(MenuCompeTimer *a, s32 b) {
    u32 v[3];
    s32 i;
    a->mUnk_60 = b;
    v[1] = (u32) OFFSET_PTR(u8, a, 4);
    v[0] = func_0200140c((u32 *) data_020f1864, &v[1]);
    if (a->mUnk_44[0] == 0) {
        a->mUnk_44[0] = new Obj(0);
        func_0202a088(a->mUnk_44[0], (s32) a->mUnk_40, 1, 1);
        func_02029ee4(a->mUnk_44[0], 2);
        func_02029f5c(a->mUnk_44[0], 0);
        for (i = 1; i < 7; i++) {
            a->mUnk_44[i] = new Obj(*a->mUnk_44[0]);
        }
    }
    func_0208cf98(a, data_020f18c8->vfunc_23(0));
    func_0208cd18(a);
    v[2] = v[0];
    func_0200140c((u32 *) data_020f1864, &v[2]);
}

void func_0208cd44(MenuCompeTimer *a) {
    s32 i;
    for (i = 0; i < 7; i++) {
        if (a->mUnk_44[i] != 0) {
            func_02029f5c(a->mUnk_44[i], 1);
            if (a->mUnk_44[i] != 0) {
                ((Unk020f4724C *) a->mUnk_44[i])->vfunc_1();
            }
            a->mUnk_44[i] = 0;
        }
    }
    a->mUnk_60 = -1;
}

void func_0208cd18(MenuCompeTimer *a) {
    s32 i;
    for (i = 0; i < 7; i++) {
        func_02029f10(a->mUnk_44[i], a->mUnk_62 + (i * 16 + 140), a->mUnk_64 + 164);
    }
}

void func_0208ccec(Unk0208ccecB *a) {
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_06 = 0;
    a->mUnk_08 = 0;
    a->mUnk_0a = 0;
    a->mUnk_0c = 0;
    a->mUnk_10 = 0;
    a->mUnk_14 = 0;
    a->mUnk_18 = 0;
    a->mUnk_1c = 0;
    a->mUnk_1e = 0;
    a->mUnk_1f = 0;
    a->mUnk_20 = 0;
    a->mUnk_21 = 0;
    a->mUnk_22 = 0;
}

void func_0208cca4(void *a, int b, int c, int d, int e) {
    Unk0208cca4A *p = (Unk0208cca4A *) a;
    p->mUnk_32 = b;
    p->mUnk_33 = c;
    p->mUnk_38 = e;
    p->mUnk_3c = d;
    if (p->mUnk_38 == 0) {
        if (p->mUnk_32 != 0) {
            func_02020214(a, d);
        }
        if (p->mUnk_33 != 0) {
            func_020201f0(a, d);
        }
    }
}

void func_0208cc78(MenuClearChecker *a, int b) {
    if (a->mUnk_32 != 0) {
        func_020202dc(a, b);
    }
    if (a->mUnk_33 != 0) {
        func_02020294(a, b);
    }
}

s32 func_0208cc4c(void *p, s32 q) {
    s32 i;
    for (i = 0; i < 18; i++) {
        if (q == data_020ea2ec[i].mUnk_00) {
            return data_020ea2ec[i].mUnk_04;
        }
    }
    return -1;
}

s32 func_0208cc18(void *a, s32 b, u16 *c) {
    return func_020901d4(b, c, func_020178c4(data_020f18ac->mUnk_60dc), 2, 0, 0);
}

s32 func_0208cbb8() {
    Unk02017a30 *p = data_020f18ac->mUnk_60dc;
    s32 r;
    s32 n;
    s32 i;
    if (func_02017b34(p) == 0) {
        return 0;
    }
    r = 0;
    p = data_020f18ac->mUnk_60dc;
    n = p->mUnk_20;
    i = r;
    if (n > 0) {
        for (; i < n; i++) {
            if (p->mUnk_24[i].mUnk_00 == 1) {
                r++;
            }
        }
    }
    if (func_020179d8(p) != -1) {
        r--;
    }
    return r;
}

s32 func_0208cb8c(void *a) {
    s32 r = func_0208cbb8();
    if (func_02017a04(data_020f18ac->mUnk_60dc) != -1) {
        r--;
    }
    return r;
}

s32 func_0208cb44() {
    s32 r;
    if (func_02017b34(data_020f18ac->mUnk_60dc) == 0) {
        return 0;
    }
    r = func_02017984(data_020f18ac->mUnk_60dc);
    if (func_020179d8(data_020f18ac->mUnk_60dc) != -1) {
        r--;
    }
    return r;
}

s32 func_0208cb18(void *a) {
    s32 r = func_0208cb44();
    if (func_02017a04(data_020f18ac->mUnk_60dc) != -1) {
        r--;
    }
    return r;
}

void func_0208c9d4(MenuBase *a, s32 b) {
    s32 n = data_020f18ac->mUnk_60dc[0].mUnk_20;
    s32 i;
    u16 c;
    Unk02017a30 *d;
    switch (b) {
        case 0:
            a->mUnk_0040 = 0;
            for (i = 0; i < n; i++) {
                if (data_020f18ac->mUnk_60dc[0].mUnk_24[a->mUnk_0040].mUnk_00 == 1) {
                    return;
                }
                c = *(const u16 *) &a->mUnk_0040;
                a->mUnk_0040 = c + 1;
                if (a->mUnk_0040 > n) {
                    a->mUnk_0040 = 0;
                }
            }

            break;

        case 1:
            a->mUnk_0040 = a->mUnk_0040 + 1;
            if (a->mUnk_0040 >= n) {
                a->mUnk_0040 = 0;
            }
            for (i = 0; i < n; i++) {
                d = (Unk02017a30 *) (&data_020f18ac->mUnk_60dc[0]);
                if (d->mUnk_24[a->mUnk_0040].mUnk_00 == 1) {
                    return;
                }
                ++a->mUnk_0040;
                if (a->mUnk_0040 >= n) {
                    a->mUnk_0040 = 0;
                }
            }

            break;

        case 2:
            switch (*(const u16 *) &a->mUnk_0040) {
                default:
                    a->mUnk_0040 = a->mUnk_0040 - 1;
                    break;

                case 0:
                    a->mUnk_0040 = (u8) (n - 1);
                    break;
            }

            for (i = 0; i < n; i++) {
                u16 t = a->mUnk_0040;
                if (data_020f18ac->mUnk_60dc[0].mUnk_24[t].mUnk_00 == 1) {
                    return;
                }
                if (t != 0) {
                    a->mUnk_0040 -= 1;
                } else {
                    a->mUnk_0040 = (u8) (n - 1);
                }
            }

            break;
    }
}

MenuMiniMapFirst::MenuMiniMapFirst(s32 *a)
    : MenuBase(*(Unk020737c8D *) a), mUnk_0844(0), mUnk_0848(0), mUnk_0870(0, 2), mUnk_08e0(-1), mUnk_08e4(0) {}

static inline u32 func_0208c1e0_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_0208c1e0_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

MenuMiniMapFirst::~MenuMiniMapFirst() {
    if (mUnk_0844 != 0) {
        func_020b20b0(mUnk_0844);
    }
}

s32 MenuMiniMapFirst::func_v2() {
    s32 r;
    func_0208ea0c(OFFSET_PTR(UnkStruct_0208eebc, this, 0x870));
    if (mUnk_08e4 == 0) {
        r = func_0208c744(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
        switch (r) {
            case 14:
                mUnk_08e0 = 0;
                OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(36);
                func_0208e938(OFFSET_PTR(UnkStruct_0208eebc, this, 0x870), (signed char) (u8) r, 6, 6, 2, 10, 5);
                break;
            case 15:
                mUnk_08e0 = 1;
                OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(37);
                func_0208e938(OFFSET_PTR(UnkStruct_0208eebc, this, 0x870), (signed char) (u8) r, 6, 6, 2, 10, 5);
                break;
        }
    }
    return 1;
}

void MenuMiniMapFirst::func_v4() {
    mUnk_0014.mUnk_1f = 1;
    mUnk_08e4 = 1;
}

s32 MenuMiniMapFirst::func_v5() {
    return mUnk_08e4;
}

s32 MenuMiniMapFirst::func_v9(s32 a, s32 b) {
    u8 r = func_0208ea70(OFFSET_PTR(UnkStruct_0208eebc, this, 0x870), a, b);
    if (r == 0) {
        return -1;
    }
    return r;
}

s32 func_0208c744(MenuMiniMapFirst *a, s32 b, s32 c) {
    if (func_0208e8bc(OFFSET_PTR(UnkStruct_0208eebc, a, 0x870)) != 0) {
        u8 r;
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            r = func_0208ea70(OFFSET_PTR(UnkStruct_0208eebc, a, 0x870), b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1) {
            if (a->mUnk_0870.mUnk_6c == 0) {
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 1) != 0) {
                    return 14;
                }
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                    return 15;
                }
            }
        }
    }
    return -1;
}

void MenuMiniMapFirst::func_v10(s32 a) {
    if (a == 15) {
        func_0208ee58(OFFSET_PTR(UnkStruct_0208eebc, this, 0x870), a, 128, 96, 30, 0);
    } else {
        func_0208ee58(OFFSET_PTR(UnkStruct_0208eebc, this, 0x870), a, 128, 96, 0, 0);
    }
    mUnk_08e0 = -1;
}

MenuMiniMapBase::MenuMiniMapBase(s32 *a)
    : MenuBase(*(Unk020737c8D *) a), mUnk_57a8(0), mUnk_57ac(0), mUnk_57b0(0), mUnk_57b4(0), mUnk_57b8(0), mUnk_57e0(0),
      mUnk_5808(0), mUnk_5830(0), mUnk_592c(0, 4), mUnk_599c(-1), mUnk_59a0(-1), mUnk_59a8(0), mUnk_59ac(0),
      mUnk_59b0(0), mUnk_59b1(1) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, "menubg/menu_radarmes.dat");
    mUnk_57ac = func_020b20e8(func_0208c1e0_inline(&d, 1));
    func_020b44a0(&d, mUnk_57ac, 0);
    DC_FlushRange(mUnk_57ac, func_020b4554(&d));
    func_020b5148(&c, mUnk_57ac, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, "menu_radarmesDesc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_57e0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_57e0, OFFSET_PTR(void, this, 0x37a8));
    func_0202b5c8((Unk0202ba08 *) &mUnk_57e0, 4, 0x4000, 32, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_57e0, e, 4, 0, 0);
    func_020b45b8(&d, "menubg/menu_radar.dat");
    mUnk_57b0 = func_020b20e8(func_0208c1e0_inline(&d, 1));
    func_020b44a0(&d, mUnk_57b0, 0);
    DC_FlushRange(mUnk_57b0, func_020b4554(&d));
    func_020b5148(&c, mUnk_57b0, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, "menu_radarDesc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_5808, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_5808, OFFSET_PTR(void, this, 0x3fa8));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5808, 5, 0x3000, 0x60, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_5808, e, 5, 0, 0);
    func_020b45b8(&d, "menubg/menu_radar1x1.dat");
    u32 f = func_020b4554(&d);
    func_020b45b8(&d, "menubg/menu_radar2x2.dat");
    if (f < func_020b4554(&d)) {
        f = func_020b4554(&d);
    }
    mUnk_57b4 = func_020b20e8(((f >> 2) + 1) << 2);
    func_020b44a0(&d, mUnk_57b4, 0);
    DC_FlushRange(mUnk_57b4, func_020b4554(&d));
    func_020b5148(&c, mUnk_57b4, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, "menu_radar2x2Desc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_5830, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_5830, OFFSET_PTR(void, this, 0x4fa8));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5830, 6, 0x1000, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_5830, e, 6, 0, 0);
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    func_020200cc(this, 23);
    mUnk_5858 = 0;
    mUnk_585c = 0;
    {
        s32 i;
        for (i = 0; i < 21; i++) {
            mUnk_5860[i] = 0;
        }
        for (i = 0; i < 30; i++) {
            mUnk_58b4[i] = 0;
        }
    }
    func_0208b800(this);
    func_0208b708(this);
    *OFFSET_PTR(s32, this, 0x28) = 0;
    *OFFSET_PTR(s32, this, 0x2c) = 0;
    if (((signed char *) this)[0x31] == 29) {
        mUnk_59b0 = 1;
    }
    func_0208b920(this);
    func_02065c30(data_020f458c, 16);
    func_0208cc78((MenuClearChecker *) this, 10);
    if (func_0208c1e0_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

MenuMiniMapBase::~MenuMiniMapBase() {
    s32 i;
    if (mUnk_57a8 != 0) {
        func_020b20b0(mUnk_57a8);
    }
    if (mUnk_57ac != 0) {
        func_020b20b0(mUnk_57ac);
    }
    if (mUnk_57b0 != 0) {
        func_020b20b0(mUnk_57b0);
    }
    if (mUnk_57b4 != 0) {
        func_020b20b0(mUnk_57b4);
    }
    for (i = 0; i < 21; i++) {
        if (mUnk_5860[i] != 0) {
            if (mUnk_5860[i] != 0) {
                ((Unk020f4724C *) mUnk_5860[i])->vfunc_1();
            }
            mUnk_5860[i] = 0;
        }
    }
    for (i = 0; i < 30; i++) {
        if (mUnk_58b4[i] != 0) {
            if (mUnk_58b4[i] != 0) {
                ((Unk020f4724C *) mUnk_58b4[i])->vfunc_1();
            }
            mUnk_58b4[i] = 0;
        }
    }
    if (mUnk_5858 != 0) {
        func_020b20b0(mUnk_5858);
    }
    if (mUnk_585c != 0) {
        func_020b20b0(mUnk_585c);
    }
    func_020b66c8(data_020f5008, 129, 0, 0);
    if (func_02098a3c(data_020f4754, mUnk_59a4) != 0) {
        MessageWindow *p = mUnk_59a4;
        if (p != 0) {
            p->~MessageWindow();
            ::operator delete(p);
        }
    }
}

static inline s32 func_0208acc4_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_0208acc4_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

s32 MenuMiniMapBase::func_v2() {
    s32 r;
    func_0208ea0c(&mUnk_592c);
    if (mUnk_59b1 != 0) {
        func_v29(1);
        func_v28();
        mUnk_59b1 = 0;
    } else {
        func_0208b920(this);
        if (func_v29(0) != 0) {
            func_v28();
        }
        func_v26();
        switch (mUnk_59b0) {
            case 0:
                r = func_0208b610(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                switch (r) {
                    case 14:
                        mUnk_599c = 0;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(36);
                        func_0208e938(&mUnk_592c, (signed char) (u8) r, 6, 6, 2, 10, 5);
                        break;
                    case 15:
                        mUnk_599c = 1;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(37);
                        func_0208e938(&mUnk_592c, (signed char) (u8) r, 6, 6, 2, 10, 5);
                        break;
                }
                break;
            case 1:
                if (func_0208e8e8(&mUnk_592c) == 0) {
                    mUnk_59b0 = 2;
                    func_v10(29);
                    if (func_02098a3c(data_020f4754, mUnk_59a4) != 0) {
                        MessageWindow *p = mUnk_59a4;
                        if (p != 0) {
                            p->~MessageWindow();
                            ::operator delete(p);
                        }
                    }
                }
                break;
            case 2:
                if (func_v18() != 0) {
                    r = func_v9(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                    if (r != -1) {
                        if (r == 32) {
                            mUnk_599c = 1;
                            OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(30);
                            func_0208e938(&mUnk_592c, (signed char) (u8) r, 6, 6, 2, 10, 5);
                            mUnk_59a0 = 1;
                            mUnk_59b0 = 5;
                        } else {
                            switch (r) {
                                case 28:
                                    mUnk_59a0 = 2;
                                    break;
                                case 29:
                                    mUnk_59a0 = 3;
                                    break;
                                case 30:
                                    mUnk_59a0 = 4;
                                    break;
                                case 31:
                                    mUnk_59a0 = 5;
                                    break;
                            }
                            OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(36);
                            func_0208e938(&mUnk_592c, (signed char) (u8) r, 6, 6, 2, 10, 5);
                            mUnk_59b0 = 5;
                        }
                    }
                }
                break;
            case 5:
                if (func_0208e8e8(&mUnk_592c) == 0) {
                    if (func_02062700(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4)) != 0) {
                        func_020707e8((Unk020707e8 *) data_020f4724);
                    }
                    mUnk_599c = mUnk_59a0;
                    mUnk_59b0 = 0;
                }
                break;
            case 6:
                if (func_02098a3c(data_020f4754, mUnk_59a4) != 0) {
                    MessageWindow *p = mUnk_59a4;
                    if (p != 0) {
                        p->~MessageWindow();
                        ::operator delete(p);
                    }
                }
                if (func_0208e8e8(&mUnk_592c) == 0) {
                    if (func_02062700(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4)) != 0) {
                        func_020707e8((Unk020707e8 *) data_020f4724);
                    }
                }
                break;
        }
    }
    return 2;
}

void MenuMiniMapBase::func_v4() {
    func_0208cca4(this, 0, 1, 10, 0);
    func_02065ccc(data_020f458c, 16);
    mUnk_0014.mUnk_08 = 24;
    mUnk_0014.mUnk_0a = -32;
    func_v27();
}

s32 MenuMiniMapBase::func_v5() {
    return func_02020430(this);
}

void func_0208b920(MenuMiniMapBase *a) {
    Unk0208b920A t[74];
    Vec3 u;
    Vec3 *v1;
    Unk02040018E *o;
    s32 d;
    Obj **w;
    s32 e;
    UnkStruct_020346f0 *l;
    s32 v2;
    s32 v3;
    s32 n;
    s32 j;
    s32 i;
    s32 k;
    s32 m;
    s32 x;
    s32 y;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    Vec3 v = *func_02017b34(data_020f18ac->mUnk_60dc)->vfunc_130();
    Vec3 b;
    v2 = (u32) v.x << 7 >> 16;
    v3 = (u32) v.z << 7 >> 16;
    func_020b66c8(data_020f5008, 129, (u16) (v2 >> 2 & 255), (u16) (v3 >> 2 & 255));
    if (a->mUnk_585c != 0) {
        func_0202a148(a->mUnk_58b4[0],
                      ((0x388c - func_02017b34(data_020f18ac->mUnk_60dc)->vfunc_138()) / 0xc91 & 7) + 5);
        func_02029f5c(a->mUnk_58b4[0], func_02003e48((Unk02003260A *) func_02017b34(data_020f18ac->mUnk_60dc)) == 0);
        n = 0;
        o = *((Unk02040018E **) ((u8 *) func_02017b34(data_020f18ac->mUnk_60dc) + 0x2f8));
        m = *((s32 *) ((u8 *) o + 0x364));
        for (i = 1; i < m; i++) {
            if (func_020502bc(o, i) != 0) {
                b = func_0205032c(o, i);
                u = b;
                t[n].mUnk_00 = 3;
                t[n].mUnk_04 = u.x >> 9;
                t[n].mUnk_06 = u.z >> 9;
                n++;
            }
        }

        for (l = o->vfunc_10()->mUnk_00; l != 0; l = l->mUnk_490) {
            e = l->vfunc_54();
            if (e == 3) {
                t[n].mUnk_00 = 2;
            } else if (e == 5) {
                t[n].mUnk_00 = 4;
            } else if (e == 6) {
                t[n].mUnk_00 = 6;
            } else {
                continue;
            }
            v1 = l->vfunc_76();
            j = v1->z;
            t[n].mUnk_04 = v1->x >> 9;
            t[n].mUnk_06 = j >> 9;
            n++;
        }

        for (l = o->mUnk_19a0; l != 0; l = l->mUnk_488) {
            e = l->vfunc_54();
            if (e == 3) {
                t[n].mUnk_00 = 2;
            } else if (e == 5) {
                t[n].mUnk_00 = 4;
            } else if (e == 6) {
                t[n].mUnk_00 = 6;
            } else {
                continue;
            }
            v1 = l->vfunc_76();
            j = v1->z;
            t[n].mUnk_04 = v1->x >> 9;
            t[n].mUnk_06 = j >> 9;
            n++;
        }

        k = 1;
        i = 0;
        x0 = v2 - 256;
        x1 = v2 + 256;
        y0 = v3 - 256;
        y1 = v3 + 256;
        for (; i < n; i++) {
            y = t[i].mUnk_06;
            x = t[i].mUnk_04;
            if (x > x0 && x < x1 && y > y0 && y < y1) {
                v2 = (u32) v.x << 7 >> 16;
                v3 = (u32) v.z << 7 >> 16;
                w = (Obj **) ((u8 *) a + k * 4 + 0x58b4);
                func_02029f10(*w, (s16) ((x - v2 >> 2) + 62), (s16) ((y - v3 >> 2) + 88));
                d = 0;
                switch (t[i].mUnk_00) {
                    case 2:
                        d = 0;
                        break;
                    case 1:
                        d = 1;
                        break;
                    case 3:
                        d = 2;
                        break;
                    case 4:
                        d = 3;
                        break;
                    case 5:
                        d = 4;
                        break;
                    case 6:
                        d = 1;
                        break;
                }

                if (d != func_0202a140(*w)) {
                    func_02029e84(*w);
                    func_0202a148(*w, d);
                }
                k++;
            }
        }

        for (; k < 30; k++) {
            func_02029f10(a->mUnk_58b4[k], -32, -32);
        }
    }
}

void func_0208b800(MenuMiniMapBase *a) {
    Unk020b4f84 g;
    FSFile f;
    u8 *p;
    s32 i;
    s32 j;

    func_020cbe2c(&f);
    func_020b5124(&g);
    func_020b45b8(&f, data_020eb218);
    a->mUnk_5858 = func_020b20e8(func_0208acc4_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_5858, 0);
    DC_FlushRange(a->mUnk_5858, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_5858, func_020b4554(&f));
    p = func_020b4f84(&g, 0);
    a->mUnk_5860[0] = new Obj(32);
    func_0202a088(a->mUnk_5860[0], (s32) p, 4, 1);
    func_02029f5c(a->mUnk_5860[0], 1);
    for (i = 1; i < 21; i++) {
        a->mUnk_5860[i] = new Obj(*a->mUnk_5860[0]);
        func_02029f5c(a->mUnk_5860[i], 1);
    }
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 3; j++) {
            func_02029f10(a->mUnk_5860[i * 3 + j], j * 16 + 192, i * 16 + 32);
        }
    }
    if (func_0208acc4_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_0208b708(MenuMiniMapBase *a) {
    Unk020b4f84 g;
    FSFile f;
    u8 *p;
    u32 i;

    func_020cbe2c(&f);
    func_020b5124(&g);
    func_020b45b8(&f, "menu/icon_minimap.dat");
    a->mUnk_585c = func_020b20e8(func_0208acc4_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_585c, 0);
    DC_FlushRange(a->mUnk_585c, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_585c, func_020b4554(&f));
    p = func_020b4f84(&g, 0);
    a->mUnk_58b4[0] = new Obj(32);
    func_0202a088(a->mUnk_58b4[0], (s32) p, 2, 1);
    func_02029f10(a->mUnk_58b4[0], 62, 88);
    func_0202a148(a->mUnk_58b4[0], 5);
    for (i = 1; i < 30; i++) {
        a->mUnk_58b4[i] = new Obj(*a->mUnk_58b4[0]);
        func_02029ee4(a->mUnk_58b4[i], 2);
    }
    if (func_0208acc4_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

s32 MenuMiniMapBase::func_v9(s32 a, s32 b) {
    u8 r;
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        r = func_0208ea70(OFFSET_PTR(UnkStruct_0208eebc, this, 0x592c), a, b);
        if (r != 0) {
            return r;
        }
    }
    if (data_020e50e0 == 1 && mUnk_592c.mUnk_6c == 0) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
            return 32;
        }
    }
    return -1;
}

s32 func_0208b610(MenuMiniMapBase *a, s32 b, s32 c) {
    if (func_0208e8bc(OFFSET_PTR(UnkStruct_0208eebc, a, 0x592c)) != 0) {
        s32 r;
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            r = a->func_v9(b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1 && a->mUnk_592c.mUnk_6c == 0) {
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 1) != 0) {
                return 14;
            }
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                return 15;
            }
        }
    }
    return 0;
}

void MenuMiniMapBase::func_v10(s32 a) {
    if (a == 29) {
        func_020707c8(data_020f4724);
        func_0208eb20(
            OFFSET_PTR(UnkStruct_0208eebc, this, 0x592c),
            ((UnkStruct_0208802cC *) *(void **) ((u8 *) data_020f44bc + 0x6f38) + *(s32 *) ((u8 *) this + 0x14))
                ->mUnk_1c);
        mUnk_59b0 = 2;
        mUnk_599c = -1;
    } else if (a == 15) {
        func_0208ee58(OFFSET_PTR(UnkStruct_0208eebc, this, 0x592c), a, 128, 96, 30, 0);
        mUnk_59b0 = 0;
        mUnk_599c = -1;
    } else {
        func_0208ee58(OFFSET_PTR(UnkStruct_0208eebc, this, 0x592c), a, 128, 96, 0, 0);
        mUnk_59b0 = 0;
        mUnk_599c = -1;
    }
}

MenuMiniMapNormal::MenuMiniMapNormal(s32 *a) : MenuMiniMapBase(a), mUnk_59b4(0), mUnk_59b8(0), mUnk_59bc(0) {
    mUnk_59a8 = func_0208cb8c(this);
    mUnk_59ac = func_0208cb18(this);
    func_02070798(data_020f4724, 1);
    func_020707e8((Unk020707e8 *) data_020f4724);
}

MenuMiniMapNormal::~MenuMiniMapNormal() {
    func_0208ab90();
}

void MenuMiniMapNormal::func_v26() {
    if (mUnk_59bc != 0) {
        if (func_0202a074(mUnk_59b8) != 0) {
            func_0208ab90();
            mUnk_59bc = 0;
        }
    }
}

void MenuMiniMapNormal::func_v28() {
    u16 *buf;
    s32 v;
    s32 v2;
    UnkStruct_0208802cC *rec;
    u16 *w;
    u16 *x;
    Unk020f4fd0 *g2;
    Unk020f4fd0 *g;
    u32 z;
    u32 q2;
    s32 j;
    u32 n;
    u32 *p;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    Unk02096248B *q;
    const char *u;
    UnkStruct_020e89dc *e1;
    UnkStruct_020e89dc *h1;
    Unk02096248B *q1;
    const char *u1;
    s32 j1;
    u32 n1;
    s32 y;
    FSFile f;
    FSFile f2;

    buf = (u16 *) func_020b20e8(200);
    rec = (UnkStruct_0208802cC *) *(void **) ((u8 *) data_020f44bc + 0x6f38) + *(s32 *) ((u8 *) this + 0x14);
    w = func_02097f74(data_020f474c, 5, rec->mUnk_04);
    p = (u32 *) ((u8 *) this + 0x44);
    func_02096610((Unk02096248 *) &mUnk_2f84, 14, 2, p);
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (j = 0; j < 1; j++) {
            h = &data_020e89dc[j];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        q = new Unk02096248B;
        if (q != 0) {
            u8 d = e->mUnk_0d;
            v = e->mUnk_08;
            u = e->mUnk_04;
            q->mUnk_08 = e->mUnk_0c;
            q->mUnk_09 = d;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            q->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, q->mUnk_00, 0);
            DC_FlushRange(q->mUnk_00, n);
            func_020b45b8(&f, (const char *) v);
            n = func_020b4554(&f);
            q->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, q->mUnk_04, 0);
            DC_FlushRange(q->mUnk_04, n);
            if (func_0208acc4_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = q;
    }
    func_02096468((Unk02096248 *) &mUnk_2f84, g->mUnk_00);
    func_02096608((Unk02096248 *) &mUnk_2f84, 2, 3, 1);
    ((Unk02096248 *) &mUnk_2f84)->mUnk_00 &= ~2;
    func_020965f8((Unk02096248 *) &mUnk_2f84, 2, 0);
    func_020965e8((Unk02096248 *) &mUnk_2f84, 0, 3);
    func_02096524((Unk02096248 *) &mUnk_2f84);
    func_02096594((Unk02096248 *) &mUnk_2f84, w);
    DC_FlushRange(((Unk02096248 *) &mUnk_2f84)->mUnk_04, ((Unk02096248 *) &mUnk_2f84)->mUnk_08);
    z = ((Unk02096248 *) &mUnk_2f84)->mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_57e0)) + 0x180;
    func_020b6674(data_020f5008, 111, (s32) ((Unk02096248 *) &mUnk_2f84)->mUnk_04, q2, z);
    func_02096610((Unk02096248 *) &mUnk_2f84, 14, 2, (u32 *) ((u8 *) ((u32 *) ((u8 *) this + 0x44)) + 0x380));
    func_020965f8((Unk02096248 *) &mUnk_2f84, 0, 0);
    func_020965e8((Unk02096248 *) &mUnk_2f84, 0, 3);
    func_02096524((Unk02096248 *) &mUnk_2f84);
    w = func_02097f74(data_020f474c, 22, 0xd40014);
    func_020965c8((Unk02096248 *) &mUnk_2f84, w);
    func_02090248(
        func_020901d4(func_02090248(func_0208cc18(this, 0, buf), buf, 0xd40015, 0), buf, func_0208cb18(this), 1, 0, 0),
        buf, 0xd40016, 1);
    ((Unk02096248 *) &mUnk_2f84)->mUnk_0b = 80;
    func_020965c8((Unk02096248 *) &mUnk_2f84, buf);
    DC_FlushRange(((Unk02096248 *) &mUnk_2f84)->mUnk_04, ((Unk02096248 *) &mUnk_2f84)->mUnk_08);
    z = ((Unk02096248 *) &mUnk_2f84)->mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_57e0)) + 0x500;
    func_020b6674(data_020f5008, 111, (s32) ((Unk02096248 *) &mUnk_2f84)->mUnk_04, q2, z);
    p = (u32 *) ((u8 *) this + 0x44);
    func_02096610((Unk02096248 *) &mUnk_2f84, 28, 4, (u32 *) ((u8 *) p + 0x700));
    g2 = data_020f4fd0;
    if (g2->mUnk_00 == 0) {
        e1 = data_020e89dc;
        for (j1 = 0; j1 < 1; j1++) {
            h1 = &data_020e89dc[j1];
            if (h1->mUnk_00 == 0) {
                e1 = h1;
                break;
            }
        }
        q1 = new Unk02096248B;
        if (q1 != 0) {
            u8 d = e1->mUnk_0d;
            v2 = e1->mUnk_08;
            u1 = e1->mUnk_04;
            q1->mUnk_08 = e1->mUnk_0c;
            q1->mUnk_09 = d;
            func_020b46d8(&f2, u1);
            n1 = func_020b4554(&f2);
            q1->mUnk_00 = (u8 *) func_020b20e8(n1);
            func_020b44a0(&f2, q1->mUnk_00, 0);
            DC_FlushRange(q1->mUnk_00, n1);
            func_020b45b8(&f2, (const char *) v2);
            n1 = func_020b4554(&f2);
            q1->mUnk_04 = (u8 *) func_020b20e8(n1);
            func_020b44a0(&f2, q1->mUnk_04, 0);
            DC_FlushRange(q1->mUnk_04, n1);
            if (func_0208acc4_inline(&f2) != 0) {
                FS_CloseFile(&f2);
            }
        }
        g2->mUnk_00 = q1;
    }
    func_02096468((Unk02096248 *) &mUnk_2f84, g2->mUnk_00);
    y = *OFFSET_PTR(u16, rec, 6);
    if ((y & 0xffff) == 13 && func_0201c21c(data_020f18b8, 0x100001) == 1) {
        y = 14;
    }
    x = func_02097f74(data_020f474c, 6, y);
    func_020965f8((Unk02096248 *) &mUnk_2f84, 2, 0);
    func_020965e8((Unk02096248 *) &mUnk_2f84, 0, 3);
    func_02096524((Unk02096248 *) &mUnk_2f84);
    func_020965c8((Unk02096248 *) &mUnk_2f84, x);
    DC_FlushRange(((Unk02096248 *) &mUnk_2f84)->mUnk_04, ((Unk02096248 *) &mUnk_2f84)->mUnk_08);
    z = ((Unk02096248 *) &mUnk_2f84)->mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_57e0)) + 0x880;
    func_020b6674(data_020f5008, 111, (s32) ((Unk02096248 *) &mUnk_2f84)->mUnk_04, q2, z);
    func_020b20b0(buf);
}

s32 MenuMiniMapNormal::func_v29(s32 b) {
    s32 r = 1;
    u16 s;
    u16 t;
    s32 i;
    s32 a0;
    s32 a1;
    u16 *buf;
    u16 *w;
    u16 *x;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    Unk02096248B *q;
    const char *u;
    s32 v;
    u32 n;
    u32 k;
    u32 z;
    u32 q2;
    s32 j;
    s32 p;
    s32 m;
    FSFile f;

    a0 = mUnk_59a8;
    a1 = mUnk_59ac;
    s = 71;
    t = 0;
    mUnk_59a8 = func_0208cb8c(this);
    mUnk_59ac = func_0208cb18(this);
    if (mUnk_59ac != a1) {
        func_0208abc8(mUnk_59ac - 1);
    }
    if (mUnk_59a8 == a0 && mUnk_59ac == a1 && b == 0) {
        return 0;
    }
    func_0208c9d4(this, 0);
    if (func_0201795c(data_020f18ac->mUnk_60dc) != 0) {
        a1 = *OFFSET_PTR(s32, OFFSET_PTR(u8, data_020f18ac, mUnk_0040 * 0x68), 0x6134);
    } else {
        a1 = 0;
    }
    if (a1 == func_020194f4(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]])) {
        func_0208c9d4(this, 1);
    }
    for (i = 0; i < mUnk_59ac; i++) {
        k = t << 5;
        k &= ~3;
        func_02096610((Unk02096248 *) &mUnk_2f84, 15, 2, (u32 *) ((u8 *) this + 0x1544 + k));
        g = data_020f4fd0;
        if (g->mUnk_00 == 0) {
            e = data_020e89dc;
            for (j = 0; j < 1; j++) {
                h = &data_020e89dc[j];
                if (h->mUnk_00 == 0) {
                    e = h;
                    break;
                }
            }
            q = new Unk02096248B;
            if (q != 0) {
                u8 d = e->mUnk_0d;
                v = e->mUnk_08;
                u = e->mUnk_04;
                q->mUnk_08 = e->mUnk_0c;
                q->mUnk_09 = d;
                func_020b46d8(&f, u);
                n = func_020b4554(&f);
                q->mUnk_00 = (u8 *) func_020b20e8(n);
                func_020b44a0(&f, q->mUnk_00, 0);
                DC_FlushRange(q->mUnk_00, n);
                func_020b45b8(&f, (const char *) v);
                n = func_020b4554(&f);
                q->mUnk_04 = (u8 *) func_020b20e8(n);
                func_020b44a0(&f, q->mUnk_04, 0);
                DC_FlushRange(q->mUnk_04, n);
                if (func_0208acc4_inline(&f) != 0) {
                    FS_CloseFile(&f);
                }
            }
            g->mUnk_00 = q;
        }
        func_02096468((Unk02096248 *) &mUnk_2f84, g->mUnk_00);
        ((Unk02096248 *) &mUnk_2f84)->mUnk_00 &= ~2;
        func_020965f8((Unk02096248 *) &mUnk_2f84, 2, 0);
        func_020965e8((Unk02096248 *) &mUnk_2f84, 0, 3);
        if (i < mUnk_59a8) {
            m = mUnk_0040;
            if (m == func_020179d8(data_020f18ac->mUnk_60dc)) {
                func_0208c9d4(this, 1);
            }
            if (func_0201795c(data_020f18ac->mUnk_60dc) != 0) {
                a1 = *OFFSET_PTR(s32, OFFSET_PTR(u8, data_020f18ac, mUnk_0040 * 0x68), 0x6134);
            } else {
                a1 = 0;
            }
            p = func_0208cc4c(this, data_020f398c->mUnk_00[a1].mUnk_00->mUnk_2c->mUnk_08);
            if (p != ~0) {
                for (j = 0; j < 3; j++) {
                    if (func_0201795c(data_020f18ac->mUnk_60dc) != 0) {
                        a1 = *OFFSET_PTR(s32, OFFSET_PTR(u8, data_020f18ac, mUnk_0040 * 0x68), 0x6134);
                    } else {
                        a1 = 0;
                    }
                    if (j < (s32) func_0202c408(data_020f398c, a1)) {
                        func_0202a148(mUnk_5860[j + i * 3], p);
                        func_02029f5c(mUnk_5860[j + i * 3], 0);
                    } else {
                        func_02029f5c(mUnk_5860[j + i * 3], 1);
                    }
                }
            } else {
                for (j = 0; j < 3; j++) {
                    func_02029f5c(mUnk_5860[j + i * 3], 1);
                }
            }
            if (func_0201795c(data_020f18ac->mUnk_60dc) != 0) {
                a1 = *OFFSET_PTR(s32, OFFSET_PTR(u8, data_020f18ac, mUnk_0040 * 0x68), 0x6134);
            } else {
                a1 = 0;
            }
            w = func_02098000(data_020f474c, data_020f398c->mUnk_00[a1].mUnk_00->mUnk_22, 0);
            func_0208c9d4(this, 1);
        } else {
            for (j = 0; j < 3; j++) {
                func_02029f5c(mUnk_5860[j + i * 3], 1);
            }
            w = data_020e8548;
        }
        if ((i & 1) != 0) {
            func_02096608((Unk02096248 *) &mUnk_2f84, 1, 9, 7);
        } else {
            func_02096608((Unk02096248 *) &mUnk_2f84, 1, 10, 8);
        }
        func_02096524((Unk02096248 *) &mUnk_2f84);
        func_020965c8((Unk02096248 *) &mUnk_2f84, w);
        DC_FlushRange(((Unk02096248 *) &mUnk_2f84)->mUnk_04, ((Unk02096248 *) &mUnk_2f84)->mUnk_08);
        z = ((Unk02096248 *) &mUnk_2f84)->mUnk_08;
        q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5808)) + (s << 5);
        func_020b6674(data_020f5008, 112, (s32) ((Unk02096248 *) &mUnk_2f84)->mUnk_04, q2, z);
        s += 30;
        t += 30;
    }
    return r;
}

enum Unk02089abcA { Unk02089abcA_0 };

static inline s32 func_02089abc_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_02089abc_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void MenuMiniMapNormal::func_0208abc8(s32 a) {
    Unk020b4f84 g;
    FSFile f;
    u8 *p;

    if (mUnk_59b4 == 0) {
        func_020b5124(&g);
        func_020cbe2c(&f);
        func_020b45b8(&f, "menu/icon_radar.dat");
        mUnk_59b4 = func_020b20e8(func_02089abc_inline2(&f, 1));
        func_020b44a0(&f, mUnk_59b4, 0);
        DC_FlushRange(mUnk_59b4, func_020b4554(&f));
        func_020b5148(&g, mUnk_59b4, func_020b4554(&f));
        p = func_020b4fb0(&g, data_020ead1c);
        mUnk_59b8 = new Obj(0x1020);
        func_0202a088(mUnk_59b8, (s32) p, 1, 1);
        func_0202a148(mUnk_59b8, 0);
        func_02029ee4(mUnk_59b8, 1);
        func_02029f5c(mUnk_59b8, 0);
        func_02029f10(mUnk_59b8, 188, a * 16 + 40);
        mUnk_59bc = 1;
        if (func_02089abc_inline(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
}

void MenuMiniMapNormal::func_0208ab90() {
    if (mUnk_59b8 != 0) {
        delete mUnk_59b8;
        mUnk_59b8 = 0;
    }
    if (mUnk_59b4 != 0) {
        func_020b20b0(mUnk_59b4);
        mUnk_59b4 = 0;
    }
}

MenuMiniMapCapture::MenuMiniMapCapture(s32 *a) : MenuMiniMapBase(a) {
    func_02070798(data_020f4724, 1);
    func_020707e8((Unk020707e8 *) data_020f4724);
}

MenuMiniMapCapture::~MenuMiniMapCapture() {}

void MenuMiniMapCapture::func_v26() {}

void MenuMiniMapCapture::func_v27() {}

void MenuMiniMapCapture::func_v28() {
    s32 v;
    s32 v2;
    u16 *w;
    u16 *x;
    Unk020f4fd0 *g2;
    Unk020f4fd0 *g;
    u32 z;
    u32 q2;
    u16 *buf;
    s32 j;
    u32 n;
    u32 *p;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    Unk02096248B *q;
    const char *u;
    UnkStruct_020e89dc *e1;
    UnkStruct_020e89dc *h1;
    Unk02096248B *q1;
    const char *u1;
    s32 j1;
    u32 n1;
    FSFile f;
    FSFile f2;
    u32 *a;
    buf = (u16 *) func_020b20e8(200);
    w = func_02097f74(
        data_020f474c, 5,
        ((UnkStruct_0208802cC *) (*((void **) ((u8 *) data_020f44bc + 0x6f38))) + *((s32 *) ((u8 *) this + 0x14)))
            ->mUnk_04);
    a = (u32 *) ((u8 *) this + 0x44);
    p = a;
    func_02096610((Unk02096248 *) (&mUnk_2f84), 14, 2, p);
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (j = 0; j < 1; j++) {
            h = &data_020e89dc[j];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }

        q = new Unk02096248B;
        if (q != 0) {
            u8 d = e->mUnk_0d;
            v = e->mUnk_08;
            u = e->mUnk_04;
            q->mUnk_08 = e->mUnk_0c;
            q->mUnk_09 = d;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            q->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, q->mUnk_00, 0);
            DC_FlushRange(q->mUnk_00, n);
            func_020b45b8(&f, (const char *) v);
            n = func_020b4554(&f);
            q->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, q->mUnk_04, 0);
            DC_FlushRange(q->mUnk_04, n);
            if (func_02089abc_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = q;
    }
    func_02096468((Unk02096248 *) (&mUnk_2f84), g->mUnk_00);
    func_02096608((Unk02096248 *) (&mUnk_2f84), 2, 3, 1);
    ((Unk02096248 *) (&mUnk_2f84))->mUnk_00 &= ~2;
    func_020965f8((Unk02096248 *) (&mUnk_2f84), 2, 0);
    func_020965e8((Unk02096248 *) (&mUnk_2f84), 0, 3);
    func_02096524((Unk02096248 *) (&mUnk_2f84));
    func_02096594((Unk02096248 *) (&mUnk_2f84), w);
    DC_FlushRange(((Unk02096248 *) (&mUnk_2f84))->mUnk_04, ((Unk02096248 *) (&mUnk_2f84))->mUnk_08);
    z = ((Unk02096248 *) (&mUnk_2f84))->mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_57e0)) + 0x180;
    func_020b6674(data_020f5008, 111, (s32) ((Unk02096248 *) (&mUnk_2f84))->mUnk_04, q2, z);
    func_02090248(func_020901d4(0, buf, data_020f4724->mUnk_2a8, 3, 0, 0), buf, 0xd40016, 1);
    p = (u32 *) ((u8 *) this + 0x44);
    func_02096610((Unk02096248 *) (&mUnk_2f84), 14, 2, (u32 *) ((u8 *) p + 0x380));
    func_020965f8((Unk02096248 *) (&mUnk_2f84), 0, 0);
    func_020965e8((Unk02096248 *) (&mUnk_2f84), 0, 3);
    func_02096524((Unk02096248 *) (&mUnk_2f84));
    w = func_02097f74(data_020f474c, 22, 0xd4008c);
    func_020965c8((Unk02096248 *) (&mUnk_2f84), w);
    ((Unk02096248 *) (&mUnk_2f84))->mUnk_0b = 92;
    func_020965c8((Unk02096248 *) (&mUnk_2f84), buf);
    DC_FlushRange(((Unk02096248 *) (&mUnk_2f84))->mUnk_04, ((Unk02096248 *) (&mUnk_2f84))->mUnk_08);
    z = ((Unk02096248 *) (&mUnk_2f84))->mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_57e0)) + 0x500;
    func_020b6674(data_020f5008, 111, (s32) ((Unk02096248 *) (&mUnk_2f84))->mUnk_04, q2, z);
    x = func_02097f74(data_020f474c, 22, 0xd40017);
    p = (u32 *) ((u8 *) this + 0x44);
    func_02096610((Unk02096248 *) (&mUnk_2f84), 28, 4, (u32 *) ((u8 *) p + 0x700));
    g2 = data_020f4fd0;
    if (g2->mUnk_00 == 0) {
        e1 = data_020e89dc;
        for (j1 = 0; j1 < 1; j1++) {
            h1 = &data_020e89dc[j1];
            if (h1->mUnk_00 == 0) {
                e1 = h1;
                break;
            }
        }

        q1 = new Unk02096248B;
        if (q1 != 0) {
            u8 d = e1->mUnk_0d;
            v2 = e1->mUnk_08;
            u1 = e1->mUnk_04;
            q1->mUnk_08 = e1->mUnk_0c;
            q1->mUnk_09 = d;
            func_020b46d8(&f2, u1);
            n1 = func_020b4554(&f2);
            q1->mUnk_00 = (u8 *) func_020b20e8(n1);
            func_020b44a0(&f2, q1->mUnk_00, 0);
            DC_FlushRange(q1->mUnk_00, n1);
            func_020b45b8(&f2, (const char *) v2);
            n1 = func_020b4554(&f2);
            q1->mUnk_04 = (u8 *) func_020b20e8(n1);
            func_020b44a0(&f2, q1->mUnk_04, 0);
            DC_FlushRange(q1->mUnk_04, n1);
            if (func_02089abc_inline(&f2) != 0) {
                FS_CloseFile(&f2);
            }
        }
        g2->mUnk_00 = q1;
    }
    func_02096468((Unk02096248 *) (&mUnk_2f84), g2->mUnk_00);
    func_020965f8((Unk02096248 *) (&mUnk_2f84), 2, 0);
    func_020965e8((Unk02096248 *) (&mUnk_2f84), 0, 3);
    func_02096524((Unk02096248 *) (&mUnk_2f84));
    func_020965c8((Unk02096248 *) (&mUnk_2f84), x);
    func_020964f8((Unk02096248 *) (&mUnk_2f84));
    func_02090248(func_020901d4(0, buf, data_020f18c8->vfunc_22(0), 6, 0, 0), buf, 0xd40018, 1);
    ((Unk02096248 *) (&mUnk_2f84))->mUnk_0b = 162;
    func_020965c8((Unk02096248 *) (&mUnk_2f84), buf);
    DC_FlushRange(((Unk02096248 *) (&mUnk_2f84))->mUnk_04, ((Unk02096248 *) (&mUnk_2f84))->mUnk_08);
    z = ((Unk02096248 *) (&mUnk_2f84))->mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_57e0)) + 0x880;
    func_020b6674(data_020f5008, 111, (s32) ((Unk02096248 *) (&mUnk_2f84))->mUnk_04, q2, z);
    func_020b20b0(buf);
}

s32 MenuMiniMapCapture::func_v29(s32 b) {
    s32 r = 1;
    u16 s;
    u16 t;
    u32 z;
    u32 q2;
    u16 *w;
    u16 *buf;
    u16 *x;
    s32 i;
    s32 j;
    u32 k;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    Unk02096248B *q;
    const char *u;
    s32 v;
    u32 n;
    FSFile f;

    if (data_020f4724->mUnk_2aa == 0 && b == 0) {
        r = 0;
    } else {
        s = 71;
        t = 0;
        buf = (u16 *) func_020b20e8(200);
        i = 0;
        data_020f4724->mUnk_2aa = i;
        for (i = 0; i < 7; i++) {
            k = t << 5;
            k &= ~3;
            func_02096610((Unk02096248 *) &mUnk_2f84, 15, 2, (u32 *) ((u8 *) this + 0x1544 + k));
            g = data_020f4fd0;
            if (g->mUnk_00 == 0) {
                e = data_020e89dc;
                for (j = 0; j < 1; j++) {
                    h = &data_020e89dc[j];
                    if (h->mUnk_00 == 0) {
                        e = h;
                        break;
                    }
                }
                q = new Unk02096248B;
                if (q != 0) {
                    u8 d = e->mUnk_0d;
                    v = e->mUnk_08;
                    u = e->mUnk_04;
                    q->mUnk_08 = e->mUnk_0c;
                    q->mUnk_09 = d;
                    func_020b46d8(&f, u);
                    n = func_020b4554(&f);
                    q->mUnk_00 = (u8 *) func_020b20e8(n);
                    func_020b44a0(&f, q->mUnk_00, 0);
                    DC_FlushRange(q->mUnk_00, n);
                    func_020b45b8(&f, (const char *) v);
                    n = func_020b4554(&f);
                    q->mUnk_04 = (u8 *) func_020b20e8(n);
                    func_020b44a0(&f, q->mUnk_04, 0);
                    DC_FlushRange(q->mUnk_04, n);
                    if (func_02089abc_inline(&f) != 0) {
                        FS_CloseFile(&f);
                    }
                }
                g->mUnk_00 = q;
            }
            func_02096468((Unk02096248 *) &mUnk_2f84, g->mUnk_00);
            ((Unk02096248 *) &mUnk_2f84)->mUnk_00 &= ~2;
            func_020965f8((Unk02096248 *) &mUnk_2f84, 2, 0);
            func_020965e8((Unk02096248 *) &mUnk_2f84, 0, 3);
            if (data_020f4724->mUnk_270[i] != 0) {
                w = func_02098000(data_020f474c, data_020f4724->mUnk_270[i], 0);
                func_02090108(0, buf, data_020f4724->mUnk_28c[i], 4, 0, 1);
                x = buf;
            } else {
                w = data_020e8548;
                x = w;
            }
            if ((i & 1) != 0) {
                func_02096608((Unk02096248 *) &mUnk_2f84, 1, 9, 7);
            } else {
                func_02096608((Unk02096248 *) &mUnk_2f84, 1, 10, 8);
            }
            func_02096524((Unk02096248 *) &mUnk_2f84);
            func_020965c8((Unk02096248 *) &mUnk_2f84, w);
            ((Unk02096248 *) &mUnk_2f84)->mUnk_0b = 82;
            func_020965c8((Unk02096248 *) &mUnk_2f84, x);
            DC_FlushRange(((Unk02096248 *) &mUnk_2f84)->mUnk_04, ((Unk02096248 *) &mUnk_2f84)->mUnk_08);
            z = ((Unk02096248 *) &mUnk_2f84)->mUnk_08;
            q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5808)) + (s << 5);
            func_020b6674(data_020f5008, 112, (s32) ((Unk02096248 *) &mUnk_2f84)->mUnk_04, q2, z);
            s += 30;
            t += 30;
        }
        func_020b20b0(buf);
    }
    return r;
}

MenuPlayerSub::MenuPlayerSub(s32 *a)
    : MenuBase(a), mUnk_3628(0), mUnk_362c(0), mUnk_3630(0), mUnk_3658(0), mUnk_3680(0), mUnk_3684(0), mUnk_3688(0),
      mUnk_36b4(0), mUnk_36b8(0) {
    s32 i;
    mUnk_4514 = 0;
    mUnk_4515 = 0;
    for (i = 0; i < 10; i++) {
        mUnk_368c[i] = 0;
    }
    func_020b66c8(data_020f5008, 128, 0, 0);
    func_020b66c8(data_020f5008, 129, 0, 0);
}

MenuPlayerSub::~MenuPlayerSub() {
    s32 i;
    Obj *p;
    for (i = 0; i < 10; i++) {
        p = mUnk_368c[i];
        if (p != 0) {
            delete p;
            mUnk_368c[i] = 0;
        }
    }
    p = mUnk_36b4;
    if (p != 0) {
        delete p;
    }
    p = mUnk_36b8;
    if (p != 0) {
        delete p;
    }
    if (mUnk_3680 != 0) {
        func_020b20b0(mUnk_3680);
    }
    if (mUnk_3684 != 0) {
        func_020b20b0(mUnk_3684);
    }
    if (mUnk_3688 != 0) {
        func_020b20b0(mUnk_3688);
    }
    if (mUnk_3628 != 0) {
        func_020b20b0(mUnk_3628);
    }
    if (mUnk_362c != 0) {
        func_020b20b0(mUnk_362c);
    }
}

void func_0208a04c(MenuPlayerSub *a) {
    if (a->mUnk_4514 != 0) {
        if (a->mUnk_4515 == 0) {
            if (func_02019164((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0)) !=
                0) {
                func_02029f5c(a->mUnk_36b8, 0);
                a->mUnk_4515 = 1;
            }
        }
        func_0208e6f4(&a->mUnk_36bc);
    }
}

void func_0208a028(MenuPlayerSub *a) {
    a->mUnk_4514 = 1;
    func_02089e3c(a);
    func_02089abc(a);
    func_020200cc(a, 30);
}

void func_02089e3c(MenuPlayerSub *a) {
    Unk020b4f84 g;
    FSFile f;
    Unk0202ba08B *b;

    func_020b5124(&g);
    func_020cbe2c(&f);
    func_020b45b8(&f, "menubg/player_menu.dat");
    a->mUnk_3628 = func_020b20e8(func_02089abc_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_3628, 0);
    DC_FlushRange(a->mUnk_3628, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_3628, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&g, "player_menuDesc");
    func_0202b6f4((Unk0202b6cc *) &a->mUnk_3630, 0x800);
    func_0202b688((Unk0202ba08 *) &a->mUnk_3630, &a->mUnk_1e28[0]);
    func_0202b5c8((Unk0202ba08 *) &a->mUnk_3630, 5, 0x3800, 0x60, 0x800);
    b->mUnk_04->mUnk_04 = 0x1600;
    func_0202b708((Unk0202ba08 *) &a->mUnk_3630, b, 5, 0, 0);
    if (*(u8 *) (((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 0x56ec) == 1) {
        func_0202b638((Unk0202ba08 *) &a->mUnk_3630, 5, (u8 *) b->mUnk_08->mUnk_00 + 32, 32);
    }
    func_020b45b8(&f, data_020eb2d8);
    a->mUnk_362c = func_020b20e8(func_02089abc_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_362c, 0);
    DC_FlushRange(a->mUnk_362c, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_362c, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&g, data_020eb2f0);
    func_0202b6f4((Unk0202b6cc *) &a->mUnk_3658, 0x400);
    func_0202b688((Unk0202ba08 *) &a->mUnk_3658, &a->mUnk_1e28[0x1000]);
    func_0202b5c8((Unk0202ba08 *) &a->mUnk_3658, 6, 0x1000, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &a->mUnk_3658, b, 6, 0, 0);
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    if (func_02089abc_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_02089abc(MenuPlayerSub *a) {
    Unk020b4f84 g;
    FSFile f;
    u8 *p;
    s32 i;
    u16 n;

    func_020b5124(&g);
    func_020cbe2c(&f);
    func_020b45b8(&f, "menu/icon_rangerrank.dat");
    a->mUnk_3680 = func_020b20e8(func_02089abc_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_3680, 0);
    DC_FlushRange(a->mUnk_3680, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_3680, func_020b4554(&f));
    p = func_020b4fb0(&g, data_020ead1c);
    a->mUnk_368c[0] = new Obj(32);
    func_0202a088(a->mUnk_368c[0], (s32) p, 1, 1);
    func_0202a148(a->mUnk_368c[0], 0);
    func_02029ee4(a->mUnk_368c[0], 1);
    func_02029f5c(a->mUnk_368c[0], 1);
    func_02029f10(a->mUnk_368c[0], 15, 173);
    for (i = 1; i < 10; i++) {
        a->mUnk_368c[i] = new Obj(*a->mUnk_368c[0]);
        func_0202a148(a->mUnk_368c[i], i);
        if ((i & 1) == 0) {
            func_02029f10(a->mUnk_368c[i], i * 25 + 15, 173);
        } else {
            func_02029f10(a->mUnk_368c[i], i * 25 + 15, 180);
        }
    }
    Unk02089abcA g2 = (Unk02089abcA) * (u16 *) (((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 0x60c4);
    n = (u16) g2;
    for (i = 0; i < n; i++) {
        func_02029f5c(a->mUnk_368c[i], 0);
    }
    if (*(u8 *) (((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 0x56ec) == 0) {
        func_020b45b8(&f, "menu/icon_hero.dat");
    } else {
        func_020b45b8(&f, "menu/icon_heroine.dat");
    }
    a->mUnk_3684 = func_020b20e8(func_02089abc_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_3684, 0);
    DC_FlushRange(a->mUnk_3684, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_3684, func_020b4554(&f));
    p = func_020b4fb0(&g, data_020ead1c);
    a->mUnk_36b4 = new Obj(32);
    func_0202a088(a->mUnk_36b4, (s32) p, 1, 1);
    func_02029ee4(a->mUnk_36b4, 0);
    func_02029f5c(a->mUnk_36b4, 0);
    if (*(u8 *) (((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 0x56ec) == 0) {
        func_02029f10(a->mUnk_36b4, 188, 52);
    } else {
        func_02029f10(a->mUnk_36b4, 185, 52);
    }
    func_02029f1c(a->mUnk_36b4, 1);
    if (*(u8 *) (((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 0x56ec) == 0) {
        func_020b45b8(&f, "menu/icon_complete.dat");
    } else {
        func_020b45b8(&f, "menu/icon_complete2.dat");
    }
    a->mUnk_3688 = func_020b20e8(func_02089abc_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_3688, 0);
    DC_FlushRange(a->mUnk_3688, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_3688, func_020b4554(&f));
    p = func_020b4fb0(&g, data_020ead1c);
    a->mUnk_36b8 = new Obj(32);
    func_0202a088(a->mUnk_36b8, (s32) p, 2, 1);
    func_02029ee4(a->mUnk_36b8, 1);
    func_02029f10(a->mUnk_36b8, 234, 46);
    func_02029f1c(a->mUnk_36b8, 1);
    if (func_02019164((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0)) != 0) {
        func_02029f5c(a->mUnk_36b8, 0);
        a->mUnk_4515 = 1;
    } else {
        func_02029f5c(a->mUnk_36b8, 1);
        a->mUnk_4515 = 0;
    }
    if (func_02089abc_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_02089a2c(MenuPlayerSub *a, s32 b, s32 c, u16 d) {
    if (((MenuMiniMapBase *) a)->func_v6() == 3 || ((MenuMiniMapBase *) a)->func_v6() == 4) {
        func_0208e818(&a->mUnk_36bc, (s32) data_020ea990[25].mUnk_00);
    } else {
        func_0208e818(&a->mUnk_36bc, (s32) data_020ea990[4].mUnk_00);
    }
    func_02029f10(&a->mUnk_36bc.mUnk_0e00, b, c);
    func_0208e6e0(&a->mUnk_36bc, 25, 19);
    func_02029f5c(&a->mUnk_36bc.mUnk_0e00, 0);
    a->mUnk_36bc.mUnk_0e4c = 3;
    a->mUnk_36bc.mUnk_0e50 = d;
    a->mUnk_36bc.mUnk_0e52 = 0;
}

void func_02089a0c(MenuPlayerSub *a) {
    a->mUnk_36bc.mUnk_0e4c = 4;
    a->mUnk_36bc.mUnk_0e50 = 8;
    a->mUnk_36bc.mUnk_0e52 = 0;
}

void func_020899f4(MenuPlayerSub *a) {
    if (a->mUnk_4514 != 0) {
        func_020893d8(a);
    }
}

static inline s32 func_020893d8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_020893d8(MenuPlayerSub *a) {
    u16 *r6 = (u16 *) func_020b20e8(200);
    u32 d = data_020f18ac->mUnk_0010;
    u32 q = d / 10000;
    u32 m = d % 10000;
    u32 r4;
    u32 q2;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    FSFile f;
    u32 n;
    u32 l;
    s32 s;
    const char *u;
    u16 *t;
    u32 k;
    u32 z;
    u32 *p;
    func_02096610((Unk02096248 *) &a->mUnk_1e04, 24, 2, a->mUnk_0044);
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 b = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = b;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_020893d8_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    func_02096468((Unk02096248 *) &a->mUnk_1e04, g->mUnk_00);
    func_02096608((Unk02096248 *) &a->mUnk_1e04, 1, 3, 2);
    a->mUnk_1e04.mUnk_00 &= ~2;
    func_020965f8((Unk02096248 *) &a->mUnk_1e04, 30, 0);
    func_020965e8((Unk02096248 *) &a->mUnk_1e04, 0, 3);
    func_02096524((Unk02096248 *) &a->mUnk_1e04);
    t = func_02097f74(data_020f474c, 22, 0xd4001d);
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, t);
    func_020901d4(func_02090248(func_020901d4(0, r6, q, 4, 1, 0), r6, 0xd4001e, 0), r6, m, 4, 1, 1);
    a->mUnk_1e04.mUnk_0b = 100;
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, r6);
    DC_FlushRange(a->mUnk_1e04.mUnk_04, a->mUnk_1e04.mUnk_08);
    z = a->mUnk_1e04.mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_3630)) + 0x1600;
    func_020b6674(data_020f5008, 0x70, (s32) a->mUnk_1e04.mUnk_04, q2, z);
    u32 *p1 = a->mUnk_0044;
    func_02096610((Unk02096248 *) &a->mUnk_1e04, 19, 2, p1 + 0x180);
    a->mUnk_1e04.mUnk_00 &= ~2;
    func_020965f8((Unk02096248 *) &a->mUnk_1e04, 8, 0);
    func_02096524((Unk02096248 *) &a->mUnk_1e04);
    t = func_02097f74(data_020f474c, 22, 0xd40023);
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, t);
    func_0209026c(0, r6, (u16 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 1, 1);
    a->mUnk_1e04.mUnk_0b = 100;
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, r6);
    DC_FlushRange(a->mUnk_1e04.mUnk_04, a->mUnk_1e04.mUnk_08);
    z = a->mUnk_1e04.mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_3630)) + 0x1c00;
    func_020b6674(data_020f5008, 0x70, (s32) a->mUnk_1e04.mUnk_04, q2, z);
    p = a->mUnk_0044;
    func_02096610((Unk02096248 *) &a->mUnk_1e04, 19, 2, p + 0x2b0);
    a->mUnk_1e04.mUnk_00 &= ~2;
    func_02096524((Unk02096248 *) &a->mUnk_1e04);
    t = func_02097f74(data_020f474c, 22, 0xd4001f);
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, t);
    a->mUnk_1e04.mUnk_0b = 100;
    if (func_02018fcc((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0)) ==
        0x1000) {
        t = func_02097f74(data_020f474c, 22, 0xd40020);
        func_020965c8((Unk02096248 *) &a->mUnk_1e04, t);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40021);
        func_020965c8((Unk02096248 *) &a->mUnk_1e04, t);
    }
    DC_FlushRange(a->mUnk_1e04.mUnk_04, a->mUnk_1e04.mUnk_08);
    z = a->mUnk_1e04.mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_3630)) + 0x20c0;
    func_020b6674(data_020f5008, 0x70, (s32) a->mUnk_1e04.mUnk_04, q2, z);
    p = a->mUnk_0044;
    func_02096610((Unk02096248 *) &a->mUnk_1e04, 19, 2, p + 0x3e0);
    func_02096524((Unk02096248 *) &a->mUnk_1e04);
    t = func_02097f74(data_020f474c, 22, 0xd40024);
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, t);
    func_020900d4(0, r6, *(u16 *) (((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 0x60c6), 1);
    a->mUnk_1e04.mUnk_0b = 100;
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, r6);
    DC_FlushRange(a->mUnk_1e04.mUnk_04, a->mUnk_1e04.mUnk_08);
    z = a->mUnk_1e04.mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_3630)) + 0x2580;
    func_020b6674(data_020f5008, 0x70, (s32) a->mUnk_1e04.mUnk_04, q2, z);
    k = func_02019754((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0));
    r4 = ((Unk020893d8B *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0))->mUnk_9d4;
    l = func_0201979c((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0));
    if (l != 0) {
        if (r4 >= k) {
            r4 -= k;
        } else {
            r4 = 0;
        }
        if (l >= k) {
            l -= k;
        } else {
            l = 0;
        }
        if (r4 > 99999999) {
            r4 = 99999999;
        }
        if (l > 99999) {
            l = 99999;
        }
    } else {
        r4 = 0;
    }
    p = a->mUnk_0044;
    func_02096610((Unk02096248 *) &a->mUnk_1e04, 19, 2, p + 0x510);
    if ((s32) * (u16 *) (((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 0x60c6) < 20) {
        func_020901d4(func_02090248(func_020901d4(0, r6, r4, 8, 0, 0), r6, 0xd40025, 0), r6, l, 5, 0, 1);
        t = r6;
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40001);
    }
    func_02096524((Unk02096248 *) &a->mUnk_1e04);
    a->mUnk_1e04.mUnk_0b = 60;
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, t);
    DC_FlushRange(a->mUnk_1e04.mUnk_04, a->mUnk_1e04.mUnk_08);
    z = a->mUnk_1e04.mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_3630)) + 0x2a40;
    func_020b6674(data_020f5008, 0x70, (s32) a->mUnk_1e04.mUnk_04, q2, z);
    p = a->mUnk_0044;
    func_02096610((Unk02096248 *) &a->mUnk_1e04, 19, 2, p + 0x640);
    func_02096524((Unk02096248 *) &a->mUnk_1e04);
    t = func_02097f74(data_020f474c, 22, 0xd40026);
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, t);
    func_020901d4(0, r6, *(u16 *) (((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 0x60d2), 3, 0, 1);
    a->mUnk_1e04.mUnk_0b = 100;
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, r6);
    DC_FlushRange(a->mUnk_1e04.mUnk_04, a->mUnk_1e04.mUnk_08);
    z = a->mUnk_1e04.mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_3630)) + 0x2f00;
    func_020b6674(data_020f5008, 0x70, (s32) a->mUnk_1e04.mUnk_04, q2, z);
    func_020b20b0(r6);
}

static inline u32 func_02089290_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_02089290_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

MenuPlayer::MenuPlayer(s32 *a)
    : MenuPlayerSub(a), mUnk_4d18(0), mUnk_4d1c(0), mUnk_4d44(0), mUnk_4d48(0), mUnk_4d4c(0, 9) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    mUnk_4dbc = 0;
    mUnk_4dbd = 0;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020eb550);
    mUnk_4d18 = func_020b20e8(func_02089290_inline(&d, 1));
    func_020b44a0(&d, mUnk_4d18, 0);
    DC_FlushRange(mUnk_4d18, func_020b4554(&d));
    func_020b5148(&c, mUnk_4d18, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb568);
    func_0202b6f4((Unk0202ba08 *) &mUnk_4d1c, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_4d1c, OFFSET_PTR(u8, this, 0x4516));
    func_0202b5c8((Unk0202ba08 *) &mUnk_4d1c, 1, 0x2c00, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_4d1c, e, 1, 0, 0);
    func_0208a028(this);
    func_02089a2c(this, mUnk_0014.mUnk_08, mUnk_0014.mUnk_0a, 8);
    func_02088a1c(this);
    if (func_02089290_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

MenuPlayer::~MenuPlayer() {
    if (mUnk_4d18 != 0) {
        func_020b20b0(mUnk_4d18);
    }
    if (mUnk_4d44 != 0) {
        delete mUnk_4d44;
    }
    if (func_02098a3c(data_020f4754, mUnk_4d48) != 0) {
        MessageWindow *p = mUnk_4d48;
        if (p != 0) {
            p->MessageWindow::~MessageWindow();
            ::operator delete(p);
        }
    }
}

s32 MenuPlayer::func_02088c34() {
    if (mUnk_4dbc == 0) {
        func_020899f4(this);
        func_0208cc78((MenuClearChecker *) this, 10);
        mUnk_4dbc = 3;
    } else {
        func_0208a04c(this);
        func_0208ea0c((UnkStruct_0208eebc *) &mUnk_4d4c);
        switch (mUnk_4dbc) {
            case 3:
                if (func_02020278(this) != 0) {
                    if (func_0202025c(this) != 0) {
                        if (func_0208e8bc((UnkStruct_0208eebc *) &mUnk_4d4c) != 0) {
                            mUnk_4dbc = 4;
                            mUnk_4dbd = 0;
                        }
                    }
                }
                break;
            case 4:
                if (mUnk_0014.mUnk_22 != 0) {
                    mUnk_4dbd = 6;
                    mUnk_0014.mUnk_22 = 0;
                } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
                    mUnk_4dbd = func_0208ea70((UnkStruct_0208eebc *) &mUnk_4d4c, data_020f1878->mUnk_1c.mUnk_02,
                                              data_020f1878->mUnk_1c.mUnk_04);
                } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0 ||
                           (func_02001af4(&data_020f1878->mUnk_1c) & 8) != 0) {
                    mUnk_4dbd = 6;
                }
                if (mUnk_4dbd != 0) {
                    func_0208eac8((UnkStruct_0208eebc *) &mUnk_4d4c, (signed char) mUnk_4dbd);
                    switch (mUnk_4dbd) {
                        case 5:
                            mUnk_0004.func_v2(31);
                            func_0208e938((UnkStruct_0208eebc *) &mUnk_4d4c, (signed char) mUnk_4dbd, 6, 6, 2, 10, 5);
                            mUnk_4dbc = 6;
                            break;
                        case 2:
                        case 4:
                        case 8:
                        case 9:
                        case 20:
                            mUnk_0004.func_v2(31);
                            func_02089a0c(this);
                            mUnk_0014.mUnk_08 = 24;
                            mUnk_0014.mUnk_0a = -32;
                            func_0208e938((UnkStruct_0208eebc *) &mUnk_4d4c, (signed char) mUnk_4dbd, 7, 6, 2, 10, 5);
                            mUnk_4dbc = 5;
                            break;
                        case 1:
                        case 7:
                            mUnk_0004.func_v2(31);
                            func_02089a0c(this);
                            mUnk_0014.mUnk_08 = 24;
                            mUnk_0014.mUnk_0a = -32;
                            func_0208e938((UnkStruct_0208eebc *) &mUnk_4d4c, (signed char) mUnk_4dbd, 6, 6, 2, 10, 5);
                            mUnk_4dbc = 5;
                            break;
                        case 6:
                            if ((data_020f18c8)->vfunc_35(0) != 0) {
                                mUnk_0004.func_v2(30);
                                func_0208cca4(this, 0, 1, 10, 0);
                                func_02089a0c(this);
                                func_0208e938((UnkStruct_0208eebc *) &mUnk_4d4c, (signed char) mUnk_4dbd, 6, 6, 2, 10,
                                              5);
                            }
                            mUnk_4dbc = 6;
                            break;
                    }
                }
                break;
            case 5:
                if (func_0208e910((UnkStruct_0208eebc *) &mUnk_4d4c) == 0) {
                    switch (mUnk_4dbd) {
                        case 1:
                        case 7:
                            func_0208cca4(this, 0, 1, 10, 0);
                            break;
                        case 20:
                        case 2:
                        case 8:
                            func_0208cca4(this, 1, 1, 10, 0);
                            break;
                        case 4:
                        case 9:
                            func_0208cca4(this, 1, 0, 10, 0);
                            break;
                    }
                    mUnk_4dbc = 6;
                }
                break;
            case 6:
                if (func_v5() != 0) {
                    switch (mUnk_4dbd) {
                        case 1:
                            return 5;
                        case 2:
                            return 10;
                        case 20:
                            return 13;
                        case 4:
                            return 21;
                        case 8:
                            return 29;
                        case 7:
                            return 7;
                        case 9:
                            return 27;
                        case 6:
                            return 2;
                        case 5:
                            mUnk_4dbc = 7;
                            mUnk_4d48 = func_0209ac38(6, 0x12e002c, 0, 0, 0, 0);
                            break;
                    }
                }
                break;
            case 7:
                if (func_0209ac08(6) == 0) {
                    mUnk_4dbc = 8;
                    func_0208ee58((UnkStruct_0208eebc *) &mUnk_4d4c, 15, mUnk_0014.mUnk_04, mUnk_0014.mUnk_06, 30, 0);
                }
                break;
            case 8: {
                s32 r5 = func_02088990(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                if (r5 == 0) {
                    if (func_0208e8bc((UnkStruct_0208eebc *) &mUnk_4d4c) != 0) {
                        if (mUnk_4d4c.mUnk_6c == 0) {
                            if ((func_02001af4(&data_020f1878->mUnk_1c) & 8) != 0) {
                                mUnk_0014.mUnk_22 = 1;
                                r5 = 15;
                            }
                        }
                    }
                }
                switch (r5) {
                    case 14:
                        mUnk_0004.func_v2(36);
                        func_0208e938((UnkStruct_0208eebc *) &mUnk_4d4c, (signed char) (u8) r5, 6, 6, 2, 10, 5);
                        mUnk_4dbc = 9;
                        func_0209abe0(6);
                        break;
                    case 15:
                        mUnk_0004.func_v2(37);
                        func_0208e938((UnkStruct_0208eebc *) &mUnk_4d4c, (signed char) (u8) r5, 6, 6, 2, 10, 5);
                        mUnk_4dbc = 11;
                        func_0209abe0(6);
                        break;
                }
                break;
            }
            case 9:
                if (func_02098a3c(data_020f4754, mUnk_4d48) != 0) {
                    delete mUnk_4d48;
                }
                if (func_0208e8e8((UnkStruct_0208eebc *) &mUnk_4d4c) == 0) {
                    mUnk_4d44 = new UnkStruct_02097b48(1);
                    mUnk_4dbc = 10;
                }
                break;
            case 10:
                if (func_02097b48(mUnk_4d44) == 1) {
                    if (mUnk_4d44 != 0) {
                        delete mUnk_4d44;
                        mUnk_4d44 = 0;
                    }
                    mUnk_4dbc = 12;
                }
                break;
            case 11:
                if (func_0208e8e8((UnkStruct_0208eebc *) &mUnk_4d4c) == 0) {
                    if (func_02098a3c(data_020f4754, mUnk_4d48) != 0) {
                        delete mUnk_4d48;
                    }
                    func_02088a1c(this);
                    mUnk_4dbc = 3;
                }
                break;
            case 12:
                break;
        }
    }
    return 3;
}

static inline u32 func_020883b0_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_020883b0_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void MenuPlayer::func_v4() {
    func_0208cca4(this, 0, 1, 10, 0);
    func_02089a0c(this);
    func_0208e938(&mUnk_4d4c, 0, 6, 6, 2, 10, 5);
}

s32 MenuPlayer::func_v5() {
    if (func_02020278(this) != 0) {
        if (func_0202025c(this) != 0) {
            if (func_0208e8e8(&mUnk_4d4c) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

void func_02088a1c(MenuPlayer *a) {
    Unk020f18ac *g;
    u8 r4 = 0;
    if (a->mUnk_0014.mUnk_21 != 0) {
        r4 = 20;
    }
    if (func_0201c21c(data_020f18b8, 0x10006a) != 2) {
        if (data_020f18c8->vfunc_107() == 0) {
            g = data_020f18ac;
            if (func_02018fcc(g->mUnk_56ec + g->mUnk_56e6[0]) == 0x1000) {
                func_0208ee58(&a->mUnk_4d4c, 1, a->mUnk_0014.mUnk_04, a->mUnk_0014.mUnk_06, 0, r4);
            } else {
                func_0208ee58(&a->mUnk_4d4c, 2, a->mUnk_0014.mUnk_04, a->mUnk_0014.mUnk_06, 0, r4);
            }
        } else {
            g = data_020f18ac;
            if (func_02018fcc(g->mUnk_56ec + g->mUnk_56e6[0]) == 0x1000) {
                func_0208ee58(&a->mUnk_4d4c, 3, a->mUnk_0014.mUnk_04, a->mUnk_0014.mUnk_06, 0, r4);
            } else {
                func_0208ee58(&a->mUnk_4d4c, 4, a->mUnk_0014.mUnk_04, a->mUnk_0014.mUnk_06, 0, r4);
            }
        }
    } else {
        if (data_020f18c8->vfunc_107() == 0) {
            g = data_020f18ac;
            if (func_02018fcc(g->mUnk_56ec + g->mUnk_56e6[0]) == 0x1000) {
                func_0208ee58(&a->mUnk_4d4c, 5, a->mUnk_0014.mUnk_04, a->mUnk_0014.mUnk_06, 0, r4);
            } else {
                func_0208ee58(&a->mUnk_4d4c, 6, a->mUnk_0014.mUnk_04, a->mUnk_0014.mUnk_06, 0, r4);
            }
        } else {
            g = data_020f18ac;
            if (func_02018fcc(g->mUnk_56ec + g->mUnk_56e6[0]) == 0x1000) {
                func_0208ee58(&a->mUnk_4d4c, 7, a->mUnk_0014.mUnk_04, a->mUnk_0014.mUnk_06, 0, r4);
            } else {
                func_0208ee58(&a->mUnk_4d4c, 8, a->mUnk_0014.mUnk_04, a->mUnk_0014.mUnk_06, 0, r4);
            }
        }
    }
}

u8 func_02088990(MenuPlayer *a, s32 b, s32 c) {
    u8 r;
    if (func_0208e8bc(&a->mUnk_4d4c) != 0) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            r = func_0208ea70(&a->mUnk_4d4c, b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1) {
            if (a->mUnk_4d4c.mUnk_6c == 0) {
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 1) != 0) {
                    return 14;
                }
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                    return 15;
                }
            }
        }
    }
    return 0;
}

MenuPlayerNoMenu::MenuPlayerNoMenu(s32 *a) : MenuPlayerSub(a), mUnk_4d18(0), mUnk_4d1c(0), mUnk_4d44(0) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020eb550);
    mUnk_4d18 = func_020b20e8(func_020883b0_inline(&d, 1));
    func_020b44a0(&d, mUnk_4d18, 0);
    DC_FlushRange(mUnk_4d18, func_020b4554(&d));
    func_020b5148(&c, mUnk_4d18, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb568);
    func_0202b6f4((Unk0202ba08 *) &mUnk_4d1c, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_4d1c, OFFSET_PTR(u8, this, 0x4516));
    func_0202b5c8((Unk0202ba08 *) &mUnk_4d1c, 1, 0x2c00, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_4d1c, e, 1, 0, 0);
    func_0208a028(this);
    func_02089a2c(this, mUnk_0014.mUnk_08, mUnk_0014.mUnk_0a, 8);
    if (func_020883b0_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

MenuPlayerNoMenu::~MenuPlayerNoMenu() {
    if (mUnk_4d18 != 0) {
        func_020b20b0(mUnk_4d18);
    }
}

s32 MenuPlayerNoMenu::func_v2() {
    if (mUnk_4d44 == 0) {
        func_020899f4(this);
        func_0208cc78((MenuClearChecker *) this, 10);
        mUnk_4d44 = 1;
    } else {
        func_0208a04c(this);
    }
    return 4;
}

void MenuPlayerNoMenu::func_v4() {
    func_0208cca4(this, 0, 1, 10, 0);
    func_02089a0c(this);
}

s32 MenuPlayerNoMenu::func_v5() {
    if (func_02020278(this) != 0) {
        if (func_0202025c(this) != 0) {
            return 1;
        }
    }
    return 0;
}

MenuNoteBase::MenuNoteBase(s32 *a) : MenuBase(a), mUnk_0404(), mUnk_1c30(0), mUnk_1c58(0) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    u8 *q;
    s32 i;
    mUnk_1ce0[0] = 0;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, "menubg/menu_worldmap2.dat");
    mUnk_1c2c = func_020b20e8(func_020883b0_inline(&d, 1));
    func_020b44a0(&d, mUnk_1c2c, 0);
    DC_FlushRange(mUnk_1c2c, func_020b4554(&d));
    func_020b5148(&c, mUnk_1c2c, func_020b4554(&d));
    mUnk_1c80 = (Unk0202ba08B *) func_020b4fb0(&c, "menu_worldmap2Desc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_1c58, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_1c58, OFFSET_PTR(u8, this, 0x1428));
    func_0202b5c8((Unk0202ba08 *) &mUnk_1c58, 6, 0x4c00, 0x100, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_1c58, mUnk_1c80, 6, 0, 0);
    func_020b45b8(&d, "menubg/menu_worldmap.dat");
    mUnk_1c28 = func_020b20e8(func_020883b0_inline(&d, 1));
    func_020b44a0(&d, mUnk_1c28, 0);
    DC_FlushRange(mUnk_1c28, func_020b4554(&d));
    func_020b5148(&c, mUnk_1c28, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, "menu_worldmapDesc");
    *(u16 *) ((u8 *) e->mUnk_04 + 4) = 0xfa0;
    func_0202b6f4((Unk0202ba08 *) &mUnk_1c30, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_1c30, OFFSET_PTR(u8, this, 0x428));
    func_0202b5c8((Unk0202ba08 *) &mUnk_1c30, 5, 0x1400, 0x40, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_1c30, e, 5, 0, 0);
    func_0208802c();
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    func_020b45b8(&d, "menu/icon_worldmap.dat");
    mUnk_1c84 = func_020b20e8(func_020883b0_inline(&d, 1));
    func_020b44a0(&d, mUnk_1c84, 0);
    DC_FlushRange(mUnk_1c84, func_020b4554(&d));
    func_020b5148(&c, mUnk_1c84, func_020b4554(&d));
    q = func_020b4f84(&c, 0);
    mUnk_1c88[0] = (UnkStruct_0208802cB *) new Obj(0x820);
    func_0202a088((Obj *) mUnk_1c88[0], (s32) q, 5, 1);
    func_02029f10(mUnk_1c88[0], data_020e95ac[0].mUnk_00, data_020e95ac[0].mUnk_02);
    func_0202a148(mUnk_1c88[0], 0);
    func_02029ee4((Obj *) mUnk_1c88[0], 1);
    func_02029f5c((Obj *) mUnk_1c88[0], 1);
    for (i = 1; i < 22; i++) {
        mUnk_1c88[i] = (UnkStruct_0208802cB *) new Obj(*(Obj *) mUnk_1c88[0]);
        if (i == 21) {
            Unk020f18ac *g = data_020f18ac;
            if (g->mUnk_56ec[g->mUnk_56e6[0]].mUnk_000 == 0) {
                func_0202a148(mUnk_1c88[i], 21);
            } else {
                func_0202a148(mUnk_1c88[i], 22);
            }
            s32 k = data_020e9074[data_020f44bc->mUnk_6f38[mUnk_0014.mUnk_00].mUnk_1c];
            func_02029f10(mUnk_1c88[i], data_020e95ac[k].mUnk_00, data_020e95ac[k].mUnk_02);
            func_02029f5c((Obj *) mUnk_1c88[i], 0);
        } else {
            func_0202a148(mUnk_1c88[i], i);
            func_02029f10(mUnk_1c88[i], data_020e95ac[i].mUnk_00, data_020e95ac[i].mUnk_02);
        }
    }
    for (i = 0; i < 29; i++) {
        s32 k = data_020e9074[i];
        if (func_02029e68((Obj *) mUnk_1c88[k]) == 1) {
            if (func_0201a5c8(data_020f18b0, 0x41000000, i) != 0) {
                func_02029f5c((Obj *) mUnk_1c88[k], 0);
            }
        }
    }
    func_020200cc(this, 30);
    func_0208cc78((MenuClearChecker *) this, 10);
    if (func_020883b0_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

MenuNoteBase::~MenuNoteBase() {
    for (s32 i = 0; i < 22; i++) {
        if (mUnk_1c88[i] != 0) {
            delete mUnk_1c88[i];
            mUnk_1c88[i] = 0;
        }
    }
    if (mUnk_1c84 != 0) {
        func_020b20b0(mUnk_1c84);
    }
    if (mUnk_1c28 != 0) {
        func_020b20b0(mUnk_1c28);
    }
    if (mUnk_1c2c != 0) {
        func_020b20b0(mUnk_1c2c);
    }
}

static inline s32 func_0208802c_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void MenuNoteBase::func_0208802c() {
    s32 s;
    UnkStruct_0208802cC *p = (UnkStruct_0208802cC *) *(void **) ((u8 *) data_020f44bc + 0x6f38) + mUnk_0014.mUnk_00;
    FSFile f;
    u32 n;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    func_02096610(&mUnk_0404, 14, 2, mUnk_44);
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_0208802c_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    func_02096468(&mUnk_0404, g->mUnk_00);
    func_02096608(&mUnk_0404, 3, 2, 1);
    mUnk_0404.mUnk_00 &= ~2;
    u16 *t = func_02097f74(data_020f474c, 5, p->mUnk_04);
    func_020965f8(&mUnk_0404, 0, 0);
    func_020965e8(&mUnk_0404, 0, 3);
    func_02096524(&mUnk_0404);
    func_02096594(&mUnk_0404, t);
    DC_FlushRange(mUnk_0404.mUnk_04, mUnk_0404.mUnk_08);
    void *w = mUnk_0404.mUnk_04;
    u16 z = mUnk_0404.mUnk_08;
    func_0202b680((Unk0202b680 *) &mUnk_1c30);
    u32 q = func_0201cf50() + 0xfa0;
    func_020b6674(data_020f5008, 0x70, (s32) w, q, z);
}

static inline u32 func_02087dbc_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

MenuNote::MenuNote(s32 *param_1) : MenuNoteBase(param_1), mUnk_24e4(0), mUnk_2510(0, 3) {
    Unk020b4f84 a;
    FSFile f;
    Unk0202ba08B *b;
    mUnk_40a1 = 0;
    mUnk_40a2 = 0;
    func_020b5124(&a);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020eb550);
    mUnk_24e4 = func_020b20e8(func_02087dbc_inline(&f, 1));
    func_020b44a0(&f, mUnk_24e4, 0);
    DC_FlushRange(mUnk_24e4, func_020b4554(&f));
    func_020b5148(&a, mUnk_24e4, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&a, data_020eb568);
    func_0202b6f4(&mUnk_24e8, 0x400);
    func_0202b688(&mUnk_24e8, &mUnk_1ce0[2]);
    func_0202b5c8(&mUnk_24e8, 1, 0x2c00, 0x20, 0x400);
    func_0202b708(&mUnk_24e8, b, 1, 0, 0);
    if (func_0208802c_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
    func_0208e818(&mUnk_2580, (s32) data_020ea990[1].mUnk_00);
    func_02029f10(&mUnk_2580.mUnk_0e00, 24, -32);
    func_02029f5c(&mUnk_2580.mUnk_0e00, 0);
    mUnk_2580.mUnk_0e4c = 3;
    mUnk_2580.mUnk_0e50 = 8;
    mUnk_2580.mUnk_0e52 = 0;
    func_0208e6e0(&mUnk_2580, 22, 21);
    func_0208ee58(&mUnk_2510, 9, mUnk_0014.mUnk_04, mUnk_0014.mUnk_06, 0, 0);
}

MenuNote::~MenuNote() {
    if (mUnk_24e4 != 0) {
        func_020b20b0(mUnk_24e4);
    }
}

s32 MenuNote::func_02087a7c() {
    s32 r5;
    UnkStruct_0208802cD **r6;
    s16 t;
    func_0208e6f4(&mUnk_2580);
    func_0208ea0c(&mUnk_2510);
    switch (mUnk_40a2) {
        case 0:
            if (func_0202025c(this) != 0) {
                if (func_0208e8bc(&mUnk_2510) != 0) {
                    mUnk_40a2 = 2;
                    mUnk_40a1 = 0;
                }
            }
            break;
        case 2:
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
                mUnk_40a1 = func_0208ea70(&mUnk_2510, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
            } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 8) != 0) {
                mUnk_0014.mUnk_22 = 1;
                mUnk_40a1 = 6;
            } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                mUnk_40a1 = 6;
            }
            if (mUnk_40a1 != 0) {
                r5 = func_0208eac8(&mUnk_2510, (signed char) mUnk_40a1);
                mUnk_40a2 = 3;
                switch (mUnk_40a1) {
                    case 8:
                        mUnk_0004.func_v2(31);
                        func_0208cca4(this, 1, 1, 10, 0);
                        r6 = &mUnk_2510.mUnk_48[r5];
                        if (*r6 != 0) {
                            r5 = (s16) func_02029eec((Obj *) &(*r6)->mUnk_0c24);
                        } else {
                            r5 = 0;
                        }
                        if (*r6 != 0) {
                            t = (s16) func_02029ef4(&(*r6)->mUnk_0c24);
                        } else {
                            t = 0;
                        }
                        mUnk_0014.mUnk_08 = t;
                        mUnk_0014.mUnk_0a = r5;
                        func_0208e938(&mUnk_2510, (signed char) mUnk_40a1, 6, 6, 2, 10, 5);
                        break;
                    case 7:
                        func_0208cca4(this, 0, 1, 10, 0);
                    case 9:
                        mUnk_0004.func_v2(31);
                        r6 = &mUnk_2510.mUnk_48[r5];
                        if (*r6 != 0) {
                            r5 = (s16) func_02029eec((Obj *) &(*r6)->mUnk_0c24);
                        } else {
                            r5 = 0;
                        }
                        if (*r6 != 0) {
                            t = (s16) func_02029ef4(&(*r6)->mUnk_0c24);
                        } else {
                            t = 0;
                        }
                        mUnk_0014.mUnk_08 = t;
                        mUnk_0014.mUnk_0a = r5;
                        func_0208e938(&mUnk_2510, (signed char) mUnk_40a1, 7, 6, 2, 10, 5);
                        mUnk_2580.mUnk_0e4c = 4;
                        mUnk_2580.mUnk_0e50 = 8;
                        mUnk_2580.mUnk_0e52 = 0;
                        break;
                    case 6:
                        mUnk_0004.func_v2(30);
                        func_0208cca4(this, 0, 1, 10, 0);
                        mUnk_0014.mUnk_08 = 24;
                        mUnk_0014.mUnk_0a = -32;
                        func_0208e938(&mUnk_2510, (signed char) mUnk_40a1, 6, 6, 2, 10, 5);
                        break;
                }
            }
            break;
        case 3:
            if (func_v5() != 0) {
                switch (mUnk_40a1) {
                    case 7:
                    case 8:
                        return 7;
                    case 9:
                        return 27;
                    case 6:
                        return 3;
                }
            }
            break;
    }
    return 5;
}

void MenuNote::func_02087a68() {
    func_0208cca4(this, 0, 1, 10, 0);
}

s32 MenuNote::func_02087a38() {
    if (func_02020278(this) != 0) {
        if (func_0202025c(this) != 0) {
            if (func_0208e8e8(&mUnk_2510) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

MenuNoteTap::MenuNoteTap(s32 *a) : MenuNoteBase(a), mUnk_24e4(0) {
    func_0208e818(&mUnk_2510, (s32) data_020ea990[1].mUnk_00);
    func_02029f10(&mUnk_2510.mUnk_0e00, 24, -32);
    func_02029f5c(&mUnk_2510.mUnk_0e00, 0);
    mUnk_2510.mUnk_0e4c = 3;
    mUnk_2510.mUnk_0e50 = 8;
    mUnk_2510.mUnk_0e52 = 0;
}

MenuNoteTap::~MenuNoteTap() {
    if (mUnk_24e4 != 0) {
        func_020b20b0(mUnk_24e4);
    }
}

s32 MenuNoteTap::func_020878e0() {
    func_0208e6f4(&mUnk_2510);
    return 6;
}

void MenuNoteTap::func_020878cc() {
    func_0208cca4(this, 0, 1, 10, 0);
}

s32 MenuNoteTap::func_020878ac() {
    if (func_02020278(this) != 0) {
        if (func_0202025c(this) != 0) {
            return 1;
        }
    }
    return 0;
}

static inline s32 func_02086e50_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

MenuMissionQuestBase::MenuMissionQuestBase(const Unk020737c8D &a)
    : MenuBase(a), mUnk_20c4(), mUnk_38e8(0), mUnk_38ec(0), mUnk_38f0(0), mUnk_3918(0), mUnk_3940(), mUnk_4798(0, 4),
      mUnk_4808() {
    s32 i;
    mUnk_54d0 = 0x1000;
    mUnk_54d4 = 0;
    mUnk_54d8 = -1;
    mUnk_54dc = 0;
    mUnk_54dd = 1;
    mUnk_54e0 = 0;
    mUnk_54ec = 0;
    mUnk_54f0 = 0;
    mUnk_54f2 = 0;
    mUnk_54f4 = 0;
    for (i = 0; i < 2; i++) {
        mUnk_54e4[i] = 0;
    }
}

MenuMissionQuestBase::~MenuMissionQuestBase() {
    s32 i;
    func_020b66c8(data_020f5008, 0x81, 0, 0);
    if (mUnk_54ec != 0) {
        delete (UnkStruct_0208802cB *) mUnk_54ec;
    }
    for (i = 0; i < 2; i++) {
        if (mUnk_54e4[i] != 0) {
            delete (UnkStruct_0208802cB *) mUnk_54e4[i];
            mUnk_54e4[i] = 0;
        }
    }
    if (mUnk_54e0 != 0) {
        func_020b20b0(mUnk_54e0);
    }
    if (mUnk_38e8 != 0) {
        func_020b20b0(mUnk_38e8);
    }
    if (mUnk_38ec != 0) {
        func_020b20b0(mUnk_38ec);
    }
}

void MenuMissionQuestBase::func_v2() {
    if (mUnk_54dd != 0) {
        func_v29();
        func_02086bd4();
        mUnk_54dd = 0;
        func_0208cc78((MenuClearChecker *) this, 10);
    }
    func_02086cec();
    func_02086ba4();
    func_0208e6f4(&mUnk_3940);
    func_0208ea0c(&mUnk_4798);
    func_v26();
}

void MenuMissionQuestBase::func_v4() {
    func_0208cca4(this, 0, 1, 10, 0);
}

s32 MenuMissionQuestBase::func_v5() {
    if (func_02020278(this) != 0) {
        if (func_0202025c(this) != 0) {
            if (func_0208e8e8(&mUnk_4798) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

s32 MenuMissionQuestBase::func_v9(s32 a, s32 b) {
    s32 r = func_0208ea70(&mUnk_4798, a, b);
    if (r == 0) {
        r = -1;
    }
    return r;
}

void MenuMissionQuestBase::func_v10() {
    func_0208ee58(&mUnk_4798, 15, 128, 96, 30, 0);
    mUnk_54d8 = -1;
}

void MenuMissionQuestBase::func_020872ec(u16 *a, const u16 *b) {
    s32 i;
    for (i = 0;; i++) {
        a[i] = b[i];
        if (a[i] == 0) {
            break;
        }
    }
}

void MenuMissionQuestBase::func_v29() {
    u16 *a;
    u16 *f;
    u16 *b;
    u16 *c;
    u16 *d;
    u16 *e;
    Unk020f18b4 *w;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *h;
    UnkStruct_020e89dc *j;
    s32 i;
    s32 k;
    s32 m;
    u32 *q;
    Unk02096248B *r;
    FSFile s;
    u32 n;
    s32 l;
    if (mUnk_54d0 == 0x1000) {
        return;
    }
    a = (u16 *) func_020b20e8(200);
    b = (u16 *) func_020b20e8(0x40);
    c = (u16 *) func_020b20e8(0x28);
    d = (u16 *) func_020b20e8(0x28);
    e = (u16 *) func_020b20e8(0x200);
    if (mUnk_54d0 >= 0x1039 && mUnk_54d0 < 0x1040) {
        func_020872ec(b, func_02015408(data_020f18ac, mUnk_54d0));
        func_020872ec(c, func_02097f74(data_020f474c, 5, func_02015348(data_020f18ac, mUnk_54d0)));
        func_020872ec(d, func_02015380(data_020f18ac, mUnk_54d0));
        func_020872ec(e, func_020153c4(data_020f18ac, mUnk_54d0));
        func_02090248(0, a, 0xd40003, 1);
        f = a;
    } else {
        w = data_020f18b4;
        k = mUnk_54d0 - 0x1000;
        if (k < 0) {
            k = 0;
        }
        func_020872ec(b, func_02097f74(data_020f474c, 7, *OFFSET_PTR(u32, OFFSET_PTR(u8, w->mUnk_144, k * 100), 0x50)));
        w = data_020f18b4;
        k = mUnk_54d0 - 0x1000;
        if (k < 0) {
            k = 0;
        }
        func_020872ec(c, func_02097f74(data_020f474c, 5, *OFFSET_PTR(u32, OFFSET_PTR(u8, w->mUnk_144, k * 100), 0x58)));
        w = data_020f18b4;
        i = mUnk_54d0;
        l = i - 0x1000;
        k = l;
        m = k;
        if (k < 0) {
            m = 0;
        }
        if (*OFFSET_PTR(u32, OFFSET_PTR(u8, w->mUnk_144, m * 100), 0x60) != 0) {
            if (k < 0) {
                k = 0;
            }
            func_020872ec(
                d, func_02097f74(data_020f474c, 9, *OFFSET_PTR(u32, OFFSET_PTR(u8, w->mUnk_144, k * 100), 0x60)));
            func_02090248(0, a, 0xd40003, 1);
            f = a;
        } else {
            func_020872ec(d, data_020e8548);
            f = d;
        }
        w = data_020f18b4;
        k = mUnk_54d0 - 0x1000;
        if (k < 0) {
            k = 0;
        }
        func_020872ec(e, func_02097f74(data_020f474c, 8, *OFFSET_PTR(u32, OFFSET_PTR(u8, w->mUnk_144, k * 100), 0x54)));
    }
    func_02096610(&mUnk_20c4, 23, 2, OFFSET_PTR(u32, this, 0x44));
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        h = data_020e89dc;
        for (i = 0; i < 1; i++) {
            j = &data_020e89dc[i];
            if (j->mUnk_00 == 0) {
                h = j;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 t = h->mUnk_0d;
            s32 u = h->mUnk_08;
            const char *v = h->mUnk_04;
            r->mUnk_08 = h->mUnk_0c;
            r->mUnk_09 = t;
            func_020b46d8(&s, v);
            n = func_020b4554(&s);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&s, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&s, (const char *) u);
            n = func_020b4554(&s);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&s, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_02086e50_inline(&s) != 0) {
                FS_CloseFile(&s);
            }
        }
        g->mUnk_00 = r;
    }
    func_02096468(&mUnk_20c4, g->mUnk_00);
    func_02096608(&mUnk_20c4, 2, 3, 0);
    mUnk_20c4.mUnk_00 &= ~2;
    func_020965f8(&mUnk_20c4, 0, 0);
    func_020965e8(&mUnk_20c4, 0, 5);
    func_02096524(&mUnk_20c4);
    func_020965c8(&mUnk_20c4, b);
    DC_FlushRange(mUnk_20c4.mUnk_04, mUnk_20c4.mUnk_08);
    q = mUnk_20c4.mUnk_04;
    func_020c4af4(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_38f0)) + 0x20,
                  mUnk_20c4.mUnk_08);
    func_02096610(&mUnk_20c4, 15, 2, OFFSET_PTR(u32, this, 0x44));
    func_02096608(&mUnk_20c4, 2, 4, 0);
    func_02096524(&mUnk_20c4);
    func_020965c8(&mUnk_20c4, c);
    DC_FlushRange(mUnk_20c4.mUnk_04, mUnk_20c4.mUnk_08);
    q = mUnk_20c4.mUnk_04;
    func_020c4af4(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_38f0)) + 0x5e0,
                  mUnk_20c4.mUnk_08);
    func_02096610(&mUnk_20c4, 15, 2, OFFSET_PTR(u32, this, 0x44));
    func_02096608(&mUnk_20c4, 2, 4, 0);
    func_02096524(&mUnk_20c4);
    func_020965c8(&mUnk_20c4, f);
    mUnk_20c4.mUnk_0b = 40;
    func_020965c8(&mUnk_20c4, d);
    DC_FlushRange(mUnk_20c4.mUnk_04, mUnk_20c4.mUnk_08);
    q = mUnk_20c4.mUnk_04;
    func_020c4af4(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_38f0)) + 0x9a0,
                  mUnk_20c4.mUnk_08);
    func_02096610(&mUnk_20c4, 26, 10, OFFSET_PTR(u32, this, 0x44));
    func_02096608(&mUnk_20c4, 1, 5, 0);
    func_020965e8(&mUnk_20c4, 0, 2);
    func_02096524(&mUnk_20c4);
    func_020965c8(&mUnk_20c4, e);
    DC_FlushRange(mUnk_20c4.mUnk_04, mUnk_20c4.mUnk_08);
    q = mUnk_20c4.mUnk_04;
    func_020c4af4(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_38f0)) + 0xd60,
                  mUnk_20c4.mUnk_08);
    func_020b20b0(b);
    func_020b20b0(c);
    func_020b20b0(d);
    func_020b20b0(e);
    func_020b20b0(a);
}

static inline s32 func_02085d20_inline(FSFile *f, s32 z) {
    return (f->mStat & 0x10) != 0 ? 1 : z;
}

static inline u32 func_02085d20_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_02085f24_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void MenuMissionQuestBase::func_02086cec() {
    switch (mUnk_54f4) {
        case 1:
            mUnk_54f0 = (mUnk_54f0 - 32) & 0x1ff;
            func_020b66c8(data_020f5008, 0x80, mUnk_54f0, mUnk_54f2);
            if (mUnk_54f0 == 0x100) {
                mUnk_54f4 = 3;
                func_v27(1);
                func_v29();
                func_02086bd4();
                mUnk_3940.mUnk_0e4c = 3;
                mUnk_3940.mUnk_0e50 = 8;
                mUnk_3940.mUnk_0e52 = 0;
            }
            break;
        case 2:
            mUnk_54f0 = (mUnk_54f0 + 32) & 0x1ff;
            func_020b66c8(data_020f5008, 0x80, mUnk_54f0, mUnk_54f2);
            if (mUnk_54f0 == 0x100) {
                mUnk_54f4 = 4;
                func_v27(2);
                func_v29();
                func_02086bd4();
                mUnk_3940.mUnk_0e4c = 3;
                mUnk_3940.mUnk_0e50 = 8;
                mUnk_3940.mUnk_0e52 = 0;
            }
            break;
        case 3:
            mUnk_54f0 = (mUnk_54f0 - 32) & 0x1ff;
            func_020b66c8(data_020f5008, 0x80, mUnk_54f0, mUnk_54f2);
            if (mUnk_54f0 == 0) {
                mUnk_54f4 = 0;
                func_02086b78(0);
            }
            break;
        case 4:
            mUnk_54f0 = (mUnk_54f0 + 32) & 0x1ff;
            func_020b66c8(data_020f5008, 0x80, mUnk_54f0, mUnk_54f2);
            if (mUnk_54f0 == 0) {
                mUnk_54f4 = 0;
                func_02086b78(0);
            }
            break;
    }
}

enum Unk02085f24A { Unk02085f24A_0 };

void MenuMissionQuestBase::func_02086bd4() {
    s32 v;
    u16 h;
    if (mUnk_54ec == 0) {
        mUnk_54ec = new SubTextureObj();
    }
    if (mUnk_54ec->mUnk_54 != 0) {
        func_0208ddd4(mUnk_54ec);
    }
    v = mUnk_54d0;
    if (v != 0x1000) {
        if (v >= 0x1039 && v < 0x1040) {
            h = *OFFSET_PTR(u16, OFFSET_PTR(u8, data_020f18ac, (v - 0x1039) * 0x56c), 0x74);
        } else {
            Unk020f18b4 *g = data_020f18b4;
            s32 k = v - 0x1000;
            if (k < 0) {
                k = 0;
            }
            h = *OFFSET_PTR(u16, OFFSET_PTR(u8, g->mUnk_144, k * 100), 0x5c);
        }
        if (h != 0) {
            func_0208dea0(mUnk_54ec, (const char *) *OFFSET_PTR(u32, data_020f1898->mUnk_08, h * 20), data_020ead1c, 1);
            func_02029eb4(mUnk_54ec);
            func_02029f5c(mUnk_54ec, 0);
            func_02029ee4(mUnk_54ec, 1);
        } else {
            func_02029f5c(mUnk_54ec, 1);
        }
    } else {
        func_02029f5c(mUnk_54ec, 1);
    }
}

void MenuMissionQuestBase::func_02086ba4() {
    if (mUnk_54ec != 0) {
        func_02029f10(mUnk_54ec, (0xcb - mUnk_54f0) & 0x1ff, 0x4f);
    }
}

void MenuMissionQuestBase::func_02086b78(s32 a) {
    for (s32 i = 0; i < 2; i++) {
        if (mUnk_54e4[i] != 0) {
            func_02029f5c(mUnk_54e4[i], a);
        }
    }
}

s32 MenuMissionQuestBase::func_02086aec(u16 a, u16 b) {
    Unk02085324C *t = (Unk02085324C *) this;
    if (func_0208e8bc(&t->mUnk_4798) != 0) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            s32 r = func_v9(a, b);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1) {
            if (mUnk_4798.mUnk_6c == 0) {
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 1) != 0) {
                    return 14;
                }
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                    return 15;
                }
            }
        }
    }
    return 0;
}

MenuMission::MenuMission(s32 *param_1) : MenuMissionQuestBase(*(Unk020737c8D *) param_1) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    Unk02085324C *t = (Unk02085324C *) this;
    s32 z;
    mUnk_54f8 = 0;
    mUnk_54fc = 0;
    func_v27(0);
    mUnk_54d4 = func_v28();
    func_020b5124(&c);
    func_020cbe2c(&d);
    if (t->mUnk_38e8 == 0) {
        func_020b45b8(&d, "menubg/menu_mission.dat");
        t->mUnk_38e8 = func_020b20e8(func_02085d20_inline2(&d, 1));
        func_020b44a0(&d, t->mUnk_38e8, 0);
        DC_FlushRange(t->mUnk_38e8, func_020b4554(&d));
        func_020b5148(&c, t->mUnk_38e8, func_020b4554(&d));
        e = (Unk0202ba08B *) func_020b4fb0(&c, "menu_missionDesc");
        func_0202b6f4((Unk0202ba08 *) &t->mUnk_38f0, 0x800);
        func_0202b688((Unk0202ba08 *) &t->mUnk_38f0, &t->mUnk_20e8);
        func_0202b5c8((Unk0202ba08 *) &t->mUnk_38f0, 5, 0x4000, 0x60, 0x800);
        func_0202b708((Unk0202ba08 *) &t->mUnk_38f0, e, 5, 0, 0);
    }
    if (t->mUnk_38ec == 0) {
        func_020b45b8(&d, "menubg/menu_mission_b.dat");
        t->mUnk_38ec = func_020b20e8(func_02085d20_inline2(&d, 1));
        func_020b44a0(&d, t->mUnk_38ec, 0);
        DC_FlushRange(t->mUnk_38ec, func_020b4554(&d));
        func_020b5148(&c, t->mUnk_38ec, func_020b4554(&d));
        e = (Unk0202ba08B *) func_020b4fb0(&c, "menu_mission_bDesc");
        func_0202b6f4((Unk0202ba08 *) &t->mUnk_3918, 0x400);
        func_0202b688((Unk0202ba08 *) &t->mUnk_3918, &t->mUnk_30e8);
        func_0202b5c8((Unk0202ba08 *) &t->mUnk_3918, 6, 0x1000, 0x80, 0x400);
        func_0202b708((Unk0202ba08 *) &t->mUnk_3918, e, 6, 0, 0);
    }
    func_020200cc(this, 22);
    func_0208e818(&t->mUnk_3940, (s32) data_020ea990[7].mUnk_00);
    func_02029f10(&t->mUnk_3940.mUnk_0e00, 24, -32);
    func_02029f5c(&t->mUnk_3940.mUnk_0e00, 0);
    func_0208e6e0(&t->mUnk_3940, 22, 21);
    t->mUnk_3940.mUnk_0e4c = 3;
    t->mUnk_3940.mUnk_0e50 = 8;
    z = 0;
    t->mUnk_3940.mUnk_0e52 = z;
    if (func_02085d20_inline(&d, z)) {
        FS_CloseFile(&d);
    }
}

MenuMission::~MenuMission() {
    MessageWindow *p;
    if (func_02098a3c(data_020f4754, mUnk_54f8) != 0) {
        p = mUnk_54f8;
        if (p != 0) {
            p->MessageWindow::~MessageWindow();
            ::operator delete(p);
        }
    }
}

s32 MenuMission::func_v26() {
    Unk02085324C *t = (Unk02085324C *) this;
    s32 r;
    UnkStruct_0208802cD **q;
    MessageWindow *p;
    switch (mUnk_54fc) {
        case 0:
            if (func_0208e8e8(&t->mUnk_4798) == 0) {
                if (func_02098a3c(data_020f4754, mUnk_54f8) != 0) {
                    p = mUnk_54f8;
                    if (p != 0) {
                        p->MessageWindow::~MessageWindow();
                        ::operator delete(p);
                    }
                }
                func_0208ee58(&t->mUnk_4798, 10, mUnk_0014.mUnk_04, mUnk_0014.mUnk_06, 0, 0);
                if (mUnk_54d0 == 0x1000 || *OFFSET_PTR(s32, data_020f18b8, 0x24) <= 0) {
                    q = &t->mUnk_4798.mUnk_48[func_0208eac8(&t->mUnk_4798, 33)];
                    if (*q != 0) {
                        func_0208f674((Unk0208f674 *) *q, 0);
                    }
                    if (*q != 0) {
                        func_0208f878((Unk0208f878 *) *q, 1);
                    }
                }
            }
            if (func_0202025c(this) != 0) {
                if (func_0208e8bc(&t->mUnk_4798) != 0) {
                    mUnk_54fc = 2;
                }
            }
            break;
        case 2:
            r = -1;
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
                r = func_v9(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
            } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 8) != 0) {
                r = 6;
                mUnk_0014.mUnk_22 = 1;
            } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                r = 6;
            }
            switch (r) {
                case 6:
                    mUnk_54fc = 7;
                    func_0208cca4(this, 0, 1, 10, 0);
                    mUnk_0014.mUnk_08 = 24;
                    mUnk_0014.mUnk_0a = -32;
                    func_0208e938(&t->mUnk_4798, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    mUnk_0004.func_v2(32);
                    break;
                case 33:
                    mUnk_54fc = 3;
                    func_0208e938(&t->mUnk_4798, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    mUnk_0004.func_v2(31);
                    break;
            }
            break;
        case 3:
            if (func_0208e8e8(&t->mUnk_4798) == 0) {
                mUnk_54fc = 4;
                mUnk_54f8 = func_0209ac38(6, 0x12e0008, 0, 0, 0, 0);
            }
            break;
        case 4:
            if (func_0209ac08(6) == 0) {
                func_0208ee58(&t->mUnk_4798, 15, 128, 96, 30, 0);
                mUnk_54fc = 5;
            }
            break;
        case 5:
            r = func_02086aec(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
            switch (r) {
                case 14:
                    mUnk_54fc = 6;
                    mUnk_0004.func_v2(36);
                    func_0208e938(&t->mUnk_4798, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    data_020f18c8->vfunc_110(0);
                    func_0209abe0(6);
                    break;
                case 15:
                    mUnk_54fc = 0;
                    mUnk_0004.func_v2(37);
                    func_0208e938(&t->mUnk_4798, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    func_0209abe0(6);
                    break;
            }
            break;
        case 6:
            if (func_02098a3c(data_020f4754, mUnk_54f8) != 0) {
                p = mUnk_54f8;
                if (p != 0) {
                    p->MessageWindow::~MessageWindow();
                    ::operator delete(p);
                }
            }
            break;
        case 7:
            if (func_v5() != 0) {
                return 3;
            }
            break;
    }
    return 7;
}

void MenuMission::func_v27(s32 a) {
    mUnk_54d0 = func_0201c21c(data_020f18b8, 0x1000d1);
    if (mUnk_54d0 == 0) {
        mUnk_54d0 = 0x1000;
    }
}

s32 MenuMission::func_v28() {
    Unk02085324C *t = (Unk02085324C *) this;
    return func_02018fcc(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]]) != 0x1000;
}

MenuRangerTest::MenuRangerTest(s32 *param_1) : MenuMissionQuestBase(*(Unk020737c8D *) param_1) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    Unk02085324C *t = (Unk02085324C *) this;
    s32 z;
    func_v27(0);
    mUnk_54d4 = func_v28();
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020eb474);
    t->mUnk_38e8 = func_020b20e8(func_02085d20_inline2(&d, 1));
    func_020b44a0(&d, t->mUnk_38e8, 0);
    DC_FlushRange(t->mUnk_38e8, func_020b4554(&d));
    func_020b5148(&c, t->mUnk_38e8, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb490);
    func_0202b6f4((Unk0202ba08 *) &t->mUnk_38f0, 0x800);
    func_0202b688((Unk0202ba08 *) &t->mUnk_38f0, &t->mUnk_20e8);
    func_0202b5c8((Unk0202ba08 *) &t->mUnk_38f0, 5, 0x4000, 0x60, 0x800);
    func_0202b708((Unk0202ba08 *) &t->mUnk_38f0, e, 5, 0, 0);
    func_020b45b8(&d, data_020eb4a4);
    t->mUnk_38ec = func_020b20e8(func_02085d20_inline2(&d, 1));
    func_020b44a0(&d, t->mUnk_38ec, 0);
    DC_FlushRange(t->mUnk_38ec, func_020b4554(&d));
    func_020b5148(&c, t->mUnk_38ec, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb4c4);
    func_0202b6f4((Unk0202ba08 *) &t->mUnk_3918, 0x400);
    func_0202b688((Unk0202ba08 *) &t->mUnk_3918, &t->mUnk_30e8);
    func_0202b5c8((Unk0202ba08 *) &t->mUnk_3918, 6, 0x1000, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &t->mUnk_3918, e, 6, 0, 0);
    func_020200cc(this, 22);
    func_0208e818(&t->mUnk_3940, (s32) data_020ea990[26].mUnk_00);
    func_02029f10(&t->mUnk_3940.mUnk_0e00, 24, -32);
    func_02029f5c(&t->mUnk_3940.mUnk_0e00, 0);
    t->mUnk_3940.mUnk_0e4c = 3;
    t->mUnk_3940.mUnk_0e50 = 30;
    z = 0;
    t->mUnk_3940.mUnk_0e52 = z;
    if (func_02085d20_inline(&d, z)) {
        FS_CloseFile(&d);
    }
}

s32 MenuRangerTest::func_v26() {
    s32 r;
    if (mUnk_54dc == 0) {
        if (func_0202025c(this) != 0) {
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
                r = func_v9(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                switch (r) {
                    case 14:
                        mUnk_54d8 = 0;
                        mUnk_0004.func_v2(36);
                        func_0208e938(OFFSET_PTR(UnkStruct_0208eebc, this, 0x4798), (signed char) (u8) r, 6, 6, 2, 10,
                                      5);
                        break;
                    case 15:
                        mUnk_54d8 = 1;
                        mUnk_0004.func_v2(37);
                        func_0208e938(OFFSET_PTR(UnkStruct_0208eebc, this, 0x4798), (signed char) (u8) r, 6, 6, 2, 10,
                                      5);
                        break;
                }
            }
        }
    }
    return 22;
}

void MenuRangerTest::func_v27(s32 a) {
    mUnk_54d0 = 0x1000;
}

s32 MenuRangerTest::func_v28() {
    return 1;
}

void MenuRangerTest::func_v29() {
    Unk02085324C *t = (Unk02085324C *) this;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    FSFile f;
    u32 n;
    u16 *p;
    func_02096610(&t->mUnk_20c4, 23, 2, OFFSET_PTR(u32, this, 0x44));
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s32 s = e->mUnk_08;
            const char *u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_02085f24_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    func_02096468(&t->mUnk_20c4, g->mUnk_00);
    func_02096608(&t->mUnk_20c4, 1, 3, 2);
    t->mUnk_20c4.mUnk_00 &= ~2;
    Unk02085f24A i12 = (Unk02085f24A) *OFFSET_PTR(u8, this, 0x30);
    p = func_02097f74(data_020f474c, 12, data_020f4fbc->mUnk_0c[i12].mUnk_18 != 0);
    func_020965f8(&t->mUnk_20c4, 0, 0);
    func_020965e8(&t->mUnk_20c4, 0, 3);
    func_02096524(&t->mUnk_20c4);
    func_020965c8(&t->mUnk_20c4, p);
    DC_FlushRange(t->mUnk_20c4.mUnk_04, t->mUnk_20c4.mUnk_08);
    Unk02085f24A l1 = (Unk02085f24A) t->mUnk_20c4.mUnk_08;
    func_020c4af4(t->mUnk_20c4.mUnk_04, 0x20, l1);
    func_02096610(&t->mUnk_20c4, 15, 2, OFFSET_PTR(u32, this, 0x44));
    Unk02085f24A i13 = (Unk02085f24A) *OFFSET_PTR(u8, this, 0x30);
    p = func_02097f74(data_020f474c, 13, data_020f4fbc->mUnk_0c[i13].mUnk_1c != 0);
    func_02096524(&t->mUnk_20c4);
    func_020965c8(&t->mUnk_20c4, p);
    DC_FlushRange(t->mUnk_20c4.mUnk_04, t->mUnk_20c4.mUnk_08);
    Unk02085f24A l2 = (Unk02085f24A) t->mUnk_20c4.mUnk_08;
    func_020c4af4(t->mUnk_20c4.mUnk_04, 0x5e0, l2);
    func_02096610(&t->mUnk_20c4, 15, 2, OFFSET_PTR(u32, this, 0x44));
    Unk02085f24A i14 = (Unk02085f24A) *OFFSET_PTR(u8, this, 0x30);
    p = func_02097f74(data_020f474c, 14, data_020f4fbc->mUnk_0c[i14].mUnk_20 != 0);
    func_02096524(&t->mUnk_20c4);
    func_020965c8(&t->mUnk_20c4, p);
    DC_FlushRange(t->mUnk_20c4.mUnk_04, t->mUnk_20c4.mUnk_08);
    func_020c4af4(t->mUnk_20c4.mUnk_04, 0x9a0, t->mUnk_20c4.mUnk_08);
    func_02096610(&t->mUnk_20c4, 26, 10, OFFSET_PTR(u32, this, 0x44));
    Unk02085f24A i15 = (Unk02085f24A) *OFFSET_PTR(u8, this, 0x30);
    p = func_02097f74(data_020f474c, 15, data_020f4fbc->mUnk_0c[i15].mUnk_24 != 0);
    func_02096524(&t->mUnk_20c4);
    func_020965c8(&t->mUnk_20c4, p);
    DC_FlushRange(t->mUnk_20c4.mUnk_04, t->mUnk_20c4.mUnk_08);
    func_020c4af4(t->mUnk_20c4.mUnk_04, 0xd60, t->mUnk_20c4.mUnk_08);
}

MenuCaptureCompe::MenuCaptureCompe(s32 *param_1) : MenuMissionQuestBase(*(Unk020737c8D *) param_1) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    Unk02085324C *t = (Unk02085324C *) this;
    s32 z;
    func_v27(0);
    mUnk_54d4 = func_v28();
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020eb404);
    t->mUnk_38e8 = func_020b20e8(func_02085d20_inline2(&d, 1));
    func_020b44a0(&d, t->mUnk_38e8, 0);
    DC_FlushRange(t->mUnk_38e8, func_020b4554(&d));
    func_020b5148(&c, t->mUnk_38e8, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb424);
    func_0202b6f4((Unk0202ba08 *) &t->mUnk_38f0, 0x800);
    func_0202b688((Unk0202ba08 *) &t->mUnk_38f0, &t->mUnk_20e8);
    func_0202b5c8((Unk0202ba08 *) &t->mUnk_38f0, 5, 0x4000, 0x60, 0x800);
    func_0202b708((Unk0202ba08 *) &t->mUnk_38f0, e, 5, 0, 0);
    func_020b45b8(&d, data_020eb43c);
    t->mUnk_38ec = func_020b20e8(func_02085d20_inline2(&d, 1));
    func_020b44a0(&d, t->mUnk_38ec, 0);
    DC_FlushRange(t->mUnk_38ec, func_020b4554(&d));
    func_020b5148(&c, t->mUnk_38ec, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, "menu_capturecompe_bDesc");
    func_0202b6f4((Unk0202ba08 *) &t->mUnk_3918, 0x400);
    func_0202b688((Unk0202ba08 *) &t->mUnk_3918, &t->mUnk_30e8);
    func_0202b5c8((Unk0202ba08 *) &t->mUnk_3918, 6, 0x1000, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &t->mUnk_3918, e, 6, 0, 0);
    func_020200cc(this, 22);
    func_0208e818(&t->mUnk_3940, (s32) data_020ea990[27].mUnk_00);
    func_02029f10(&t->mUnk_3940.mUnk_0e00, 24, -32);
    func_02029f5c(&t->mUnk_3940.mUnk_0e00, 0);
    t->mUnk_3940.mUnk_0e4c = 3;
    t->mUnk_3940.mUnk_0e50 = 30;
    z = 0;
    t->mUnk_3940.mUnk_0e52 = z;
    if (func_02085d20_inline(&d, z)) {
        FS_CloseFile(&d);
    }
}

static inline s32 func_02084888_inline(FSFile *f, s32 z) {
    return (f->mStat & 0x10) != 0 ? 1 : z;
}

static inline u32 func_02085324_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_02085324_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline s32 func_02084af8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_02084888_inline2(s32 m, s32 n, s32 o, s32 z) {
    FSFile f;
    UnkStruct_020e89dc *e;
    s32 s;
    const char *u;
    u32 l;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = m; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 b = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = b;
            func_020b46d8(&f, u);
            l = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(l);
            func_020b44a0(&f, r->mUnk_00, n);
            DC_FlushRange(r->mUnk_00, l);
            func_020b45b8(&f, (const char *) s);
            l = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(l);
            func_020b44a0(&f, r->mUnk_04, o);
            DC_FlushRange(r->mUnk_04, l);
            if (func_02084888_inline(&f, z) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

static inline Unk020f4fd0 *func_02084af8_inline2() {
    FSFile f;
    s32 s;
    const char *u;
    u32 l;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 b = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = b;
            func_020b46d8(&f, u);
            l = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(l);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, l);
            func_020b45b8(&f, (const char *) s);
            l = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(l);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, l);
            if (func_02084af8_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

s32 MenuCaptureCompe::func_v26() {
    s32 r;
    if (mUnk_54dc == 0) {
        if (func_0202025c(this) != 0) {
            r = func_02086aec(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
            switch (r) {
                case 14:
                    mUnk_54d8 = 0;
                    mUnk_0004.func_v2(36);
                    func_0208e938(OFFSET_PTR(UnkStruct_0208eebc, this, 0x4798), (signed char) (u8) r, 6, 6, 2, 10, 5);
                    break;
                case 15:
                    mUnk_54d8 = 1;
                    mUnk_0004.func_v2(37);
                    func_0208e938(OFFSET_PTR(UnkStruct_0208eebc, this, 0x4798), (signed char) (u8) r, 6, 6, 2, 10, 5);
                    break;
            }
        }
    }
    return 23;
}

void MenuCaptureCompe::func_v27(s32 a) {
    mUnk_54d0 = 0x1000;
}

s32 MenuCaptureCompe::func_v28() {
    return 1;
}

MenuRankingBase::~MenuRankingBase() {
    Unk02085324C *t = (Unk02085324C *) this;
    if (t->mUnk_38e8 != 0) {
        func_020b20b0(t->mUnk_38e8);
    }
    if (t->mUnk_38ec != 0) {
        func_020b20b0(t->mUnk_38ec);
    }
}

void MenuRankingBase::func_v2() {
    Unk02085324C *t = (Unk02085324C *) this;
    s32 r;
    if (t->mUnk_4811 != 0) {
        func_v26();
        t->mUnk_4811 = 0;
    }
    func_0208e6f4(&t->mUnk_3940);
    func_0208ea0c(&t->mUnk_4798);
    if (t->mUnk_4810 == 0) {
        if (::func_0202025c(this) != 0) {
            r = func_020858b8(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
            switch (r) {
                case 14:
                    t->mUnk_480c = 0;
                    mUnk_0004.func_v2(36);
                    func_0208e938(&t->mUnk_4798, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    break;
                case 15:
                    t->mUnk_480c = 1;
                    mUnk_0004.func_v2(37);
                    func_0208e938(&t->mUnk_4798, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    break;
            }
        }
    }
    func_v6();
}

void MenuRankingBase::func_v4() {
    Unk02085324C *t = (Unk02085324C *) this;
    func_0208cca4(this, 0, 1, 10, 0);
    if (func_0208e8e8(&t->mUnk_4798) == 0) {
        func_0208e938(&t->mUnk_4798, 0, 6, 6, 2, 10, 5);
    }
}

s32 MenuRankingBase::func_v5() {
    Unk02085324C *t = (Unk02085324C *) this;
    if (::func_02020278(this) != 0 && ::func_0202025c(this) != 0 && func_0208e8e8(&t->mUnk_4798) == 0) {
        return 1;
    }
    return 0;
}

s32 MenuRankingBase::func_v9(s32 a, s32 b) {
    Unk02085324C *t = (Unk02085324C *) this;
    if (func_0208ea70(&t->mUnk_4798, a, b) == 0) {
        return -1;
    }
}

void MenuRankingBase::func_v10() {
    Unk02085324C *t = (Unk02085324C *) this;
    func_0208ee58(&t->mUnk_4798, 15, 128, 96, 30, 0);
    t->mUnk_480c = -1;
}

s32 MenuRankingBase::func_020858b8(u16 a, u16 b) {
    Unk02085324C *t = (Unk02085324C *) this;
    if (func_0208e8bc(&t->mUnk_4798) != 0) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            s32 r = func_v9(a, b);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1) {
            if (t->mUnk_4798.mUnk_6c == 0) {
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 1) != 0) {
                    return 14;
                }
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                    return 15;
                }
            }
        }
    }
    return 0;
}

MenuRangerTestRanking::MenuRangerTestRanking(s32 *a) : MenuRankingBase(a) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020eb474);
    mUnk_38e8 = func_020b20e8(func_02085324_inline(&d, 1));
    func_020b44a0(&d, mUnk_38e8, 0);
    DC_FlushRange(mUnk_38e8, func_020b4554(&d));
    func_020b5148(&c, mUnk_38e8, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb490);
    func_0202b6f4((Unk0202ba08 *) &mUnk_38f0, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_38f0, &mUnk_20e8);
    func_0202b5c8((Unk0202ba08 *) &mUnk_38f0, 5, 0x4000, 0x60, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_38f0, e, 5, 0, 0);
    func_020b45b8(&d, data_020eb4a4);
    mUnk_38ec = func_020b20e8(func_02085324_inline(&d, 1));
    func_020b44a0(&d, mUnk_38ec, 0);
    DC_FlushRange(mUnk_38ec, func_020b4554(&d));
    func_020b5148(&c, mUnk_38ec, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb4c4);
    func_0202b6f4((Unk0202ba08 *) &mUnk_3918, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_3918, &mUnk_30e8);
    func_0202b5c8((Unk0202ba08 *) &mUnk_3918, 6, 0x1000, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_3918, e, 6, 0, 0);
    func_020200cc(this, 22);
    func_0208e818(&mUnk_3940, (s32) data_020ea990[7].mUnk_00);
    func_02029f10(&mUnk_3940.mUnk_0e00, 24, -32);
    func_02029f5c(&mUnk_3940.mUnk_0e00, 0);
    mUnk_3940.mUnk_0e4c = 3;
    mUnk_3940.mUnk_0e50 = 30;
    mUnk_3940.mUnk_0e52 = 0;
    func_0208cc78((MenuClearChecker *) this, 10);
    if (func_02085324_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

void MenuRangerTestRanking::func_v26() {}

MenuCaptureCompeRanking::MenuCaptureCompeRanking(s32 *a) : MenuRankingBase(a) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020eb404);
    mUnk_38e8 = func_020b20e8(func_02085324_inline(&d, 1));
    func_020b44a0(&d, mUnk_38e8, 0);
    DC_FlushRange(mUnk_38e8, func_020b4554(&d));
    func_020b5148(&c, mUnk_38e8, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb424);
    func_0202b6f4((Unk0202ba08 *) &mUnk_38f0, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_38f0, &mUnk_20e8);
    func_0202b5c8((Unk0202ba08 *) &mUnk_38f0, 5, 0x4000, 0x60, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_38f0, e, 5, 0, 0);
    func_020b45b8(&d, data_020eb43c);
    mUnk_38ec = func_020b20e8(func_02085324_inline(&d, 1));
    func_020b44a0(&d, mUnk_38ec, 0);
    DC_FlushRange(mUnk_38ec, func_020b4554(&d));
    func_020b5148(&c, mUnk_38ec, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, "menu_captureCompe_bDesc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_3918, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_3918, &mUnk_30e8);
    func_0202b5c8((Unk0202ba08 *) &mUnk_3918, 6, 0x1000, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_3918, e, 6, 0, 0);
    func_020200cc(this, 22);
    func_0208e818(&mUnk_3940, (s32) data_020ea990[7].mUnk_00);
    func_02029f10(&mUnk_3940.mUnk_0e00, 24, -32);
    func_02029f5c(&mUnk_3940.mUnk_0e00, 0);
    mUnk_3940.mUnk_0e4c = 3;
    mUnk_3940.mUnk_0e50 = 30;
    mUnk_3940.mUnk_0e52 = 0;
    func_0208cc78((MenuClearChecker *) this, 10);
    if (func_02085324_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

void MenuCaptureCompeRanking::func_v26() {}

MenuSetUpBase::MenuSetUpBase(s32 *a)
    : MenuPlayerSub(a), mUnk_6fd8(0), mUnk_6fdc(0), mUnk_6fe0(0), mUnk_7008(0), mUnk_7034(0), mUnk_7038(0),
      mUnk_7058(1), mUnk_7059(2), mUnk_705a(0), mUnk_705b(0), mUnk_705c(0), mUnk_7060(3) {}

MenuSetUpBase::~MenuSetUpBase() {
    s32 i;
    CursorObjBase *p;
    UnkStruct_0208802cB *q;
    for (i = 0; i < 5; i++) {
        p = mUnk_7044[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                ::operator delete(p);
            }
            mUnk_7044[i] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        q = (UnkStruct_0208802cB *) mUnk_703c[i];
        if (q != 0) {
            delete q;
            mUnk_703c[i] = 0;
        }
    }
    if (mUnk_7038 != 0) {
        func_020b20b0(mUnk_7038);
    }
    if (mUnk_6fd8 != 0) {
        func_020b20b0(mUnk_6fd8);
    }
    if (mUnk_6fdc != 0) {
        func_020b20b0(mUnk_6fdc);
    }
}

void MenuSetUpBase::func_v2() {
    func_v26();
}

s32 MenuSetUpBase::func_02084ec4() {
    u8 b;
    u8 a;
    s32 c;
    switch (mUnk_705c) {
        case 0:
            if (func_02020278(this) != 0 && func_0202025c(this) != 0) {
                a = data_020f18ac->mUnk_0000;
                b = *OFFSET_PTR(u8, data_020f18ac, 2);
                c = 5;
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
                    c = func_v9(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 8) != 0) {
                    c = 4;
                    mUnk_0014.mUnk_22 = 1;
                } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                    c = 4;
                }
                switch (c) {
                    case 0:
                    case 1:
                    case 2:
                        if (a != c) {
                            data_020f18ac->mUnk_0000 = c;
                            mUnk_0004.func_v2(33);
                            func_020845ac(this, a, 0);
                            func_020845ac(this, c, 1);
                        }
                        break;
                    case 3:
                        mUnk_0004.func_v2(33);
                        b++;
                        if (b == 11) {
                            b = 1;
                        }
                        func_02084df8(b);
                        func_02084888();
                        func_0208df44(mUnk_7044[3], 2, 2, 3, 0, 0);
                        break;
                    case 4:
                        mUnk_0004.func_v2(30);
                        mUnk_705c = 1;
                        mUnk_0014.mUnk_08 = 24;
                        mUnk_0014.mUnk_0a = -32;
                        func_0208df44(mUnk_7044[4], 2, 2, 1, 0, 0);
                        break;
                }
            }
            break;
        case 1:
            if (((Unk02084ec4B *) mUnk_7044[4])->mUnk_64 == 0) {
                func_v4();
                mUnk_705c = 2;
            }
            break;
        case 2:
            if (func_v5() != 0) {
                return mUnk_7060;
            }
            break;
    }
    return 21;
}

void MenuSetUpBase::func_v4() {
    if (mUnk_7060 == 3) {
        func_0208cca4(this, 1, 0, 10, 0);
        func_02089a0c(this);
    } else {
        func_0208cca4(this, 0, 1, 10, 0);
    }
}

s32 MenuSetUpBase::func_v5() {
    if (func_02020278(this) != 0 && func_0202025c(this) != 0) {
        return 1;
    }
    return 0;
}

void MenuSetUpBase::func_02084e0c() {
    s32 n = *OFFSET_PTR(u8, data_020f18ac, 2) - 1;
    func_0202b61c((Unk0202ba08 *) OFFSET_PTR(Bg, this, 0x6fe0), mUnk_7058,
                  ((Unk02084e0cB *) mUnk_7030)->mUnk_04->mUnk_00 + (n << 8), 0x100, 0);
    func_0202b638((Unk0202ba08 *) ((u32) this + 0x6fe0), mUnk_7058,
                  ((Unk02084e0cB *) mUnk_7030)->mUnk_08->mUnk_00 + (n << 5), 0x20);
}

void MenuSetUpBase::func_02084df8(u8 a) {
    data_020f18ac->mUnk_0002 = a;
    func_02084e0c();
}

void MenuSetUpBase::func_02084af8() {
    Unk020f4fd0 *g;
    u32 n;
    u32 *a;
    func_02096610(&mUnk_1e04, 14, 2, OFFSET_PTR(u32, this, 0x44));
    g = func_02084af8_inline2();
    func_02096468(&mUnk_1e04, g->mUnk_00);
    mUnk_1e04.mUnk_00 &= ~2;
    func_02096608(&mUnk_1e04, 2, 5, 4);
    func_020965f8(&mUnk_1e04, 0, 0);
    func_020965e8(&mUnk_1e04, 0, 3);
    func_02096524(&mUnk_1e04);
    func_02096594(&mUnk_1e04, func_02097f74(data_020f474c, 22, 0xd40006));
    DC_FlushRange(mUnk_1e04.mUnk_04, mUnk_1e04.mUnk_08);
    a = (u32 *) mUnk_1e04.mUnk_04;
    n = mUnk_1e04.mUnk_08;
    if (mUnk_7059 == 2) {
        func_020c4a8c(
            a, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) OFFSET_PTR(Bg, this, 0x7008))) + 0x7e0, n);
    } else if (mUnk_7059 == 7) {
        func_020c4954(
            a, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) OFFSET_PTR(Bg, this, 0x7008))) + 0x7e0, n);
    }
    func_02096610(&mUnk_1e04, 28, 2, OFFSET_PTR(u32, this, 0x44));
    g = func_02084af8_inline2();
    func_02096468(&mUnk_1e04, g->mUnk_00);
    mUnk_1e04.mUnk_00 &= ~2;
    func_02096608(&mUnk_1e04, 2, 5, 4);
    func_020965f8(&mUnk_1e04, 0, 0);
    func_020965e8(&mUnk_1e04, 0, 3);
    func_02096524(&mUnk_1e04);
    func_02096594(&mUnk_1e04, func_02097f74(data_020f474c, 22, 0xd40011));
    DC_FlushRange(mUnk_1e04.mUnk_04, mUnk_1e04.mUnk_08);
    a = (u32 *) mUnk_1e04.mUnk_04;
    n = mUnk_1e04.mUnk_08;
    if (mUnk_7059 == 2) {
        func_020c4a8c(
            a, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) OFFSET_PTR(Bg, this, 0x7008))) + 0xb60, n);
    } else if (mUnk_7059 == 7) {
        func_020c4954(
            a, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) OFFSET_PTR(Bg, this, 0x7008))) + 0xb60, n);
    }
}

void MenuSetUpBase::func_02084888() {
    u16 k = 0;
    u16 j = 0;
    u16 *e = (u16 *) func_020b20e8(200);
    s8 v = data_020f18ac->mUnk_0002;
    s32 i = 0;
    s32 m = 0;
    s32 n = 0;
    s32 o = 0;
    s32 z = 0;
    s32 q = 0;
    s32 r = 0;
    s32 s = 0;
    s32 t = 0;
    for (i = 0; i < 10; i++) {
        UnkStruct_020e9c34 *v1 = &data_020e9c34[i];
        u32 x = j << 5;
        x &= ~3;
        Unk020f4fd0 *g;
        s32 w;
        s32 y;
        func_02096610(&mUnk_1e04, v1->mUnk_04, v1->mUnk_05, (u32 *) (mUnk_4518 + x));
        g = func_02084888_inline2(m, n, o, z);
        func_02096468(&mUnk_1e04, g->mUnk_00);
        mUnk_1e04.mUnk_00 &= ~2;
        func_02096608(&mUnk_1e04, v1->mUnk_06, v1->mUnk_07, v1->mUnk_08);
        if (i == 8) {
            func_020901d4(func_02090248(r, e, v1->mUnk_00, r), e, v, 2, 1, 1);
        } else {
            func_02090248(q, e, v1->mUnk_00, 1);
        }
        func_020965f8(&mUnk_1e04, s, s);
        func_020965e8(&mUnk_1e04, t, 3);
        func_02096524(&mUnk_1e04);
        func_02096594(&mUnk_1e04, e);
        DC_FlushRange(mUnk_1e04.mUnk_04, mUnk_1e04.mUnk_08);
        w = ((k + 20) << 5) + ((Obj *) mUnk_7044[0])->mUnk_20->mUnk_00->mUnk_00;
        if (mUnk_7059 == 2) {
            func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_1e04.mUnk_04, w, mUnk_1e04.mUnk_08);
        } else if (mUnk_7059 == 7) {
            func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) mUnk_1e04.mUnk_04, w, mUnk_1e04.mUnk_08);
        }
        y = v1->mUnk_04 * v1->mUnk_05;
        k = k + y;
        j = j + y;
        if (i == 2) {
            k += 18;
        }
        if (i == 5 || i == 8) {
            k += 24;
        }
    }
    func_020b20b0(e);
}

static inline s32 func_020834ec_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020834ec_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void MenuSetUpBase::func_020845f4() {
    Unk020b4f84 c;
    FSFile d;
    s32 i;
    u8 e = 1;
    s32 f = 1;
    s32 g = -2;
    s32 h = 1;
    s32 j = 1;
    s32 k = 0;
    CursorObjBase **q;
    CursorObjBase *p;
    u8 *r;
    u8 v;
    if (mUnk_7038 == 0) {
        func_020b5124(&c);
        func_020cbe2c(&d);
        func_020b45b8(&d, "menu/icon_create.dat");
        mUnk_7038 = func_020b20e8(func_020834ec_inline2(&d, 1));
        func_020b44a0(&d, mUnk_7038, 0);
        DC_FlushRange(mUnk_7038, func_020b4554(&d));
        func_020b5148(&c, mUnk_7038, func_020b4554(&d));
        r = func_020b4f84(&c, 0);
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, mUnk_705a | 0x800);
            *OFFSET_PTR(s32, p, 0x80) = 0;
        }
        q = &mUnk_7044[0];
        *q = p;
        func_0208e074(*q, (s32) r, 2, 2, 4, 1, 0);
        func_0208e020(*q, 0);
        func_0208e160(*q, 3);
        func_0208e140((CursorObjBase *) *q, 102, 56);
        func_0208df64(*q, 2, 2, 10);
        func_0208fdb4((CursorObjBase *) *q, 1, -2, -2, 34, 18);
        i = 1;
        *OFFSET_PTR(u8, *q, 0x69) = i;
        for (; i < 5; i++) {
            p = (CursorObjBase *) ::operator new(0xa4);
            if (p != 0) {
                func_0208e5cc(p, mUnk_7044[0]);
                *OFFSET_PTR(s32, p, 0x80) = 0;
            }
            mUnk_7044[i] = p;
            q = &mUnk_7044[i];
            func_0208e020(*q, 0);
            if (i < 3) {
                func_0208e160(*q, i + 3);
            } else {
                func_0208e160(*q, i + 5);
            }
            *OFFSET_PTR(u8, *q, 0x69) = e;
            if (i < 3) {
                func_0208df64(*q, 2, 2, 10);
                func_0208e140((CursorObjBase *) *q, i * 45 + 102, 56);
                func_0208fdb4((CursorObjBase *) *q, f, g, g, 34, 18);
            } else {
                func_0208df64(*q, 2, 2, 11);
                if (i == 3) {
                    func_0208e140((CursorObjBase *) *q, 102, 90);
                    func_0208fdb4((CursorObjBase *) *q, h, g, g, 66, 18);
                } else if (i == 4) {
                    func_0208e140((CursorObjBase *) *q, 170, 120);
                    func_0208fdb4((CursorObjBase *) *q, j, g, g, 66, 18);
                }
            }
        }
        for (i = 0; i < 2; i++) {
            mUnk_703c[i] = new ((void *) ::operator new(0x4c)) Obj(*(Obj *) mUnk_7044[0]);
            func_02029f5c((Obj *) mUnk_703c[i], k);
            func_0202a148(mUnk_703c[i], i * 2);
            func_02029f10((Obj *) mUnk_703c[i], 21, i * 34 + 59);
        }
        func_02084888();
        if (func_020834ec_inline(&d) != 0) {
            FS_CloseFile(&d);
        }
    }
    v = data_020f18ac->mUnk_0000;
    for (i = 0; i < 5; i++) {
        if (i == v) {
            func_020845ac(this, i, 1);
        } else {
            func_020845ac(this, i, 0);
        }
    }
}

void func_020845ac(MenuSetUpBase *a, s32 b, s32 c) {
    if (c != 0) {
        func_0208df44(a->mUnk_7044[b], 2, 2, 3, 1, 1);
    } else {
        func_0208df3c(a->mUnk_7044[b], 0);
        func_0208df2c(a->mUnk_7044[b]);
        func_0208df34(a->mUnk_7044[b], 0);
    }
}

s32 MenuSetUpBase::func_v9(s32 a, s32 b) {
    s32 i;
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        for (i = 0; i < 5; i++) {
            if (func_0208fd3c((CursorObjBase *) mUnk_7044[i], a, b) != 0) {
                return i;
            }
        }
    }
    return -1;
}

MenuSetUp::MenuSetUp(s32 *a) : MenuSetUpBase(a) {
    func_0201d5e0(*this, 2);
    mUnk_7060 = 3;
    mUnk_7058 = 1;
    mUnk_7059 = 2;
    mUnk_705a = 0;
    ((ModeMgr *) data_020f18c8)->func_0201e7f8(0, 0);
    func_0208a028(this);
    func_020899f4((MenuPlayerSub *) this);
    func_02089a2c(this, 24, -32, 8);
}

MenuSetUp::~MenuSetUp() {
    func_020b66c8(data_020f5008, 96, 0, 0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1b00;
    ((ModeMgr *) data_020f18c8)->func_0201e7f8(0, 1);
    func_0201d5a8(*this);
}

void MenuSetUp::vfunc_2() {
    Unk020b4f84 c;
    FSFile d;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b6674(data_020f5008, 39, 1, 3, 1);
    func_020b6618(data_020f5008, 74, 1, 0, 1, 4);
    func_020b45b8(&d, data_020eb3c4);
    mUnk_6fdc = func_020b20e8(func_020834ec_inline2(&d, 1));
    func_020b44a0(&d, mUnk_6fdc, 0);
    DC_FlushRange(mUnk_6fdc, func_020b4554(&d));
    func_020b5148(&c, mUnk_6fdc, func_020b4554(&d));
    mUnk_7034 = (s32) func_020b4fb0(&c, data_020eb3dc);
    func_0202b6f4((Unk0202ba08 *) &mUnk_7008, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_7008, OFFSET_PTR(void, this, 0x5fd8));
    func_0202b5c8((Unk0202ba08 *) &mUnk_7008, mUnk_7059, 0x2200, 64, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_7008, (Unk0202ba08B *) mUnk_7034, mUnk_7059, 0, 0);
    if (func_020834ec_inline(&d) != 0) {
        FS_CloseFile(&d);
    }
}

void MenuSetUp::vfunc_3() {
    func_020b6674(data_020f5008, 39, 1, 5, 1);
    func_020b6618(data_020f5008, 76, 2, 0, 1, 4);
}

s32 MenuSetUp::func_v26() {
    func_0208a04c(this);
    switch (mUnk_705b) {
        case 0:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
            GX_SetGraphicsMode(1, 3, 1);
            func_0208405c();
            mUnk_705b = 3;
            break;
        case 3:
            func_02084af8();
            func_0208cc78((MenuClearChecker *) this, 10);
            mUnk_705b = 4;
            break;
        case 4:
            return func_02084ec4();
    }
    return 21;
}

void MenuSetUp::func_0208405c() {
    Unk020b4f84 c;
    FSFile d;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020eb398);
    mUnk_6fd8 = func_020b20e8(func_020834ec_inline2(&d, 1));
    func_020b44a0(&d, mUnk_6fd8, 0);
    DC_FlushRange(mUnk_6fd8, func_020b4554(&d));
    func_020b5148(&c, mUnk_6fd8, func_020b4554(&d));
    mUnk_7030 = func_020b4fb0(&c, data_020eb3b0);
    ((Unk0202ba08B *) mUnk_7030)->mUnk_08->mUnk_04 = 32;
    func_0202b6f4((Unk0202ba08 *) &mUnk_6fe0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_6fe0, OFFSET_PTR(void, this, 0x57d8));
    func_0202b5c8((Unk0202ba08 *) &mUnk_6fe0, mUnk_7058, 0x1000, 32, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_6fe0, (Unk0202ba08B *) mUnk_7030, mUnk_7058, 0, 0);
    func_0201d5c4(&(BgHandle &) *this);
    func_02084e0c();
    func_020845f4();
    if (func_020834ec_inline(&d) != 0) {
        FS_CloseFile(&d);
    }
}

MenuSetUpSub::MenuSetUpSub(s32 *a) : MenuSetUpBase(a) {
    func_020200cc(this, 26);
    mUnk_7058 = 5;
    mUnk_7059 = 7;
    mUnk_705a = 32;
    mUnk_7060 = 30;
    func_02083e1c();
}

s32 MenuSetUpSub::func_v26() {
    switch (mUnk_705b) {
        case 0:
            func_02084af8();
            func_0208cc78((MenuClearChecker *) this, 10);
            mUnk_705b = 4;
            break;
        case 4:
            return func_02084ec4();
    }
    return 21;
}

void MenuSetUpSub::func_02083e1c() {
    Unk020b4f84 c;
    FSFile d;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020eb398);
    mUnk_6fd8 = func_020b20e8(func_020834ec_inline2(&d, 1));
    func_020b44a0(&d, mUnk_6fd8, 0);
    DC_FlushRange(mUnk_6fd8, func_020b4554(&d));
    func_020b5148(&c, mUnk_6fd8, func_020b4554(&d));
    mUnk_7030 = func_020b4fb0(&c, data_020eb3b0);
    ((Unk0202ba08B *) mUnk_7030)->mUnk_08->mUnk_04 = 32;
    func_0202b6f4((Unk0202ba08 *) &mUnk_6fe0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_6fe0, OFFSET_PTR(void, this, 0x57d8));
    func_0202b5c8((Unk0202ba08 *) &mUnk_6fe0, mUnk_7058, 0x1000, 32, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_6fe0, (Unk0202ba08B *) mUnk_7030, mUnk_7058, 0, 0);
    func_020b45b8(&d, data_020eb3c4);
    mUnk_6fdc = func_020b20e8(func_020834ec_inline2(&d, 1));
    func_020b44a0(&d, mUnk_6fdc, 0);
    DC_FlushRange(mUnk_6fdc, func_020b4554(&d));
    func_020b5148(&c, mUnk_6fdc, func_020b4554(&d));
    mUnk_7034 = (s32) func_020b4fb0(&c, data_020eb3dc);
    func_0202b6f4((Unk0202ba08 *) &mUnk_7008, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_7008, OFFSET_PTR(void, this, 0x5fd8));
    func_0202b5c8((Unk0202ba08 *) &mUnk_7008, mUnk_7059, 0x2200, 64, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_7008, (Unk0202ba08B *) mUnk_7034, mUnk_7059, 0, 0);
    func_02084e0c();
    func_020845f4();
    if (func_020834ec_inline(&d) != 0) {
        FS_CloseFile(&d);
    }
}

Unk02083c0c::~Unk02083c0c() {
    if (mUnk_00 != 0) {
        func_020b20b0(mUnk_00);
    }
}

BOOL func_02083c0c(Unk02083c0c *a, s32 b) {
    Unk020b4f84 c;
    FSFile d;
    s32 i;
    func_020b5124(&c);
    func_020cbe2c(&d);
    if (a->mUnk_00 == 0) {
        a->mUnk_00 = func_020b20e8(0x1880);
    }
    if (b == 10 || b == 11) {
        if (a->mUnk_04 == 0 || a->mUnk_14 == 0) {
            a->mUnk_14 = 1;
            func_020b45b8(&d, "menu/pokemon_zukan_csv.dat");
            func_020b44a0(&d, a->mUnk_00, 0);
            DC_FlushRange(a->mUnk_00, func_020b4554(&d));
            func_020b5148(&c, a->mUnk_00, func_020b4554(&d));
            a->mUnk_04 = (Unk0207e554C *) func_020b4fb0(&c, "pokemon_zukan");
            a->mUnk_0c = 0;
            a->mUnk_10 = 0;
            for (i = 1; i < 214; i++) {
                if (func_02019250(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], a->mUnk_04[i].mUnk_02) == 1) {
                    a->mUnk_0c++;
                }
                if (func_02019218(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], a->mUnk_04[i].mUnk_02) == 1) {
                    a->mUnk_10++;
                    a->mUnk_0c++;
                }
            }
            if (func_020834ec_inline(&d) != 0) {
                FS_CloseFile(&d);
            }
            return 1;
        }
    }
    if (b == 12) {
        if (a->mUnk_08 == 0 || a->mUnk_14 == 1) {
            a->mUnk_14 = 0;
            func_020b45b8(&d, "menu/yakumono_zukan_csv.dat");
            func_020b44a0(&d, a->mUnk_00, 0);
            DC_FlushRange(a->mUnk_00, func_020b4554(&d));
            func_020b5148(&c, a->mUnk_00, func_020b4554(&d));
            a->mUnk_08 = (Unk0207e554B *) func_020b4fb0(&c, "yakumono_zukan");
            a->mUnk_0c = 0;
            a->mUnk_10 = 0;
            for (i = 1; i < 47; i++) {
                if (func_0201920c(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], a->mUnk_08[i].mUnk_00) == 1) {
                    a->mUnk_0c++;
                }
                if (func_02019208(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], a->mUnk_08[i].mUnk_00) == 1) {
                    a->mUnk_10++;
                }
            }
            if (func_020834ec_inline(&d) != 0) {
                FS_CloseFile(&d);
            }
            return 1;
        }
    }
    if (func_020834ec_inline(&d) != 0) {
        FS_CloseFile(&d);
    }
    return 0;
}

s32 func_02083be0(Unk02083c0c *a, s32 b) {
    s32 i;
    for (i = 0; i < 214; i++) {
        if (b == a->mUnk_04[i].mUnk_02) {
            return i;
        }
    }
    return -1;
}

s32 func_02083bac(Unk02083c0c *a, s32 b) {
    s32 i;
    for (i = 0; i < 47; i++) {
        Unk0207e554B *e = &a->mUnk_08[i];
        if (b == e->mUnk_00) {
            return i;
        }
        if (b == e->mUnk_02 && e->mUnk_02 != 0) {
            return i;
        }
    }
    return -1;
}

MenuPokemonBase::MenuPokemonBase(const Unk020737c8D &a)
    : MenuBase(a), mUnk_5028(0), mUnk_502c(0), mUnk_5030(0), mUnk_5034(0), mUnk_5038(0), mUnk_5060(0), mUnk_5088(0),
      mUnk_50b0(0), mUnk_50d8(0, 6), mUnk_5148(-1), mUnk_5fbc(1), mUnk_5fbd(0) {
    func_020200cc(this, 23);
    func_0208cc78((MenuClearChecker *) this, 10);
}

MenuPokemonBase::~MenuPokemonBase() {
    func_0207018c(data_020f4724, 1);
    func_020701e4(data_020f4724);
    if (mUnk_5028 != 0) {
        func_020b20b0(mUnk_5028);
    }
    if (mUnk_502c != 0) {
        func_020b20b0(mUnk_502c);
    }
    if (mUnk_5030 != 0) {
        func_020b20b0(mUnk_5030);
    }
    if (mUnk_5034 != 0) {
        func_020b20b0(mUnk_5034);
    }
}

void MenuPokemonBase::func_v2() {
    if (mUnk_5fbc == 1) {
        func_v28();
        func_v29();
        func_02065c30(data_020f458c, 16);
        mUnk_5fbc = 0;
    }
    func_0208ea0c(&mUnk_50d8);
    func_0208e6f4(&mUnk_5164);
    func_v30();
    func_v26();
}

void MenuPokemonBase::func_v4() {
    func_0208cca4(this, 0, 1, 10, 0);
    func_02065ccc(data_020f458c, 16);
}

s32 MenuPokemonBase::func_v5() {
    if (func_02020278(this) != 0 && func_02020430(this) != 0) {
        return 1;
    }
    return 0;
}

s32 MenuPokemonBase::func_v9(s32 a, s32 b) {
    s32 r = func_0208ea70(&mUnk_50d8, a, b);
    if (r == 0) {
        r = -1;
    }
    return r;
}

void MenuPokemonBase::func_v10(s32 a) {
    if (a == 15) {
        func_0208ee58(&mUnk_50d8, a, 128, 96, 30, 0);
    } else {
        func_0208ee58(&mUnk_50d8, a, 128, 96, 0, 0);
    }
    mUnk_5148 = -1;
    mUnk_5fbd = 1;
}

void MenuPokemonBase::func_v11(s32 a, s32 b, s32 c) {
    func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
}

MenuPokemon::MenuPokemon(const Unk020737c8D &a, s32 b, s32 c)
    : MenuPokemonBase(a), mUnk_5fc0(0), mUnk_5fc4(0), mUnk_5fe8(b), mUnk_5fec(c), mUnk_5ff0(0, 2), mUnk_6060(0, 1),
      mUnk_60d0(-1), mUnk_60d4(-1), mUnk_60d8(0), mUnk_60dc(0), mUnk_60e0(214), mUnk_60e4(236), mUnk_60e8(0x100),
      mUnk_60ec(1), mUnk_60ed(0) {
    s32 i;
    for (i = 0; i < 3; i++) {
        mUnk_5fdc[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        mUnk_5fc8[i] = 0;
    }
    func_02083c0c(&mUnk_514c, 10);
    func_v27();
    if (mUnk_5fe8 != 16) {
        func_02081e50(this);
    }
    func_v31();
    func_v32();
    func_0208e818(&mUnk_5164, (s32) data_020ea990[3].mUnk_00);
    func_02029f10(&mUnk_5164.mUnk_0e00, mUnk_0014.mUnk_08, mUnk_0014.mUnk_0a);
    func_02029f5c(&mUnk_5164.mUnk_0e00, 0);
    if (mUnk_5fe8 == 13) {
        data_020f18c8->vfunc_88(0, 0);
    }
    if (mUnk_5fe8 == 16) {
        func_v10(12);
    }
    func_02065ccc(data_020f458c, 16);
    func_0208cc78((MenuClearChecker *) this, 10);
    mUnk_5fbc = 0;
}

static inline s32 func_02081f78_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_02081f78_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline void func_02082234_inline(Unk020f4fd0 *g) {
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    Unk02096248B *r;
    FSFile f;
    s32 i;
    s32 n;
    s32 s;
    const char *u;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 b = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = b;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_02081f78_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
}

MenuPokemon::~MenuPokemon() {
    s32 i;
    func_020b66c8(data_020f5008, 128, 0, 0);
    for (i = 0; i < 5; i++) {
        if (mUnk_5fc8[i] != 0) {
            delete mUnk_5fc8[i];
        }
    }
    for (i = 0; i < 3; i++) {
        if (mUnk_5fdc[i] != 0) {
            delete mUnk_5fdc[i];
        }
    }
    if (mUnk_5fc0 != 0) {
        func_020b20b0(mUnk_5fc0);
    }
    if (mUnk_5fc4 != 0) {
        func_020b20b0(mUnk_5fc4);
    }
}

void MenuPokemon::func_v4() {
    func_0208cca4(this, 0, 1, 20, 0);
    func_02065ccc(data_020f458c, 16);
    if (func_0208e8e8(&mUnk_50d8)) {
        func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
    }
}

s32 MenuPokemon::func_v5() {
    return func_02020430(this);
}

void MenuPokemon::func_v10(s32 a) {
    s32 i;
    switch (a) {
        case 12:
            i = func_0208eac8(&mUnk_50d8, 24);
            if (i == -1) {
                func_0208ee58(&mUnk_50d8, 12, 0x116, -24, 0, 0);
            } else {
                func_02083114_inline(&mUnk_50d8, i, 0x2000);
            }
            mUnk_5148 = -1;
            break;
        case 15:
            func_0208ee58(&mUnk_5ff0, 15, 128, 96, 30, 0);
            mUnk_5148 = -1;
            break;
        case 13:
            i = func_0208eac8(&mUnk_6060, 13);
            if (i == -1) {
                func_0208ee58(&mUnk_6060, 13, 128, 96, 0, 0);
            } else {
                func_02083114_inline(&mUnk_6060, i, 0x5000);
            }
            mUnk_5148 = -1;
            break;
        case 18:
            i = func_0208eac8(&mUnk_6060, 34);
            if (i == -1) {
                func_0208ee58(&mUnk_6060, 18, 128, 96, 0, 0);
            } else {
                func_02083114_inline(&mUnk_6060, i, 0x5000);
            }
            mUnk_5148 = -1;
            break;
    }
}

enum Unk0208339cA { Unk0208339cA_0 };
enum Unk0208339cB { Unk0208339cB_0 };

void MenuPokemon::func_v11(s32 a, s32 b, s32 c) {
    switch (a) {
        case 12:
            func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
            break;
        case 15:
            func_0208e938(&mUnk_5ff0, 0, 6, 6, 2, 10, 5);
            break;
        case 13:
        case 18:
            func_0208e938(&mUnk_6060, 0, 6, 6, 2, 10, 5);
            break;
    }
}

s32 MenuPokemon::func_v9(s32 a, s32 b) {
    if (func_0208e8e8(&mUnk_50d8)) {
        s32 r = func_0208ea70(&mUnk_50d8, a, b);
        if (r != 0) {
            return r;
        }
    }
    if (func_0208e8e8(&mUnk_5ff0)) {
        s32 r = func_0208ea70(&mUnk_5ff0, a, b);
        if (r != 0) {
            return r;
        }
    }
    if (func_0208e8e8(&mUnk_6060)) {
        s32 r = func_0208ea70(&mUnk_6060, a, b);
        if (r != 0) {
            return r;
        }
    }
    return -1;
}

s32 MenuPokemon::func_v26() {
    s32 i;
    func_0208ea0c(&mUnk_5ff0);
    func_0208ea0c(&mUnk_6060);
    func_02081c00(this);
    func_02081d50(this);
    if (mUnk_60e0 != 214) {
        switch (mUnk_60ec) {
            case 0:
                if (mUnk_60e0 != 0) {
                    func_02081bc8(this, 3);
                } else {
                    func_02081bc8(this, 2);
                }
                break;
            case 1:
                if (mUnk_60e0 != 0) {
                    mUnk_60d8 = mUnk_60e0;
                    mUnk_60dc = mUnk_60e4;
                    func_v28();
                    func_v29();
                    func_v31();
                    func_v32();
                    mUnk_60ec = 4;
                    mUnk_5164.mUnk_0e4c = 3;
                    mUnk_5164.mUnk_0e50 = 8;
                    mUnk_5164.mUnk_0e52 = 0;
                    func_02065c30(data_020f458c, 16);
                }
                mUnk_60e0 = 214;
                mUnk_60e4 = 236;
                break;
        }
    }
    switch (mUnk_60ed) {
        case 0:
            if (func_0202025c(this) != 0) {
                mUnk_60ed = 1;
            }
            break;
        case 1:
            i = -1;
            if (func_0208e8e8(&mUnk_5ff0)) {
                i = func_02081b3c(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                switch (i) {
                    case 14:
                        mUnk_5148 = 0;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(36);
                        func_0208e938(&mUnk_5ff0, (signed char) (u8) i, 6, 6, 2, 10, 5);
                        break;
                    case 15:
                        mUnk_5148 = 1;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(37);
                        func_0208e938(&mUnk_5ff0, (signed char) (u8) i, 6, 6, 2, 10, 5);
                        break;
                }
            } else {
                if (func_0208e8bc(&mUnk_50d8)) {
                    if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                        i = func_0208ea70(&mUnk_50d8, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 8) {
                        i = 24;
                        mUnk_0014.mUnk_22 = 1;
                    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
                        i = 24;
                    }
                    if (i != -1 && i == 24) {
                        mUnk_5148 = 8;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(32);
                        func_0208e938(&mUnk_50d8, (signed char) (u8) i, 6, 6, 2, 10, 5);
                        if (mUnk_5fe8 == 16) {
                            mUnk_60ed = 4;
                            func_v4();
                        }
                    }
                }
                if (func_0208e8bc(&mUnk_6060)) {
                    if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                        i = func_0208ea70(&mUnk_6060, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                        switch (i) {
                            case 13:
                                mUnk_5148 = 6;
                                OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(35);
                                func_0208e938(&mUnk_6060, (signed char) (u8) i, 6, 6, 2, 10, 5);
                                break;
                            case 34:
                                mUnk_5148 = 0;
                                OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(35);
                                func_0208e938(&mUnk_6060, (signed char) (u8) i, 6, 6, 2, 10, 5);
                                func_v4();
                                mUnk_60ed = 4;
                                break;
                        }
                    }
                }
            }
            break;
        case 4:
            if (func_v5() != 0) {
                if (mUnk_5fe8 == 16) {
                    data_020f18c8->vfunc_80(0);
                }
                mUnk_0014.mUnk_08 = 24;
                mUnk_0014.mUnk_0a = -32;
                return mUnk_5fec;
            }
            break;
    }
    return mUnk_5fe8;
}

void MenuPokemon::func_v27() {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020eb2a0);
    mUnk_502c = func_020b20e8(func_02081f78_inline2(&f, 1));
    func_020b44a0(&f, mUnk_502c, 0);
    DC_FlushRange(mUnk_502c, func_020b4554(&f));
    func_020b5148(&u, mUnk_502c, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&u, data_020eb2b8);
    func_0202b6f4((Unk0202b6cc *) &mUnk_5060, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_5060, OFFSET_PTR(void, this, 0x3028));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5060, 4, 0x4000, 32, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_5060, b, 4, 0, 0);
    func_020b45b8(&f, data_020eb158);
    mUnk_5030 = func_020b20e8(func_02081f78_inline2(&f, 1));
    func_020b44a0(&f, mUnk_5030, 0);
    DC_FlushRange(mUnk_5030, func_020b4554(&f));
    func_020b5148(&u, mUnk_5030, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&u, data_020eb300);
    b->mUnk_04->mUnk_04 = 0xfa0;
    func_0202b6f4((Unk0202b6cc *) &mUnk_5088, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_5088, OFFSET_PTR(void, this, 0x3828));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5088, 5, 0x3c00, 64, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_5088, b, 5, 0, 0);
    func_020b45b8(&f, data_020eb2d8);
    mUnk_5034 = func_020b20e8(func_02081f78_inline2(&f, 1));
    func_020b44a0(&f, mUnk_5034, 0);
    DC_FlushRange(mUnk_5034, func_020b4554(&f));
    func_020b5148(&u, mUnk_5034, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&u, data_020eb2f0);
    func_0202b6f4((Unk0202b6cc *) &mUnk_50b0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_50b0, OFFSET_PTR(void, this, 0x4828));
    func_0202b5c8((Unk0202ba08 *) &mUnk_50b0, 6, 0x400, 128, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_50b0, b, 6, 0, 0);
    if (func_02081f78_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuPokemon::func_v28() {
    u16 *b = (u16 *) func_020b20e8(200);
    s32 i = func_02083be0(&mUnk_514c, mUnk_60d8);
    u32 *p;
    u16 *t;
    s32 r;
    Unk020f4fd0 *g;
    func_02096610(&mUnk_2804, 16, 2, OFFSET_PTR(u32, this, 0x44));
    g = data_020f4fd0;
    func_02082234_inline(g);
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    func_020965f8(&mUnk_2804, 2, 0);
    func_020965e8(&mUnk_2804, 0, 3);
    func_020901d4(func_02090248(func_02090248(0, b, 0xd40073, 0), b, 0xd4007e, 0), b, i, 3, 1, 1);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, b);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0xfa0, mUnk_2804.mUnk_08);
    p = OFFSET_PTR(u32, this, 0x44);
    func_02096610(&mUnk_2804, 16, 2, p + 0x100);
    func_02096524(&mUnk_2804);
    t = func_02097f74(data_020f474c, 22, 0xd40079);
    func_020965c8(&mUnk_2804, t);
    mUnk_2804.mUnk_0b = 75;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_60d8) == 1 &&
        mUnk_0014.mUnk_20 == 0) {
        Unk0208339cA k1 = (Unk0208339cA) mUnk_60dc;
        t = func_02097f74(data_020f474c, 22, data_020e94d0[data_020f398c->mUnk_00[(s32) k1].mUnk_00->mUnk_02]);
        func_020965c8(&mUnk_2804, t);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40070);
        func_020965c8(&mUnk_2804, t);
    }
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x13a0, mUnk_2804.mUnk_08);
    p = OFFSET_PTR(u32, this, 0x44);
    func_02096610(&mUnk_2804, 16, 2, p + 0x200);
    func_02096524(&mUnk_2804);
    t = func_02097f74(data_020f474c, 22, 0xd40075);
    func_020965c8(&mUnk_2804, t);
    if (func_02019250((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_60d8) == 1 ||
        mUnk_0014.mUnk_20 == 1) {
        mUnk_2804.mUnk_0b = 75;
        t = func_02097f74(data_020f474c, 22, 0xd40070);
        func_020965c8(&mUnk_2804, t);
    } else if (mUnk_60dc != 0 && data_020f398c->mUnk_00[mUnk_60dc].mUnk_00->mUnk_2c->mUnk_08 == 0) {
        mUnk_2804.mUnk_0b = 75;
        t = func_02097f74(data_020f474c, 22, 0xd40056);
        func_020965c8(&mUnk_2804, t);
    }
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x17a0, mUnk_2804.mUnk_08);
    p = OFFSET_PTR(u32, this, 0x44);
    func_02096610(&mUnk_2804, 16, 2, p + 0x300);
    func_02096524(&mUnk_2804);
    t = func_02097f74(data_020f474c, 22, 0xd40076);
    func_020965c8(&mUnk_2804, t);
    mUnk_2804.mUnk_0b = 75;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_60d8) == 1 &&
        mUnk_0014.mUnk_20 == 0) {
        Unk0208339cB k2 = (Unk0208339cB) mUnk_60dc;
        func_02090248(0, b, data_020e9560[data_020f398c->mUnk_00[(s32) k2].mUnk_00->mUnk_30->mUnk_0c], 1);
        func_020965c8(&mUnk_2804, b);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40070);
        func_020965c8(&mUnk_2804, t);
    }
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x1ba0, mUnk_2804.mUnk_08);
    p = OFFSET_PTR(u32, this, 0x44);
    func_02096610(&mUnk_2804, 10, 2, p + 0x400);
    if (mUnk_0014.mUnk_20 == 0) {
        t = func_02098000(data_020f474c, (u16) mUnk_60d8, 0);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40070);
    }
    func_02096524(&mUnk_2804);
    func_02096594(&mUnk_2804, t);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x1fa0, mUnk_2804.mUnk_08);
    func_020b20b0(b);
}

static inline void func_02083114_inline(UnkStruct_0208eebc *p, s32 i, s32 x) {
    UnkStruct_0208802cD **t = &p->mUnk_48[i];
    UnkStruct_0208802cD *q = p->mUnk_48[i];
    if (q != 0 && q->mUnk_cc1 == 1) {
        q->mUnk_ca0 = 1;
    }
    if (*t != 0) {
        func_0208f7d4(*t, 8, 0);
    }
    if (*t != 0) {
        func_0208f878((Unk0208f878 *) *t, 0);
    }
    if (*t != 0) {
        func_0208f848((Unk0208f830 *) *t, 1);
    }
    if (*t != 0) {
        func_0208f724(*t, 0x100);
    }
    if (*t != 0) {
        func_0208f75c((Unk0208f75c *) *t, x, 0x1000, -0x800);
    }
}

void MenuPokemon::func_v29() {
    u16 *b = (u16 *) func_020b20e8(200);
    u32 *p;
    u16 *t;
    s32 r;
    s32 q;
    Unk020f4fd0 *g;
    func_02096610(&mUnk_2804, 15, 2, OFFSET_PTR(u32, this, 0x12c4));
    g = data_020f4fd0;
    func_02082234_inline(g);
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    func_020965f8(&mUnk_2804, 2, 0);
    func_020965e8(&mUnk_2804, 0, 3);
    func_02096524(&mUnk_2804);
    t = func_02097f74(data_020f474c, 22, 0xd40014);
    func_020965c8(&mUnk_2804, t);
    r = func_0208cc18(this, 0, b);
    r = func_02090248(r, b, 0xd40015, 0);
    func_02090248(func_020901d4(r, b, func_0208cb18(this), 1, 0, 0), b, 0xd40016, 1);
    mUnk_2804.mUnk_0b = 80;
    func_020965c8(&mUnk_2804, b);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    r = mUnk_2804.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 32;
    func_020b6674(data_020f5008, 111, (s32) mUnk_2804.mUnk_04, q, r);
    p = (u32 *) ((u32) this + 0x12c4);
    func_02096610(&mUnk_2804, 28, 5, p + 0xf0);
    g = data_020f4fd0;
    func_02082234_inline(g);
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_60d8) == 1 &&
        mUnk_0014.mUnk_20 == 0) {
        t = func_02097f74(data_020f474c, 20, mUnk_60d8);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40070);
    }
    func_020965f8(&mUnk_2804, 2, 3);
    func_020965e8(&mUnk_2804, 0, 5);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, t);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    r = mUnk_2804.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 0x3e0;
    func_020b6674(data_020f5008, 111, (s32) mUnk_2804.mUnk_04, q, r);
    func_020b20b0(b);
}

void MenuPokemon::func_v30() {
    Unk02082178A s;
    s32 i;
    u8 j;
    for (j = 0; j < 3; j++) {
        if (mUnk_5fdc[j] != 0) {
            func_02029f10(mUnk_5fdc[j], (j * 16 + 194) - mUnk_60e8, 88);
        }
    }
    if (mUnk_60d8 != 0) {
        i = func_02083be0(&mUnk_514c, mUnk_60d8);
        if (i != -1) {
            s = ((Unk02082178A *) mUnk_514c.mUnk_04)[i];
            func_020701d0(data_020f4724, (s.mUnk_00[5] + 67 - mUnk_60e8) & 0x1ff, s.mUnk_00[6] + 114);
        } else {
            func_020701d0(data_020f4724, (67 - mUnk_60e8) & 0x1ff, 114);
        }
    }
}

void MenuPokemon::func_v32() {
    if (mUnk_60ed != 4) {
        func_02070578(data_020f4724, mUnk_60d8, 0);
    }
}

void MenuPokemon::func_v31() {
    Unk020b4f84 u;
    FSFile f;
    s32 t;
    u8 i;
    s32 j;
    s32 r;
    s32 n;
    s32 k;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_5fc4 == 0) {
        func_020b45b8(&f, data_020eb218);
        mUnk_5fc4 = func_020b20e8(func_02081f78_inline2(&f, 1));
        func_020b44a0(&f, mUnk_5fc4, 0);
        DC_FlushRange(mUnk_5fc4, func_020b4554(&f));
        func_020b5148(&u, mUnk_5fc4, func_020b4554(&f));
        t = (s32) func_020b4f84(&u, 0);
        mUnk_5fdc[0] = new Obj(32);
        func_0202a088(mUnk_5fdc[0], t, 4, 1);
        for (i = 1; i < 3; i++) {
            mUnk_5fdc[i] = new Obj(*mUnk_5fdc[0]);
        }
    }
    r = -1;
    if (mUnk_60dc != 0) {
        r = func_0208cc4c(this, data_020f398c->mUnk_00[mUnk_60dc].mUnk_00->mUnk_2c->mUnk_08);
    }
    if (r != -1 && mUnk_0014.mUnk_20 == 0 &&
        func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_60d8) == 1) {
        n = func_0202c408(data_020f398c, mUnk_60dc);
        k = 0;
        for (j = 0; j < 3; j++) {
            if (j < n) {
                func_02029f10(mUnk_5fdc[j], (j * 16 + 194) - mUnk_60e8, 88);
                func_0202a148(mUnk_5fdc[j], r);
                func_02029eb4(mUnk_5fdc[j]);
                func_02029f5c(mUnk_5fdc[j], k);
            } else {
                func_02029f5c(mUnk_5fdc[j], 1);
            }
        }
    } else {
        for (j = 0; j < 3; j++) {
            func_02029f5c(mUnk_5fdc[j], 1);
        }
    }
    if (func_02081f78_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

static inline s32 func_02080a50_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_02080a50_inline2() {
    FSFile f;
    u32 n;
    s32 s;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_02080a50_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

static inline void func_02080a50_inline3(Unk020f4fd0 *g) {
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    Unk02096248B *r;
    FSFile f;
    s32 i;
    s32 n;
    s32 s;
    const char *u;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 b = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = b;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_02080a50_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
}

enum Unk02081964A { Unk02081964A_0 };

void func_02081e50(MenuPokemon *a) {
    Unk020b4f84 u;
    FSFile f;
    s32 t;
    s32 m = 1;
    u8 i;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a->mUnk_5fc0 == 0) {
        func_020b45b8(&f, "menu/icon_release.dat");
        a->mUnk_5fc0 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
        func_020b44a0(&f, a->mUnk_5fc0, 0);
        DC_FlushRange(a->mUnk_5fc0, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_5fc0, func_020b4554(&f));
        t = (s32) func_020b4f84(&u, 0);
        a->mUnk_5fc8[0] = new Obj(0);
        func_0202a088(a->mUnk_5fc8[0], t, 2, 1);
        func_02029f5c(a->mUnk_5fc8[0], 0);
        for (i = 1; i < 5; i++) {
            a->mUnk_5fc8[i] = new Obj(*a->mUnk_5fc8[0]);
        }
    }
    func_02081d50(a);
    func_02029f10(a->mUnk_5fc8[3], 29, 23);
    func_0202a148(a->mUnk_5fc8[3], 10);
    func_02029f10(a->mUnk_5fc8[4], 59, 37);
    func_0202a148(a->mUnk_5fc8[4], 11);
    if (func_02080a50_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_02081d50(MenuPokemon *a) {
    UnkStruct_020f18c8 *g;
    s32 t;
    s32 r;
    s32 z;
    s32 d;
    s32 m;
    if (a->mUnk_5fc8[0] != 0) {
        g = data_020f18c8;
        t = func_0208cb8c(a);
        r = t - g->vfunc_114(0);
        z = func_0208cb18(a);
        if (a->mUnk_60d0 != r) {
            a->mUnk_60d0 = r;
            d = r / 10;
            m = r % 10;
            if (d != 0) {
                func_02029f10(a->mUnk_5fc8[0], 7, 12);
                func_0202a148(a->mUnk_5fc8[0], d);
                func_02029f5c(a->mUnk_5fc8[0], 0);
            } else {
                func_02029f5c(a->mUnk_5fc8[0], 1);
            }
            func_02029f10(a->mUnk_5fc8[1], 19, 12);
            func_0202a148(a->mUnk_5fc8[1], m);
            if (r > z) {
                a->mUnk_5fc8[0]->mUnk_2d = 1;
                a->mUnk_5fc8[1]->mUnk_2d = 1;
            } else {
                a->mUnk_5fc8[0]->mUnk_2d = 0;
                a->mUnk_5fc8[1]->mUnk_2d = 0;
            }
        }
        if (a->mUnk_60d4 != z) {
            a->mUnk_60d4 = z;
            func_02029f10(a->mUnk_5fc8[2], 39, 32);
            func_0202a148(a->mUnk_5fc8[2], z);
        }
    }
}

void MenuPokemon::func_v20(s32 a, s32 b) {
    mUnk_60e4 = a;
    mUnk_60e0 = b;
}

enum Unk02081964B { Unk02081964B_0 };

void func_02081c00(MenuPokemon *a) {
    switch (a->mUnk_60ec) {
        case 3:
            a->mUnk_60e8 -= 32;
            if (a->mUnk_60e8 <= 0) {
                a->mUnk_60e8 += 0x200;
            }
            if (a->mUnk_60e8 < 0x100) {
                a->mUnk_60e8 = 0x100;
                a->mUnk_60d8 = a->mUnk_60e0;
                a->mUnk_60dc = a->mUnk_60e4;
                a->mUnk_60e0 = 214;
                a->mUnk_60e4 = 236;
                a->func_v28();
                a->func_v29();
                a->func_v31();
                a->func_v32();
                a->mUnk_60ec = 4;
                a->mUnk_5164.mUnk_0e4c = 3;
                a->mUnk_5164.mUnk_0e50 = 8;
                a->mUnk_5164.mUnk_0e52 = 0;
                func_02065c30(data_020f458c, 16);
            }
            break;
        case 4:
            a->mUnk_60e8 -= 32;
            if (a->mUnk_60e8 < 0) {
                a->mUnk_60e8 = 0;
                a->mUnk_60ec = 0;
            }
            break;
        case 2:
            a->mUnk_60e8 -= 32;
            if (a->mUnk_60e8 <= 0) {
                a->mUnk_60e8 += 0x200;
            }
            if (a->mUnk_60e8 < 0x100) {
                a->mUnk_60e8 = 0x100;
                a->mUnk_60e0 = 214;
                a->mUnk_60e4 = 236;
                a->mUnk_60ec = 1;
            }
            break;
    }
    func_020b66c8(data_020f5008, 128, a->mUnk_60e8 & 0x1ff, 0);
}

void func_02081bc8(MenuPokemon *a, s32 b) {
    a->mUnk_60ec = b;
    a->mUnk_5164.mUnk_0e4c = 4;
    a->mUnk_5164.mUnk_0e50 = 8;
    a->mUnk_5164.mUnk_0e52 = 0;
    func_02065ccc(data_020f458c, 16);
}

s32 func_02081b3c(MenuPokemon *a, s32 b, s32 c) {
    s32 r;
    if (func_0208e8bc(&a->mUnk_5ff0)) {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
            r = func_0208ea70(&a->mUnk_5ff0, b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1 && *OFFSET_PTR(s32, a, 0x605c) == 0) {
            if (func_02001af4(&data_020f1878->mUnk_1c) & 1) {
                return 14;
            }
            if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
                return 15;
            }
        }
    }
    return -1;
}

MenuPokemonTap::MenuPokemonTap(const Unk020737c8D &a, s32 b) : MenuPokemonBase(a) {
    s32 i;
    mUnk_5fc0 = 0;
    mUnk_5fc4 = 0;
    mUnk_5fc8 = 0;
    mUnk_5fd8 = b;
    mUnk_5fdc = 0;
    mUnk_5fe0 = 0;
    mUnk_5fe4 = 0;
    for (i = 0; i < 3; i++) {
        mUnk_5fcc[i] = 0;
    }
    func_02083c0c(&mUnk_514c, 10);
    func_v33();
    func_v34();
    func_v27();
    func_v31();
    func_v32();
    func_0208e818(OFFSET_PTR(UnkStruct_0208e818, this, 0x5164), (s32) data_020ea990[3].mUnk_00);
    func_02029f10(OFFSET_PTR(void, this, 0x5f64), *OFFSET_PTR(s16, this, 0x1c), *OFFSET_PTR(s16, this, 0x1e));
    func_02029f5c(OFFSET_PTR(Obj, this, 0x5f64), 0);
    mUnk_5164.mUnk_0e4c = 3;
    mUnk_5164.mUnk_0e50 = 8;
    mUnk_5164.mUnk_0e52 = 0;
}

MenuPokemonTap::~MenuPokemonTap() {
    s32 i;
    if (mUnk_5fc8 != 0) {
        delete mUnk_5fc8;
    }
    for (i = 0; i < 3; i++) {
        if (mUnk_5fcc[i] != 0) {
            delete mUnk_5fcc[i];
        }
    }
    if (mUnk_5fc0 != 0) {
        func_020b20b0(mUnk_5fc0);
    }
    if (mUnk_5fc4 != 0) {
        func_020b20b0(mUnk_5fc4);
    }
}

void MenuPokemonTap::func_v4() {
    func_0208cca4(this, 0, 1, 10, 0);
    func_02065ccc(data_020f458c, 16);
    if (func_0208e8e8(&mUnk_50d8)) {
        func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
    }
}

s32 MenuPokemonTap::func_v5() {
    if (func_02020278(this) != 0 && func_02020430(this) != 0 && func_0208e8e8(&mUnk_50d8) == 0) {
        return 1;
    }
    return 0;
}

void MenuPokemonTap::func_v10(s32 a) {
    if (func_0208e8e8(&mUnk_50d8)) {
        func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
    }
    mUnk_5148 = -1;
    mUnk_5fbd = 1;
    mUnk_5fe4 = 1;
}

void MenuPokemonTap::func_v11(s32 a, s32 b, s32 c) {
    func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
    mUnk_5fe4 = 0;
}

s32 MenuPokemonTap::func_v26() {
    s32 r;
    switch (mUnk_5fe4) {
        case 0:
            if (func_0208e8e8(&mUnk_50d8) == 0) {
                mUnk_5fbd = 0;
            }
            break;
        case 1:
            if (func_0202025c(this) != 0) {
                if (func_0208e8e8(&mUnk_50d8) == 0) {
                    func_0208ee58(&mUnk_50d8, 15, *OFFSET_PTR(s16, this, 0x18), *OFFSET_PTR(s16, this, 0x1a), 30, 0);
                } else {
                    r = func_020807f4(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                    switch (r) {
                        case 14:
                            mUnk_5148 = 0;
                            OFFSET_PTR(Unk02022808G, this, 4)->vfunc_08(36);
                            func_0208e938(&mUnk_50d8, (s8) (u8) r, 6, 6, 2, 10, 5);
                            func_0208cca4(this, 0, 1, 10, 0);
                            data_020f18c8->vfunc_35(0);
                            data_020f4724->mUnk_2dc = 1;
                            mUnk_5fe4 = 2;
                            break;
                        case 15:
                            mUnk_5148 = 1;
                            OFFSET_PTR(Unk02022808G, this, 4)->vfunc_08(37);
                            func_0208e938(&mUnk_50d8, (s8) (u8) r, 6, 6, 2, 10, 5);
                            func_0208cca4(this, 0, 1, 10, 0);
                            mUnk_5fe4 = 2;
                            break;
                    }
                }
            }
            break;
        case 2:
            if (func_0208e8e8(&mUnk_50d8) == 0) {
                mUnk_5fbd = 0;
                mUnk_5fe4 = 3;
            }
            break;
        case 3:
            if (func_v5() != 0) {
                mUnk_0014.mUnk_08 = 24;
                mUnk_0014.mUnk_0a = -32;
                return 2;
            }
            break;
    }
    return mUnk_5fd8;
}

void MenuPokemonTap::func_v27() {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020eb2a0);
    mUnk_502c = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_502c, 0);
    DC_FlushRange(mUnk_502c, func_020b4554(&f));
    func_020b5148(&u, mUnk_502c, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2b8);
    func_0202b6f4((Unk0202ba08 *) &mUnk_5060, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_5060, OFFSET_PTR(void, this, 0x3028));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5060, 4, 0x4000, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_5060, (Unk0202ba08B *) q, 4, 0, 0);
    func_020b45b8(&f, data_020eb158);
    mUnk_5030 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_5030, 0);
    DC_FlushRange(mUnk_5030, func_020b4554(&f));
    func_020b5148(&u, mUnk_5030, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb300);
    ((Unk0202ba08B *) q)->mUnk_04->mUnk_04 = 0xfa0;
    func_0202b6f4((Unk0202ba08 *) &mUnk_5088, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_5088, OFFSET_PTR(void, this, 0x3828));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5088, 5, 0x3c00, 0x40, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_5088, (Unk0202ba08B *) q, 5, 0, 0);
    func_020b45b8(&f, data_020eb2d8);
    mUnk_5034 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_5034, 0);
    DC_FlushRange(mUnk_5034, func_020b4554(&f));
    func_020b5148(&u, mUnk_5034, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2f0);
    func_0202b6f4((Unk0202ba08 *) &mUnk_50b0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_50b0, OFFSET_PTR(void, this, 0x4828));
    func_0202b5c8((Unk0202ba08 *) &mUnk_50b0, 6, 0x400, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_50b0, (Unk0202ba08B *) q, 6, 0, 0);
    if (func_02080a50_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuPokemonTap::func_v28() {
    u16 *r = (u16 *) func_020b20e8(200);
    s32 e = func_02083be0(&mUnk_514c, mUnk_5fdc);
    Unk020f4fd0 *g;
    Unk02081964B k;
    u16 *t;
    s32 z;
    func_02096610(&mUnk_2804, 16, 2, (u32 *) &mUnk_0044);
    g = data_020f4fd0;
    func_02080a50_inline3(g);
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    func_020965f8(&mUnk_2804, 2, 0);
    func_020965e8(&mUnk_2804, 0, 3);
    z = func_02090248(0, r, 0xd40073, 0);
    if (mUnk_0014.mUnk_20 == 0) {
        func_020901d4(func_02090248(z, r, 0xd4007e, 0), r, e, 3, 1, 1);
    } else {
        func_02090248(z, r, 0xd40070, 1);
    }
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, r);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0xfa0, mUnk_2804.mUnk_08);
    func_02096610(&mUnk_2804, 16, 2, (u32 *) &mUnk_0044 + 0x100);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40079));
    mUnk_2804.mUnk_0b = 75;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_5fdc) == 1 &&
        mUnk_0014.mUnk_20 == 0) {
        k = (Unk02081964B) mUnk_5fe0;
        func_020965c8(&mUnk_2804,
                      func_02097f74(data_020f474c, 22, data_020e94d0[data_020f398c->mUnk_00[k].mUnk_00->mUnk_02]));
    } else {
        func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40070));
    }
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x13a0, mUnk_2804.mUnk_08);
    func_02096610(&mUnk_2804, 16, 2, (u32 *) &mUnk_0044 + 0x200);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40075));
    if (func_02019250((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_5fdc) == 1 ||
        mUnk_0014.mUnk_20 == 1) {
        mUnk_2804.mUnk_0b = 75;
        func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40070));
    } else {
        k = (Unk02081964B) mUnk_5fe0;
        if (data_020f398c->mUnk_00[k].mUnk_00->mUnk_2c->mUnk_08 == 0) {
            mUnk_2804.mUnk_0b = 75;
            func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40056));
        }
    }
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x17a0, mUnk_2804.mUnk_08);
    func_02096610(&mUnk_2804, 16, 2, (u32 *) &mUnk_0044 + 0x300);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40076));
    mUnk_2804.mUnk_0b = 75;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_5fdc) == 1 &&
        mUnk_0014.mUnk_20 == 0) {
        k = (Unk02081964B) mUnk_5fe0;
        func_02090248(0, r, data_020e9560[data_020f398c->mUnk_00[k].mUnk_00->mUnk_30->mUnk_0c], 1);
        func_020965c8(&mUnk_2804, r);
    } else {
        func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40070));
    }
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x1ba0, mUnk_2804.mUnk_08);
    func_02096610(&mUnk_2804, 10, 2, (u32 *) &mUnk_0044 + 0x400);
    if (mUnk_0014.mUnk_20 == 0) {
        t = func_02098000(data_020f474c, (u16) mUnk_5fdc, 0);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40070);
    }
    func_02096524(&mUnk_2804);
    func_02096594(&mUnk_2804, t);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x1fa0, mUnk_2804.mUnk_08);
    func_020b20b0(r);
}

void MenuPokemonTap::func_v29() {
    u16 *b = (u16 *) func_020b20e8(200);
    u32 *p;
    u16 *t;
    s32 r;
    s32 q;
    Unk020f4fd0 *g;
    func_02096610(&mUnk_2804, 15, 2, &mUnk_11d0 + 0x3d);
    func_02096524(&mUnk_2804);
    t = func_02097f74(data_020f474c, 22, 0xd40014);
    func_020965c8(&mUnk_2804, t);
    r = func_0208cc18(this, 0, b);
    r = func_02090248(r, b, 0xd40015, 0);
    func_02090248(func_020901d4(r, b, func_0208cb18(this), 1, 0, 0), b, 0xd40016, 1);
    mUnk_2804.mUnk_0b = 80;
    func_020965c8(&mUnk_2804, b);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    r = mUnk_2804.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 32;
    func_020b6674(data_020f5008, 111, (s32) mUnk_2804.mUnk_04, q, r);
    p = &mUnk_11d0 + 0x3d;
    func_02096610(&mUnk_2804, 28, 5, p + 0xf0);
    g = data_020f4fd0;
    func_02080a50_inline3(g);
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_5fdc) == 1 &&
        mUnk_0014.mUnk_20 == 0) {
        t = func_02097f74(data_020f474c, 20, mUnk_5fdc);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40070);
    }
    func_020965f8(&mUnk_2804, 2, 3);
    func_020965e8(&mUnk_2804, 0, 5);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, t);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    r = mUnk_2804.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 0x3e0;
    func_020b6674(data_020f5008, 111, (s32) mUnk_2804.mUnk_04, q, r);
    func_020b20b0(b);
}

void MenuPokemonTap::func_v32() {
    if (mUnk_0014.mUnk_20 != 0) {
        func_0207018c(data_020f4724, 1);
        func_02029f5c(mUnk_5fc8, 0);
    } else {
        func_02070578(data_020f4724, mUnk_5fdc, 0);
        func_02029f5c(mUnk_5fc8, 1);
    }
}

void MenuPokemonTap::func_v31() {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    s32 k = 0;
    s32 n;
    s32 e;
    s32 i;
    u8 j;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_5fc4 == 0) {
        func_020b45b8(&f, data_020eb218);
        mUnk_5fc4 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
        func_020b44a0(&f, mUnk_5fc4, 0);
        DC_FlushRange(mUnk_5fc4, func_020b4554(&f));
        func_020b5148(&u, mUnk_5fc4, func_020b4554(&f));
        q = func_020b4f84(&u, 0);
        mUnk_5fcc[0] = new Obj(32);
        func_0202a088(mUnk_5fcc[0], (s32) q, 4, 1);
        for (j = 1; j < 3; j++) {
            mUnk_5fcc[j] = new Obj(*mUnk_5fcc[0]);
        }
    }
    Unk02081964A h = (Unk02081964A) mUnk_5fe0;
    e = func_0208cc4c(this, data_020f398c->mUnk_00[h].mUnk_00->mUnk_2c->mUnk_08);
    if (e != -1 && mUnk_0014.mUnk_20 == 0 &&
        func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_5fdc) == 1) {
        n = func_0202c408(data_020f398c, mUnk_5fe0);
        for (i = 0; i < 3; i++) {
            if (i < n) {
                func_02029f10(mUnk_5fcc[i], i * 16 + 194, 88);
                func_0202a148(mUnk_5fcc[i], e);
                func_02029eb4(mUnk_5fcc[i]);
                func_02029f5c(mUnk_5fcc[i], k);
            } else {
                func_02029f5c(mUnk_5fcc[i], 1);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            func_02029f5c(mUnk_5fcc[i], 1);
        }
    }
    if (mUnk_5fc0 == 0) {
        func_020b45b8(&f, "menu/icon_unknown.dat");
        mUnk_5fc0 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
        func_020b44a0(&f, mUnk_5fc0, 0);
        DC_FlushRange(mUnk_5fc0, func_020b4554(&f));
        func_020b5148(&u, mUnk_5fc0, func_020b4554(&f));
        q = func_020b4f84(&u, 0);
        mUnk_5fc8 = new Obj(32);
        func_0202a088(mUnk_5fc8, (s32) q, 1, 1);
        func_02029eb4(mUnk_5fc8);
        func_02029ee4(mUnk_5fc8, 1);
        func_02029f10(mUnk_5fc8, 0, 210);
        func_02029f5c(mUnk_5fc8, 1);
    }
    if (func_02080a50_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

inline void *operator new(unsigned long a, Unk02096248B *b) {
    return b;
}

static inline s32 func_0207f60c_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_0207f60c_inline2() {
    FSFile f;
    u32 n;
    s32 s;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_0207f60c_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

enum Unk0207fbd0A { Unk0207fbd0A_0 };
enum Unk0207fbd0B { Unk0207fbd0B_0 };
enum Unk0207fbd0C { Unk0207fbd0C_0 };

void MenuPokemonTap::func_v30() {
    u8 i;
    s32 e;
    Unk0207fe9cA v;
    for (i = 0; i < 3; i++) {
        if (mUnk_5fcc[i] != 0) {
            func_02029f10(mUnk_5fcc[i], i * 16 + 194, 88);
        }
    }
    e = func_02083be0(&mUnk_514c, *OFFSET_PTR(s32, this, 0x20));
    if (e != -1) {
        v = (*OFFSET_PTR(Unk0207fe9cA *, this, 0x5150))[e];
        func_020701d0(data_020f4724, (v.mUnk_00[5] + 67) & 0x1ff, v.mUnk_00[6] + 114);
    } else {
        func_020701d0(data_020f4724, 67, 114);
    }
    if (mUnk_5fc8 != 0) {
        func_02029f10(mUnk_5fc8, 65, 80);
    }
}

void MenuPokemonTap::func_v33() {
    s32 n;
    s32 i;
    s32 k;
    func_0208c9d4(this, 0);
    if (mUnk_5fd8 == 14) {
        n = func_0201795c(data_020f18ac->mUnk_60dc);
        for (i = 0; i < n; i++) {
            if (func_0201795c(data_020f18ac->mUnk_60dc) != 0) {
                k = *OFFSET_PTR(s32, OFFSET_PTR(u8, data_020f18ac, mUnk_0040 * 0x68), 0x6134);
            } else {
                k = 0;
            }
            if (*OFFSET_PTR(s32, this, 0x20) == data_020f398c->mUnk_00[k].mUnk_00->mUnk_22) {
                break;
            }
            func_0208c9d4(this, 1);
        }
        if (func_0201795c(data_020f18ac->mUnk_60dc) != 0) {
            k = *OFFSET_PTR(s32, OFFSET_PTR(u8, data_020f18ac, mUnk_0040 * 0x68), 0x6134);
        } else {
            k = 0;
        }
        mUnk_5fdc = data_020f398c->mUnk_00[k].mUnk_00->mUnk_22;
    } else {
        mUnk_5fdc = *OFFSET_PTR(s32, this, 0x20);
    }
}

void MenuPokemonTap::func_v34() {
    s32 v;
    if (mUnk_5fd8 == 14) {
        if (func_0201795c(data_020f18ac->mUnk_60dc) != 0) {
            v = *OFFSET_PTR(s32, OFFSET_PTR(u8, data_020f18ac, mUnk_0040 * 0x68), 0x6134);
        } else {
            v = 0;
        }
        mUnk_5fe0 = v;
    } else {
        mUnk_5fe0 = *OFFSET_PTR(s32, this, 0x24);
    }
}

s32 func_020807f4(MenuPokemonTap *a, s32 b, s32 c) {
    s32 r;
    if (func_0208e8bc(&a->mUnk_50d8)) {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
            r = func_0208ea70(&a->mUnk_50d8, b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1 && *OFFSET_PTR(s32, a, 0x5144) == 0) {
            if (func_02001af4(&data_020f1878->mUnk_1c) & 1) {
                return 14;
            }
            if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
                return 15;
            }
        }
    }
    return -1;
}

MenuPokemonNewEntry::MenuPokemonNewEntry(const Unk020737c8D &a) : MenuPokemonBase(a) {
    s32 i;
    mUnk_5fc0 = 0;
    for (i = 0; i < 3; i++) {
        mUnk_5fc4[i] = 0;
    }
    func_02083c0c(&mUnk_514c, 10);
    func_v27();
    func_v31();
    func_v32();
    func_0208e818(OFFSET_PTR(UnkStruct_0208e818, this, 0x5164), (s32) data_020ea990[3].mUnk_00);
    func_02029f10(OFFSET_PTR(void, this, 0x5f64), *OFFSET_PTR(s16, this, 0x1c), *OFFSET_PTR(s16, this, 0x1e));
    func_02029f5c(OFFSET_PTR(Obj, this, 0x5f64), 0);
    mUnk_5164.mUnk_0e4c = 3;
    mUnk_5164.mUnk_0e50 = 8;
    mUnk_5164.mUnk_0e52 = 0;
}

enum Unk020806b0A { Unk020806b0A_0 };

MenuPokemonNewEntry::~MenuPokemonNewEntry() {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (mUnk_5fc4[i] != 0) {
            delete mUnk_5fc4[i];
        }
    }
    if (mUnk_5fc0 != 0) {
        func_020b20b0(mUnk_5fc0);
    }
}

void MenuPokemonNewEntry::func_v27() {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020eb2a0);
    mUnk_502c = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_502c, 0);
    DC_FlushRange(mUnk_502c, func_020b4554(&f));
    func_020b5148(&u, mUnk_502c, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2b8);
    func_0202b6f4((Unk0202ba08 *) &mUnk_5060, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_5060, OFFSET_PTR(void, this, 0x3028));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5060, 4, 0x4000, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_5060, (Unk0202ba08B *) q, 4, 0, 0);
    func_020b45b8(&f, data_020eb158);
    mUnk_5030 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_5030, 0);
    DC_FlushRange(mUnk_5030, func_020b4554(&f));
    func_020b5148(&u, mUnk_5030, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb300);
    ((Unk0202ba08B *) q)->mUnk_04->mUnk_04 = 0xfa0;
    func_0202b6f4((Unk0202ba08 *) &mUnk_5088, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_5088, OFFSET_PTR(void, this, 0x3828));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5088, 5, 0x3c00, 0x40, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_5088, (Unk0202ba08B *) q, 5, 0, 0);
    func_020b45b8(&f, data_020eb2d8);
    mUnk_5034 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_5034, 0);
    DC_FlushRange(mUnk_5034, func_020b4554(&f));
    func_020b5148(&u, mUnk_5034, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2f0);
    func_0202b6f4((Unk0202ba08 *) &mUnk_50b0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_50b0, OFFSET_PTR(void, this, 0x4828));
    func_0202b5c8((Unk0202ba08 *) &mUnk_50b0, 6, 0x400, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_50b0, (Unk0202ba08B *) q, 6, 0, 0);
    if (func_0207f60c_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuPokemonNewEntry::func_v28() {
    u16 *r = (u16 *) func_020b20e8(200);
    s32 e = func_02083be0(&mUnk_514c, *OFFSET_PTR(s32, this, 0x20));
    Unk020f4fd0 *g;
    func_02096610(&mUnk_2804, 16, 2, (u32 *) &mUnk_0044);
    g = func_0207f60c_inline2();
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    func_020965f8(&mUnk_2804, 2, 0);
    func_020965e8(&mUnk_2804, 0, 3);
    func_020901d4(func_02090248(func_02090248(0, r, 0xd40073, 0), r, 0xd4007e, 0), r, e, 3, 1, 1);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, r);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0xfa0, mUnk_2804.mUnk_08);
    func_02096610(&mUnk_2804, 16, 2, (u32 *) &mUnk_0044 + 0x100);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40079));
    mUnk_2804.mUnk_0b = 75;
    Unk0207f60cA l = (Unk0207f60cA) *OFFSET_PTR(s32, this, 0x24);
    func_020965c8(&mUnk_2804,
                  func_02097f74(data_020f474c, 22, data_020e94d0[data_020f398c->mUnk_00[l].mUnk_00->mUnk_02]));
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x13a0, mUnk_2804.mUnk_08);
    mUnk_2804.mUnk_00 &= ~2;
    func_02096608(&mUnk_2804, 2, 3, 1);
    func_02096610(&mUnk_2804, 16, 2, (u32 *) &mUnk_0044 + 0x200);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40075));
    Unk0207f60cA m = (Unk0207f60cA) *OFFSET_PTR(s32, this, 0x24);
    if (data_020f398c->mUnk_00[m].mUnk_00->mUnk_2c->mUnk_08 == 0) {
        mUnk_2804.mUnk_0b = 75;
        func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40056));
    }
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x17a0, mUnk_2804.mUnk_08);
    func_02096610(&mUnk_2804, 16, 2, (u32 *) &mUnk_0044 + 0x300);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40076));
    Unk0207f60cA n = (Unk0207f60cA) *OFFSET_PTR(s32, this, 0x24);
    func_02090248(0, r, data_020e9560[data_020f398c->mUnk_00[n].mUnk_00->mUnk_30->mUnk_0c], 1);
    mUnk_2804.mUnk_0b = 75;
    func_020965c8(&mUnk_2804, r);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x1ba0, mUnk_2804.mUnk_08);
    func_02096610(&mUnk_2804, 10, 2, (u32 *) &mUnk_0044 + 0x400);
    func_02096524(&mUnk_2804);
    func_02096594(&mUnk_2804, func_02098000(data_020f474c, *OFFSET_PTR(s32, this, 0x20), 0));
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x1fa0, mUnk_2804.mUnk_08);
    func_020b20b0(r);
}

void MenuPokemonNewEntry::func_v29() {
    u16 *r = (u16 *) func_020b20e8(200);
    u32 *w;
    u16 v;
    s32 q;
    u32 *p;
    func_02096610(&mUnk_2804, 15, 2, &mUnk_11d0 + 0x3d);
    func_02096608(&mUnk_2804, 2, 4, 1);
    mUnk_2804.mUnk_00 &= ~2;
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd4007f));
    func_020901d4(0, r, *OFFSET_PTR(s32, this, 0x515c), 3, 0, 1);
    mUnk_2804.mUnk_0b = 95;
    func_020965c8(&mUnk_2804, r);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    w = mUnk_2804.mUnk_04;
    v = mUnk_2804.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 0x20;
    func_020b6674(data_020f5008, 111, (s32) w, q, v);
    p = &mUnk_11d0 + 0x3d;
    func_02096610(&mUnk_2804, 28, 5, p + 0xf0);
    u16 *t = func_02097f74(data_020f474c, 20, *OFFSET_PTR(s32, this, 0x20));
    func_020965f8(&mUnk_2804, 2, 3);
    func_020965e8(&mUnk_2804, 0, 5);
    func_02096608(&mUnk_2804, 2, 4, 1);
    mUnk_2804.mUnk_00 &= ~2;
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, t);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    w = mUnk_2804.mUnk_04;
    v = mUnk_2804.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 0x3e0;
    func_020b6674(data_020f5008, 111, (s32) w, q, v);
    func_020b20b0(r);
}

void MenuPokemonNewEntry::func_v30() {
    u8 i;
    s32 e;
    Unk0207fe9cA v;
    for (i = 0; i < 3; i++) {
        if (mUnk_5fc4[i] != 0) {
            func_02029f10(mUnk_5fc4[i], i * 16 + 194, 88);
        }
    }
    e = func_02083be0(&mUnk_514c, *OFFSET_PTR(s32, this, 0x20));
    if (e != -1) {
        v = (*OFFSET_PTR(Unk0207fe9cA *, this, 0x5150))[e];
        func_020701d0(data_020f4724, (v.mUnk_00[5] + 67) & 0x1ff, v.mUnk_00[6] + 114);
    } else {
        func_020701d0(data_020f4724, 67, 114);
    }
}

void MenuPokemonNewEntry::func_v32() {
    func_02070578(data_020f4724, *OFFSET_PTR(s32, this, 0x20), 0);
}

void MenuPokemonNewEntry::func_v31() {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    s32 n;
    s32 e;
    s32 i;
    u8 j;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_5fc0 == 0) {
        func_020b45b8(&f, data_020eb218);
        mUnk_5fc0 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
        func_020b44a0(&f, mUnk_5fc0, 0);
        DC_FlushRange(mUnk_5fc0, func_020b4554(&f));
        func_020b5148(&u, mUnk_5fc0, func_020b4554(&f));
        q = func_020b4f84(&u, 0);
        mUnk_5fc4[0] = new Obj(32);
        func_0202a088(mUnk_5fc4[0], (s32) q, 4, 1);
        for (j = 1; j < 3; j++) {
            mUnk_5fc4[j] = new Obj(*mUnk_5fc4[0]);
        }
    }
    Unk020806b0A k = (Unk020806b0A) *OFFSET_PTR(s32, this, 0x24);
    e = func_0208cc4c(this, data_020f398c->mUnk_00[(s32) k].mUnk_00->mUnk_2c->mUnk_08);
    i = 0;
    if (e != -1) {
        n = func_0202c408(data_020f398c, *OFFSET_PTR(s32, this, 0x24));
        for (i = 0; i < 3; i++) {
            if (i < n) {
                func_02029f10(mUnk_5fc4[i], i * 16 + 194, 88);
                func_0202a148(mUnk_5fc4[i], e);
                func_02029eb4(mUnk_5fc4[i]);
                func_02029f5c(mUnk_5fc4[i], 0);
            } else {
                func_02029f5c(mUnk_5fc4[i], 1);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            func_02029f5c(mUnk_5fc4[i], 1);
        }
    }
    if (func_0207f60c_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

MenuYakumono::MenuYakumono(const Unk020737c8D &a) : MenuPokemonBase(a) {
    s32 i;
    mUnk_5fc0 = 0;
    for (i = 0; i < 12; i++) {
        mUnk_5fc4[i] = 0;
    }
    func_02083c0c(&mUnk_514c, 12);
    func_v27();
    func_v31();
    func_v32();
    func_0208e818(OFFSET_PTR(UnkStruct_0208e818, this, 0x5164), (s32) data_020ea990[3].mUnk_00);
    func_02029f10(OFFSET_PTR(void, this, 0x5f64), *OFFSET_PTR(s16, this, 0x1c), *OFFSET_PTR(s16, this, 0x1e));
    func_02029f5c(OFFSET_PTR(Obj, this, 0x5f64), 0);
    mUnk_5164.mUnk_0e4c = 3;
    mUnk_5164.mUnk_0e50 = 8;
    mUnk_5164.mUnk_0e52 = 0;
}

MenuYakumono::~MenuYakumono() {
    s32 i;
    for (i = 0; i < 12; i++) {
        if (mUnk_5fc4[i] != 0) {
            delete mUnk_5fc4[i];
        }
    }
    if (mUnk_5fc0 != 0) {
        func_020b20b0(mUnk_5fc0);
    }
}

s32 MenuYakumono::func_v26() {
    s32 r;
    if (func_0208e8e8(&mUnk_50d8)) {
        r = func_0207efd0(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
        switch (r) {
            case 14:
                mUnk_5148 = 0;
                OFFSET_PTR(Unk02022808G, this, 4)->vfunc_08(36);
                func_0208e938(&mUnk_50d8, (s8) (u8) r, 6, 6, 2, 10, 5);
                break;
            case 15:
                mUnk_5148 = 1;
                OFFSET_PTR(Unk02022808G, this, 4)->vfunc_08(37);
                func_0208e938(&mUnk_50d8, (s8) (u8) r, 6, 6, 2, 10, 5);
                break;
        }
    } else {
        mUnk_5fbd = 0;
    }
    return 19;
}

void MenuYakumono::func_v27() {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020eb2a0);
    mUnk_502c = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_502c, 0);
    DC_FlushRange(mUnk_502c, func_020b4554(&f));
    func_020b5148(&u, mUnk_502c, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2b8);
    func_0202b6f4((Unk0202ba08 *) &mUnk_5060, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_5060, OFFSET_PTR(void, this, 0x3028));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5060, 4, 0x4000, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_5060, (Unk0202ba08B *) q, 4, 0, 0);
    func_020b45b8(&f, data_020eb170);
    mUnk_5030 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_5030, 0);
    DC_FlushRange(mUnk_5030, func_020b4554(&f));
    func_020b5148(&u, mUnk_5030, func_020b4554(&f));
    q = func_020b4fb0(&u, "menu_yakuDesc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_5088, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_5088, OFFSET_PTR(void, this, 0x3828));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5088, 5, 0x3c00, 0x40, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_5088, (Unk0202ba08B *) q, 5, 0, 0);
    func_020b45b8(&f, data_020eb2d8);
    mUnk_5034 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_5034, 0);
    DC_FlushRange(mUnk_5034, func_020b4554(&f));
    func_020b5148(&u, mUnk_5034, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2f0);
    func_0202b6f4((Unk0202ba08 *) &mUnk_50b0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_50b0, OFFSET_PTR(void, this, 0x4828));
    func_0202b5c8((Unk0202ba08 *) &mUnk_50b0, 6, 0x400, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_50b0, (Unk0202ba08B *) q, 6, 0, 0);
    if (func_0207f60c_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuYakumono::func_v28() {
    Unk020f4fd0 *g;
    func_02096610(&mUnk_2804, 14, 4, (u32 *) &mUnk_0044);
    g = func_0207f60c_inline2();
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 1, 14, 15);
    mUnk_2804.mUnk_00 &= ~2;
    func_020965f8(&mUnk_2804, 2, 0);
    func_020965e8(&mUnk_2804, 0, 3);
    func_02096524(&mUnk_2804);
    func_02096594(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40004));
    func_020964f8(&mUnk_2804);
    func_02096594(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40005));
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    Unk0207fbd0A t = (Unk0207fbd0A) mUnk_2804.mUnk_08;
    u32 w = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5088)) + 0x1560;
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, w, (u16) t);
    func_02096610(&mUnk_2804, 13, 2, (u32 *) &mUnk_0044 + 0x1c0);
    g = func_0207f60c_inline2();
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    func_020965f8(&mUnk_2804, 2, 0);
    func_020965e8(&mUnk_2804, 0, 3);
    func_02096524(&mUnk_2804);
    Unk0207fbd0C k = (Unk0207fbd0C) *OFFSET_PTR(s32, this, 0x20);
    func_02096594(&mUnk_2804, func_02097f74(data_020f474c, 1, data_020f4734->mUnk_04[(s32) k].mUnk_04));
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    Unk0207fbd0B t2 = (Unk0207fbd0B) mUnk_2804.mUnk_08;
    u32 w2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5088)) + 0x1c60;
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, w2, (u16) t2);
}

static inline u32 func_0207e270_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_0207e270_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_0207e270_inline3() {
    FSFile f;
    u32 n;
    s32 s;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_0207e270_inline2(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

void MenuYakumono::func_v29() {
    Unk020f4fd0 *g;
    u32 *w;
    u16 v;
    u16 *t;
    u32 *x;
    Unk0207e270C *p = func_0207e270_inline5(*OFFSET_PTR(s32, this, 0x14));
    func_02096610(&mUnk_2804, 15, 2, OFFSET_PTR(u32, this, 0x12c4));
    g = func_0207e270_inline3();
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    t = func_02097f74(data_020f474c, 5, p->mUnk_04);
    func_020965f8(&mUnk_2804, 2, 0);
    func_020965e8(&mUnk_2804, 0, 3);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, t);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    w = mUnk_2804.mUnk_04;
    v = mUnk_2804.mUnk_08;
    func_0207e270_inline4((s32) w, v, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 0x20);
    x = (u32 *) ((u32) this + 0x12c4);
    func_02096610(&mUnk_2804, 28, 5, x + 0xf0);
    g = func_0207e270_inline3();
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    func_020965f8(&mUnk_2804, 2, 3);
    func_020965e8(&mUnk_2804, 0, 5);
    func_02096524(&mUnk_2804);
    Unk0207e270E n = *OFFSET_PTR(Unk0207e270E, this, 0x20);
    t = func_02097f74(data_020f474c, 2, data_020f4734->mUnk_04[n].mUnk_1c);
    func_020965c8(&mUnk_2804, t);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    w = mUnk_2804.mUnk_04;
    v = mUnk_2804.mUnk_08;
    func_0207e270_inline4((s32) w, v, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 0x3e0);
}

void MenuYakumono::func_v30() {
    s32 i;
    s32 e;
    Unk0207e270A v;
    for (i = 0; i < 3; i++) {
        if (mUnk_5fc4[i] != 0) {
            func_02029f10(mUnk_5fc4[i], i * 30 + 154, 95);
        }
    }
    e = func_02083bac(&mUnk_514c, *OFFSET_PTR(s32, this, 0x20));
    if (e != -1) {
        v = (*OFFSET_PTR(Unk0207e270A *, this, 0x5154))[e];
        func_020701d0(data_020f4724, (v.mUnk_00[2] + 63) & 0x1ff, v.mUnk_00[3] + 106);
    } else {
        func_020701d0(data_020f4724, 63, 106);
    }
}

void MenuYakumono::func_v32() {
    func_02070208(data_020f4724, *OFFSET_PTR(s32, this, 0x20), 0);
}

void MenuYakumono::func_v31() {
    Unk020b4f84 u;
    FSFile f;
    Unk0207e270B v;
    u8 w[4];
    u8 *q;
    s32 m = 1;
    s32 i;
    s32 j;
    s32 e;
    u8 x;
    u8 y;
    func_020b5124(&u);
    func_020cbe2c(&f);
    v = data_020de488;
    __clear(w, 4);
    i = 0;
    for (; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            x = func_0207e270_inline6(*OFFSET_PTR(Unk0207e270E, this, 0x20))->mUnk_20[i].mUnk_04[j].mUnk_00;
            y = func_0207e270_inline6(*OFFSET_PTR(Unk0207e270E, this, 0x20))->mUnk_20[i].mUnk_04[j].mUnk_01;
            if (x != 0) {
                for (s32 k = 0; k < 4; k++) {
                    if (v.mUnk_00[k] == 50) {
                        v.mUnk_00[k] = x;
                        w[k] = y;
                        break;
                    } else if (v.mUnk_00[k] == x) {
                        if (w[k] > y) {
                            w[k] = y;
                        }
                        break;
                    }
                }
            }
        }
    }
    if (mUnk_5fc0 == 0) {
        func_020b45b8(&f, data_020eb218);
        mUnk_5fc0 = func_020b20e8(func_0207e270_inline(&f, m));
        func_020b44a0(&f, mUnk_5fc0, 0);
        DC_FlushRange(mUnk_5fc0, func_020b4554(&f));
        func_020b5148(&u, mUnk_5fc0, func_020b4554(&f));
        q = func_020b4f84(&u, 0);
        mUnk_5fc4[0] = new (::operator new(0x4c)) Obj(32);
        func_0202a088(mUnk_5fc4[0], (s32) q, 4, 1);
        func_02029eb4(mUnk_5fc4[0]);
        for (i = 1; i < 12; i++) {
            mUnk_5fc4[i] = new (::operator new(0x4c)) Obj(*mUnk_5fc4[0]);
        }
    }
    for (i = 0; i < 4; i++) {
        e = func_0208cc4c(this, v.mUnk_00[i]);
        for (j = 0; j < 3; j++) {
            if (e != -1 && v.mUnk_00[i] != 50 && j < w[i]) {
                func_02029f10(mUnk_5fc4[j + i * 3], j * 30 + 154, 95);
                func_0202a148(mUnk_5fc4[j + i * 3], e);
                func_02029f5c(mUnk_5fc4[j + i * 3], 0);
            } else {
                func_02029f5c(mUnk_5fc4[j + i * 3], 1);
            }
        }
    }
    if (func_0207e270_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

s32 func_0207efd0(MenuPokemonBase *a, u16 b, u16 c) {
    if (func_0208e8bc(&a->mUnk_50d8) != 0) {
        u8 r;
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            r = func_0208ea70(&a->mUnk_50d8, b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1) {
            if (a->mUnk_50d8.mUnk_6c == 0) {
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 1) != 0) {
                    return 14;
                }
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                    return 15;
                }
            }
        }
    }
    return -1;
}

MenuFile::MenuFile(const Unk020737c8D &a)
    : MenuBase(a), mUnk_6fb4(0), mUnk_6fb8(0), mUnk_6fbc(0), mUnk_6fc0(0), mUnk_6fc4(0), mUnk_6fec(0), mUnk_7014(0),
      mUnk_703c(0) {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    s32 i;
    mUnk_7fc0 = 0;
    mUnk_7fc4 = 0;
    mUnk_7fc6 = 0;
    mUnk_7fc8 = 60;
    mUnk_8178 = 1;
    mUnk_817c = 46;
    mUnk_8180 = 1;
    mUnk_8184 = 1;
    mUnk_8188 = 0;
    mUnk_818c = 1;
    mUnk_8190 = 0;
    mUnk_8194 = 0;
    mUnk_8198 = -1;
    mUnk_819c = -1;
    mUnk_81a0 = 0;
    mUnk_81a2 = 0;
    mUnk_81a4 = 0;
    mUnk_81a5 = 0;
    mUnk_81a6 = 0;
    mUnk_81a7 = 0;
    mUnk_81a8 = 2;
    mUnk_81a9 = 0;
    mUnk_81aa = 0;
    mUnk_81ab = 0;
    mUnk_81ac = 0;
    mUnk_81ad = 0;
    mUnk_81ae = 0;
    mUnk_81af = 1;
    mUnk_81b0 = 0;
    func_020b5124(&u);
    func_020cbe2c(&f);
    mUnk_8178 = data_020f4724->mUnk_2d4;
    mUnk_817c = data_020f4724->mUnk_2d8;
    func_02083c0c(&mUnk_7150, 10);
    func_0207a9a0();
    func_020200cc(this, 31);
    func_020b45b8(&f, data_020eb2a0);
    mUnk_6fc0 = func_020b20e8(func_0207e270_inline(&f, m));
    func_020b44a0(&f, mUnk_6fc0, 0);
    DC_FlushRange(mUnk_6fc0, func_020b4554(&f));
    func_020b5148(&u, mUnk_6fc0, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2b8);
    func_0202b6f4(OFFSET_PTR(Unk0202ba08, this, 0x703c), 0x400);
    func_0202b688(OFFSET_PTR(Unk0202ba08, this, 0x703c), OFFSET_PTR(void, this, 0x57b4));
    func_0202b5c8(OFFSET_PTR(Unk0202ba08, this, 0x703c), 4, 0x4000, 32, 0x400);
    func_0202b708(OFFSET_PTR(Unk0202ba08, this, 0x703c), (Unk0202ba08B *) q, 4, 0, 0);
    mUnk_6fbc = 0;
    func_02079dd8();
    func_020b45b8(&f, data_020eb218);
    mUnk_7078 = func_020b20e8(func_0207e270_inline(&f, m));
    func_020b44a0(&f, mUnk_7078, 0);
    DC_FlushRange(mUnk_7078, func_020b4554(&f));
    func_020b5148(&u, mUnk_7078, func_020b4554(&f));
    q = func_020b4f84(&u, 0);
    mUnk_7144[0] = new (::operator new(0x4c)) Obj(32);
    func_0202a088(mUnk_7144[0], (s32) q, 4, 1);
    func_02029f5c(mUnk_7144[0], 1);
    for (i = 1; i < 3; i++) {
        mUnk_7144[i] = new (::operator new(0x4c)) Obj(*mUnk_7144[0]);
        func_02029f5c(mUnk_7144[i], 1);
    }
    func_02078ac0();
    func_020789b4();
    func_02078b74();
    func_0201d5e0(*this, 2);
    func_0208e818(&mUnk_7168, (s32) data_020ea990[10].mUnk_00);
    func_02029f10(OFFSET_PTR(Obj, this, 0x7f68), 24, -32);
    mUnk_7168.mUnk_0e50 = 4;
    mUnk_7168.mUnk_0e52 = 0;
    func_02029f5c(OFFSET_PTR(Obj, this, 0x7f68), 0);
    mUnk_7168.mUnk_0e4c = 3;
    func_0207dae0();
    ((ModeMgr *) data_020f18c8)->func_0201e7f8(0, 0);
    func_0201a3d8(data_020f18b0, 0x1100000f, 1);
    func_02065b6c((s32) data_020f458c, 16, 2);
    func_02065d68(data_020f458c, 16, 18, 3, 127);
    if (func_0207e270_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

MenuFile::~MenuFile() {
    s32 i;
    func_0207018c(data_020f4724, 1);
    func_020701e4(data_020f4724);
    for (i = 0; i < 3; i++) {
        CursorObjBase *p = mUnk_707c[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                ::operator delete(p);
            }
            mUnk_707c[i] = 0;
        }
    }
    for (i = 0; i < 7; i++) {
        if (mUnk_7128[i] != 0) {
            delete mUnk_7128[i];
            mUnk_7128[i] = 0;
        }
    }
    for (i = 15; i >= 0; i--) {
        if (mUnk_7088[i] != 0) {
            delete (Obj *) mUnk_7088[i];
            mUnk_7088[i] = 0;
        }
    }
    for (i = 13; i >= 0; i--) {
        if (mUnk_70c8[i] != 0) {
            delete mUnk_70c8[i];
            mUnk_70c8[i] = 0;
        }
    }
    for (i = 9; i >= 0; i--) {
        if (mUnk_7100[i] != 0) {
            delete mUnk_7100[i];
            mUnk_7100[i] = 0;
        }
    }
    UnkStruct_0208fbf8 *q = mUnk_7fc0;
    if (q != 0) {
        if (q != 0) {
            q->~UnkStruct_0208fbf8();
            ::operator delete(q);
        }
        mUnk_7fc0 = 0;
    }
    for (i = 0; i < 3; i++) {
        if (mUnk_7144[i] != 0) {
            delete mUnk_7144[i];
            mUnk_7144[i] = 0;
        }
    }
    if (mUnk_7064 != 0) {
        func_020b20b0(mUnk_7064);
    }
    if (mUnk_7074 != 0) {
        func_020b20b0(mUnk_7074);
    }
    if (mUnk_7068 != 0) {
        func_020b20b0(mUnk_7068);
    }
    if (mUnk_706c != 0) {
        func_020b20b0(mUnk_706c);
    }
    if (mUnk_7070 != 0) {
        func_020b20b0(mUnk_7070);
    }
    if (mUnk_7078 != 0) {
        func_020b20b0(mUnk_7078);
    }
    if (mUnk_6fb4 != 0) {
        func_020b20b0(mUnk_6fb4);
    }
    if (mUnk_6fb8 != 0) {
        func_020b20b0(mUnk_6fb8);
    }
    if (mUnk_6fbc != 0) {
        func_020b20b0(mUnk_6fbc);
    }
    if (mUnk_6fc0 != 0) {
        func_020b20b0(mUnk_6fc0);
    }
    func_0201d5a8(*this);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1b00;
    func_020b6714(data_020f5008, 86, 1);
    func_020b66c8(data_020f5008, 97, 0, 0);
    func_020b66c8(data_020f5008, 128, 0, 0);
    func_020b66c8(data_020f5008, 129, 0, 0);
    ((ModeMgr *) data_020f18c8)->func_0201e7f8(0, 1);
    func_02065b6c((s32) data_020f458c, 16, 2);
    func_02065d68(data_020f458c, 16, 8, 7, 127);
}

s32 MenuFile::func_v2() {
    func_0208e6f4(&mUnk_7168);
    func_0207e20c();
    switch (mUnk_81a9) {
        case 0:
            func_02065c30(data_020f458c, 16);
            func_02079d88();
            func_0207b038();
            func_0207acdc();
            func_0208cc78((MenuClearChecker *) this, 10);
            mUnk_81a9 = 4;
            break;
        case 4:
            func_0207a074();
            func_02078cdc();
            func_0207b554();
            func_02078b74();
            func_0207da4c();
            if (mUnk_81ad == 1) {
                if (func_v5() != 0) {
                    mUnk_0014.mUnk_08 = 24;
                    mUnk_0014.mUnk_0a = -32;
                    return 3;
                }
            }
            break;
    }
    return 10;
}

void MenuFile::func_v4() {
    func_0208cca4(this, 1, 1, 10, 0);
    func_02065ccc(data_020f458c, 16);
}

static inline Unk020f4734B *func_0207e270_inline6(Unk0207e270E n) {
    return &data_020f4734->mUnk_04[n];
}

s32 MenuFile::func_v5() {
    return func_0202025c(this);
}

s32 MenuFile::func_v9(s32 a, s32 b) {
    Unk020ea5c4 *p = &data_020ea5c4[mUnk_8188];
    s32 i;
    if (p != 0) {
        for (i = 0; i < p->mUnk_04; i++) {
            if (mUnk_7088[i]->mUnk_6d != 0) {
                if (mUnk_0014.mUnk_22 != 0) {
                    return 0;
                }
                if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                    if (func_0208fd3c(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), a, b) != 0) {
                        return i;
                    }
                } else if (func_02001af4(&data_020f1878->mUnk_1c) & 8) {
                    mUnk_0014.mUnk_22 = 1;
                    return 0;
                } else if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
                    return 0;
                }
            }
        }
    }
    return -1;
}

void MenuFile::vfunc_2() {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b6674(data_020f5008, 39, 1, 3, 1);
    func_020b6618(data_020f5008, 74, 1, 0, 1, 4);
    func_020b45b8(&f, "menubg/menu_zukan3.dat");
    if (mUnk_6fb8 == 0) {
        mUnk_6fb8 = func_020b20e8(func_0207e270_inline(&f, m));
    }
    func_020b44a0(&f, mUnk_6fb8, 0);
    DC_FlushRange(mUnk_6fb8, func_020b4554(&f));
    func_020b5148(&u, mUnk_6fb8, func_020b4554(&f));
    q = func_020b4fb0(&u, "menu_zukan3Desc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_6fec, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_6fec, OFFSET_PTR(void, this, 0x47b4));
    func_0202b5c8((Unk0202ba08 *) &mUnk_6fec, 2, 0x2c00, 32, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_6fec, (Unk0202ba08B *) q, 2, 0, 0);
    func_020b6714(data_020f5008, 87, 3);
    if (func_0207e270_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

static inline void func_0207e270_inline4(s32 c, u16 e, s32 d) {
    func_020b6674(data_020f5008, 111, c, d, e);
}

static inline Unk0207e270C *func_0207e270_inline5(s32 n) {
    return &(*OFFSET_PTR(Unk0207e270C *, data_020f44bc, 0x6f38))[n];
}

void MenuFile::vfunc_3() {
    func_020b6674(data_020f5008, 39, 1, 5, 1);
    func_020b6618(data_020f5008, 76, 2, 0, 1, 4);
    reg_G2_BG1OFS = 0;
    func_020b6714(data_020f5008, 87, 1);
}

void MenuFile::func_0207e20c() {
    u16 a = func_02001af8(&data_020f1878->mUnk_1c) & 0x40f0;
    if (mUnk_7fc4 != a) {
        mUnk_7fc6 = a;
        mUnk_7fc8 = 60;
    } else {
        mUnk_7fc8--;
        if (mUnk_7fc8 == 0) {
            mUnk_7fc6 = a;
            mUnk_7fc8 = 3;
        } else {
            mUnk_7fc6 = 0;
        }
    }
    mUnk_7fc4 = a;
}

s32 MenuFile::func_0207e15c() {
    u16 a = data_020f1878->mUnk_1c.mUnk_02;
    u16 b = data_020f1878->mUnk_1c.mUnk_04;
    s32 i;
    if ((mUnk_81b0 == 0 && (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000)) ||
        (mUnk_81b0 != 0 && (func_02001af8(&data_020f1878->mUnk_1c) & 0x4000))) {
        for (i = 0; i < 2; i++) {
            if (func_0208fd3c(mUnk_707c[i], a, b)) {
                mUnk_81b0 = 1;
                return i;
            }
        }
        mUnk_81b0 = 0;
    }
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) && func_0208fd3c(mUnk_707c[2], a, b)) {
        return 2;
    }
    return -1;
}

s32 MenuFile::func_0207e0a4() {
    if (func_02001af8(&data_020f1878->mUnk_1c) & 0x40) {
        if (mUnk_81a4 != 0) {
            return 5;
        }
        if (mUnk_81a0 != 0) {
            return 3;
        }
    } else if (func_02001af8(&data_020f1878->mUnk_1c) & 0x80) {
        if (mUnk_81a4 < 6) {
            return 5;
        }
        if (mUnk_81a0 + 7 < mUnk_81a2) {
            return 4;
        }
    } else if (func_02001af8(&data_020f1878->mUnk_1c) & 0x20) {
        if (mUnk_81a0 != 0) {
            return 7;
        }
    } else if (func_02001af8(&data_020f1878->mUnk_1c) & 0x10) {
        if (mUnk_81a0 + 7 < mUnk_81a2) {
            return 6;
        }
    }
    return -1;
}

static inline s32 func_0207dae0_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_0207dae0_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void MenuFile::func_0207dae0() {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    s32 t;
    s32 i;
    Unk0207e554D *q;
    CursorObjBase *a;
    func_020b5124(&u);
    func_020cbe2c(&f);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
    func_020b66c8(data_020f5008, 96, 0, 4);
    func_020b45b8(&f, "menubg/menu_zukan2.dat");
    mUnk_6fb4 = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_6fb4, 0);
    DC_FlushRange(mUnk_6fb4, func_020b4554(&f));
    func_020b5148(&u, mUnk_6fb4, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&u, "menu_zukan2Desc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_6fc4, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_6fc4, &mUnk_3fb4);
    func_0202b5c8((Unk0202ba08 *) &mUnk_6fc4, 1, 0x2c00, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_6fc4, b, 1, 0, 0);
    func_020b6714(data_020f5008, 86, 1);
    func_0201d5c4(&(BgHandle &) *this);
    func_020b45b8(&f, "menu/icon_zukanmoji.dat");
    mUnk_706c = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_706c, 0);
    DC_FlushRange(mUnk_706c, func_020b4554(&f));
    func_020b5148(&u, mUnk_706c, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    mUnk_70c8[0] = new Obj(0x2800);
    func_0202a088(mUnk_70c8[0], t, 1, 1);
    func_02029f10(mUnk_70c8[0], 0, 200);
    func_02029ee4(mUnk_70c8[0], 1);
    func_020b45b8(&f, data_020eb218);
    mUnk_7070 = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_7070, 0);
    DC_FlushRange(mUnk_7070, func_020b4554(&f));
    func_020b5148(&u, mUnk_7070, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    mUnk_7100[0] = new Obj(0x2800);
    func_0202a088(mUnk_7100[0], t, 4, 1);
    func_02029f10(mUnk_7100[0], 0, 200);
    func_02029ee4(mUnk_7100[0], 1);
    func_02029f5c(mUnk_7100[0], 0);
    func_020b45b8(&f, "menu/icon_zukanbase.dat");
    mUnk_7068 = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_7068, 0);
    DC_FlushRange(mUnk_7068, func_020b4554(&f));
    func_020b5148(&u, mUnk_7068, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    q = (Unk0207e554D *) ::operator new(0x88);
    if (q != 0) {
        q->mUnk_00 = data_020e88e4;
        func_0208e640(OFFSET_PTR(CursorObjBase, q, 4), 1, 0, 0, 0x40, 0x1c, 0x800);
        q->mUnk_84 = 0;
    }
    mUnk_7088[0] = q;
    func_0208e2a8(mUnk_7088[0], t, 7);
    func_0208e2fc(mUnk_7088[0], 0, 200);
    i = 1;
    ((u8 *) mUnk_7088[0])[0x6d] = 1;
    for (; i < 16; i++) {
        if (i < 14) {
            mUnk_70c8[i] = new Obj(*mUnk_70c8[0]);
            func_02029f10(mUnk_70c8[i], 0, 200);
            func_0202a148(mUnk_70c8[i], i);
        }
        if (i < 11 && i > 1) {
            mUnk_7100[i - 1] = new Obj(*mUnk_7100[0]);
            func_02029f10(mUnk_7100[i - 1], 0, 200);
            func_0202a148(mUnk_7100[i - 1], i - 1);
        }
        q = (Unk0207e554D *) ::operator new(0x88);
        if (q != 0) {
            Unk0207e554D *s = mUnk_7088[0];
            q->mUnk_00 = data_020e88e4;
            func_0208e5cc(OFFSET_PTR(CursorObjBase, q, 4), OFFSET_PTR(CursorObjBase, s, 4));
            q->mUnk_84 = 0;
            func_0208e238(q);
        }
        mUnk_7088[i] = q;
        func_0208e2fc(mUnk_7088[i], 0, 200);
    }
    func_020b45b8(&f, "menu/icon_check.dat");
    mUnk_7074 = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_7074, 0);
    DC_FlushRange(mUnk_7074, func_020b4554(&f));
    func_020b5148(&u, mUnk_7074, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    mUnk_7128[0] = new Obj(0);
    func_0202a088(mUnk_7128[0], t, 1, 1);
    func_02029f5c(mUnk_7128[0], 1);
    for (i = 1; i < 7; i++) {
        mUnk_7128[i] = new Obj(*mUnk_7128[0]);
    }
    func_020b45b8(&f, "menu/icon_zukanarrow.dat");
    mUnk_7064 = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_7064, 0);
    DC_FlushRange(mUnk_7064, func_020b4554(&f));
    func_020b5148(&u, mUnk_7064, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    a = (CursorObjBase *) ::operator new(0xa4);
    if (a != 0) {
        func_0208e698(a, 0x800);
        a->mUnk_80 = 0;
    }
    mUnk_707c[0] = a;
    func_0208e040(mUnk_707c[0], t, 0, -2, 2, 1, 1);
    func_0208e160(mUnk_707c[0], 0);
    func_0208fdb4(mUnk_707c[0], 1, 0, 0, 0x26, 0x14);
    for (i = 1; i < 3; i++) {
        a = (CursorObjBase *) ::operator new(0xa4);
        if (a != 0) {
            func_0208e5cc(a, mUnk_707c[0]);
            a->mUnk_80 = 0;
        }
        mUnk_707c[i] = a;
        func_0208e160(mUnk_707c[i], i * 2);
        if (i == 2) {
            func_0208fdb4(mUnk_707c[i], 2, 8, 32, 0xa0, 0x8e);
        } else if (i == 1) {
            func_0208fdb4(mUnk_707c[i], 1, 0, 0, 0x26, 0x14);
            func_0208df64(mUnk_707c[i], 0, 2, -1);
        }
    }
    func_0207b554();
    if (func_0207dae0_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuFile::func_0207da4c() {
    switch (mUnk_8180) {
        case 0:
            break;
        case 1:
            func_0207d860();
            break;
        case 2:
            break;
        case 3:
            func_0207d7e8();
            break;
        case 4:
            func_0207d670();
            break;
        case 5:
            func_0207c418();
            break;
        case 6:
            func_0207c338();
            break;
        case 7:
            func_0207c108();
            break;
        case 8:
            func_0207c088();
            break;
        case 9:
            func_0207bfe8();
            break;
        case 10:
            func_0207bf94();
            break;
        case 11:
            func_0207be3c();
            break;
        case 12:
            func_0207bd4c();
            break;
        case 13:
            func_0207bc10();
            break;
        case 14:
            func_0207bb48();
            break;
        case 15:
            func_0207babc();
            break;
    }
}

void MenuFile::func_0207d860() {
    Unk020ea5c4 *p;
    s32 i;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    if (func_02020278(this) != 0 && func_0202025c(this) != 0) {
        p = &data_020ea5c4[mUnk_818c];
        if (p != 0) {
            d = 0;
            c = 0;
            b = 0;
            f = 0;
            e = 0;
            for (i = 0; i < 16; i++) {
                if (i < p->mUnk_04) {
                    if (i == 0) {
                        func_0208e350(mUnk_7088[i], 1);
                        func_0208e2fc(mUnk_7088[i], 0x102, p->mUnk_08[i].mUnk_02);
                        func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), p->mUnk_08[i].mUnk_00,
                                      p->mUnk_08[i].mUnk_02, (u8) (p->mUnk_04 << 2), 18);
                    } else if (i == 4) {
                        func_0208e350(mUnk_7088[i], b);
                        func_0208e2fc(mUnk_7088[i], 0x102, p->mUnk_08[i].mUnk_02);
                        func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), p->mUnk_08[i].mUnk_00,
                                      p->mUnk_08[i].mUnk_02, (u8) ((i - 1) << 2), 18);
                    } else {
                        if (mUnk_818c == 2) {
                            func_0208e350(mUnk_7088[i], 7);
                            func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[i] + 4), 1, c, c, 74, 28);
                        } else {
                            func_0208e350(mUnk_7088[i], 4);
                            func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[i] + 4), 1, d, d, 64, 28);
                        }
                        func_0208e2fc(mUnk_7088[i], 0x102, p->mUnk_08[i].mUnk_02);
                        func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), p->mUnk_08[i].mUnk_00,
                                      p->mUnk_08[i].mUnk_02, (u8) ((i - 1) << 2), 18);
                    }
                    func_0208e334(mUnk_7088[i], e);
                } else {
                    func_0208e458(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4));
                    func_0208e2fc(mUnk_7088[i], f, 200);
                    func_0208e334(mUnk_7088[i], 1);
                }
            }
        }
        func_0207ba68(mUnk_818c);
        func_0207b724(mUnk_818c);
        mUnk_8180 = 3;
    }
}

void MenuFile::func_0207d7e8() {
    Unk020ea5c4 *p;
    s32 i;
    p = &data_020ea5c4[mUnk_818c];
    if (p != 0) {
        for (i = 0; i < p->mUnk_04; i++) {
            if (mUnk_7088[i]->mUnk_80 == 0 && mUnk_7088[i]->mUnk_7f == 0 && i == p->mUnk_04 - 1) {
                if (mUnk_7088[0]->mUnk_80 == 0 && mUnk_7088[0]->mUnk_7f == 0) {
                    mUnk_8180 = 4;
                    mUnk_8188 = mUnk_818c;
                }
            }
        }
    }
}

void MenuFile::func_0207d670() {
    s32 a;
    if (mUnk_81a6 == 0) {
        mUnk_8198 = func_v9(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
    }
    if (mUnk_8198 == -1) {
        if (mUnk_81a8 != 2) {
            a = func_0207e0a4();
            if (a != -1) {
                if (mUnk_819c == 5 && (u32) (a - 3) <= 1) {
                    mUnk_819c = a;
                }
            } else {
                a = func_0207e15c();
            }
            if (mUnk_819c != a || a == 2) {
                if (mUnk_81a6 == 5) {
                    mUnk_81a8 = 2;
                    mUnk_81a6 = 3;
                    func_02079dd8();
                }
            }
        }
        if (mUnk_81a8 == 0 || mUnk_81a6 == 0) {
            func_0207d270();
        }
        return;
    }
    switch (mUnk_8188) {
        case 1:
            func_0207d198();
            break;
        case 2:
            func_0207d128();
            break;
        case 3:
            func_0207cfe8();
            break;
        case 4:
            func_0207cf8c();
            break;
        case 5:
            func_0207ce64();
            break;
        case 6:
            func_0207cd5c();
            break;
        case 7:
            func_0207cc14();
            break;
        case 8:
            func_0207cb7c();
            break;
        case 9:
            func_0207cb08();
            break;
        case 10:
            func_0207ca94();
            break;
        case 11:
            func_0207ca44();
            break;
        case 12:
            func_0207c9e8();
            break;
        case 13:
            func_0207c8a4();
            break;
        case 14:
            func_0207c77c();
            break;
        case 15:
            func_0207c73c();
            break;
        case 16:
            func_0207c718();
            break;
    }
    if (mUnk_8198 > -1) {
        func_0207c450();
    }
}

void MenuFile::func_0207d270() {
    s32 a;
    s32 n;
    if ((mUnk_8188 == 1 || mUnk_8188 == 11) && (mUnk_818c == 1 || mUnk_818c == 11)) {
        a = -1;
        if (func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) {
            if (mUnk_7fc6 & 0x4000) {
                a = func_0207e15c();
            }
        } else {
            mUnk_81b0 = 0;
            if (mUnk_7fc6 & 0xf0) {
                a = func_0207e0a4();
            }
        }
        if (a != -1) {
            if (mUnk_819c >= 3 && a < 3) {
                if (mUnk_81a6 == 4) {
                    mUnk_81a8 = 2;
                    mUnk_81a6 = 1;
                } else if (mUnk_81a6 == 5) {
                    mUnk_81a8 = 2;
                    mUnk_81a6 = 3;
                    func_02079dd8();
                }
            }
            mUnk_819c = a;
        } else if (mUnk_7fc4 == 0) {
            if (mUnk_81a8 != 0 && mUnk_81a8 != 2) {
                mUnk_81a8 = 2;
            }
        }
        switch (a) {
            case 0:
            case 3:
                func_0208df44(mUnk_707c[0], 0, -2, 1, 0, 0);
                func_0207ac7c(-1);
                func_0207acdc();
                OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(34);
                if (mUnk_81a8 != 0) {
                    mUnk_81a8--;
                }
                if (mUnk_81a8 != 0) {
                    func_02078c98(1);
                } else {
                    func_02078c98(4);
                }
                break;
            case 1:
            case 4:
                func_0208df44(mUnk_707c[1], 0, 2, 1, 0, 0);
                func_0207ac7c(1);
                func_0207acdc();
                OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(33);
                if (mUnk_81a8 != 0) {
                    mUnk_81a8--;
                }
                if (mUnk_81a8 != 0) {
                    func_02078c98(1);
                } else {
                    func_02078c98(4);
                }
                break;
            case 2:
                n = (data_020f1878->mUnk_1c.mUnk_04 - 32) / 16;
                mUnk_81a8 = 2;
                if (mUnk_81a4 != n && mUnk_7fca[mUnk_81a0 + n] != 0) {
                    mUnk_81a4 = n;
                    func_0208df44(mUnk_707c[2], 0, 0, 1, 0, 0);
                    func_0208e140(mUnk_707c[2], 32, mUnk_81a4 * 16 + 32);
                    if (mUnk_81a8 != 0) {
                        func_02078c98(1);
                    } else {
                        func_02078c98(4);
                    }
                    OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(31);
                }
                break;
            case 5:
                if (mUnk_7fc6 & 0x40) {
                    n = mUnk_81a4 - 1;
                    if (mUnk_81a8 != 0) {
                        mUnk_81a8--;
                    }
                    func_0208df44(mUnk_707c[0], 0, -2, 1, 0, 0);
                } else if (mUnk_7fc6 & 0x80) {
                    n = mUnk_81a4 + 1;
                    if (mUnk_81a8 != 0) {
                        mUnk_81a8--;
                    }
                    func_0208df44(mUnk_707c[1], 0, 2, 1, 0, 0);
                }
                if (mUnk_81a4 != n && mUnk_7fca[mUnk_81a0 + n] != 0) {
                    mUnk_81a4 = n;
                    func_0208df44(mUnk_707c[2], 0, 0, 1, 0, 0);
                    func_0208e140(mUnk_707c[2], 32, mUnk_81a4 * 16 + 32);
                    if (mUnk_81a8 != 0) {
                        func_02078c98(1);
                    } else {
                        func_02078c98(4);
                    }
                    OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(31);
                }
                break;
            case 7:
                func_0208df44(mUnk_707c[0], 0, -2, 1, 0, 0);
                func_0207ac7c(-7);
                mUnk_81a4 = 0;
                func_0207acdc();
                OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(34);
                if (mUnk_81a8 != 0) {
                    mUnk_81a8--;
                }
                if (mUnk_81a8 != 0) {
                    func_02078c98(1);
                } else {
                    func_02078c98(4);
                }
                break;
            case 6:
                func_0208df44(mUnk_707c[1], 0, 2, 1, 0, 0);
                func_0207ac7c(7);
                for (mUnk_81a4 = 6; mUnk_81a4 != 0; mUnk_81a4--) {
                    if (mUnk_7fca[mUnk_81a0 + mUnk_81a4] != 0) {
                        break;
                    }
                }
                func_0207acdc();
                OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(33);
                if (mUnk_81a8 != 0) {
                    mUnk_81a8--;
                }
                if (mUnk_81a8 != 0) {
                    func_02078c98(1);
                } else {
                    func_02078c98(4);
                }
                break;
        }
    }
}

void MenuFile::func_0207d198() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(14, 0, 1, 0, 0);
            break;
        case 1:
            func_0207abcc(11, 2, 2, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 8, 2, 0, 0);
            break;
        case 3:
            func_0207abcc(4, mUnk_8188, 0, 1, 46);
            mUnk_81a5 = 0;
            func_0207ab7c(10);
            func_0207b038();
            break;
        case 4:
            if (mUnk_81a6 == 0) {
                func_0207abcc(4, mUnk_8188, 0, 0, 0);
                if (mUnk_81a5 == 0) {
                    mUnk_81a5 = 1;
                } else {
                    mUnk_81a5 = 0;
                }
                func_02079d88();
                func_020789b4();
                OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(31);
            }
            break;
    }
}

void MenuFile::func_0207d128() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 1, 3, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 3, 2, 0, 0);
            break;
        case 3:
            func_0207abcc(11, 4, 2, 0, 0);
            break;
        case 4:
            func_0207abcc(11, 7, 2, 0, 0);
            break;
    }
}

void MenuFile::func_0207cfe8() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 2, 3, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 1, 4, 2, 1);
            func_0207ab7c(10);
            break;
        case 3:
            func_0207abcc(11, 1, 4, 2, 2);
            func_0207ab7c(10);
            break;
        case 4:
            func_0207abcc(11, 1, 4, 2, 3);
            func_0207ab7c(10);
            break;
        case 5:
            func_0207abcc(11, 1, 4, 2, 4);
            func_0207ab7c(10);
            break;
        case 6:
            func_0207abcc(11, 1, 4, 2, 5);
            func_0207ab7c(10);
            break;
        case 7:
            func_0207abcc(11, 1, 4, 2, 6);
            func_0207ab7c(10);
            break;
        case 8:
            func_0207abcc(11, 1, 4, 2, 7);
            func_0207ab7c(10);
            break;
        case 9:
            func_0207abcc(11, 1, 4, 2, 8);
            func_0207ab7c(10);
            break;
        case 10:
            func_0207abcc(11, 1, 4, 2, 9);
            func_0207ab7c(10);
            break;
    }
}

void MenuFile::func_0207cf8c() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 2, 3, 0, 0);
            break;
        case 1:
            break;
        case 2:
            func_0207abcc(11, 5, 2, 0, 0);
            break;
        case 3:
            func_0207abcc(11, 6, 2, 0, 0);
            break;
    }
}

void MenuFile::func_0207ce64() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 4, 3, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 1, 4, 6, 19);
            func_0207ab7c(10);
            break;
        case 3:
            func_0207abcc(11, 1, 4, 6, 21);
            func_0207ab7c(10);
            break;
        case 4:
            func_0207abcc(11, 1, 4, 6, 20);
            func_0207ab7c(10);
            break;
        case 5:
            func_0207abcc(11, 1, 4, 6, 22);
            func_0207ab7c(10);
            break;
        case 6:
            func_0207abcc(11, 1, 4, 6, 11);
            func_0207ab7c(10);
            break;
        case 7:
            func_0207abcc(11, 1, 4, 6, 12);
            func_0207ab7c(10);
            break;
        case 8:
            func_0207abcc(11, 1, 4, 6, 24);
            func_0207ab7c(10);
            break;
        case 9:
            func_0207abcc(11, 1, 4, 6, 27);
            func_0207ab7c(10);
            break;
    }
}

void MenuFile::func_0207cd5c() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 4, 3, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 1, 4, 6, 15);
            func_0207ab7c(10);
            break;
        case 3:
            func_0207abcc(11, 1, 4, 6, 13);
            func_0207ab7c(10);
            break;
        case 4:
            func_0207abcc(11, 1, 4, 6, 16);
            func_0207ab7c(10);
            break;
        case 5:
            func_0207abcc(11, 1, 4, 6, 14);
            func_0207ab7c(10);
            break;
        case 6:
            func_0207abcc(11, 1, 4, 6, 26);
            func_0207ab7c(10);
            break;
        case 7:
            func_0207abcc(11, 1, 4, 6, 17);
            func_0207ab7c(10);
            break;
        case 8:
            func_0207abcc(11, 1, 4, 6, 23);
            func_0207ab7c(10);
            break;
    }
}

void MenuFile::func_0207cc14() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 2, 3, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 1, 4, 7, 28);
            func_0207ab7c(10);
            break;
        case 3:
            func_0207abcc(11, 1, 4, 7, 29);
            func_0207ab7c(10);
            break;
        case 4:
            func_0207abcc(11, 1, 4, 7, 30);
            func_0207ab7c(10);
            break;
        case 5:
            func_0207abcc(11, 1, 4, 7, 31);
            func_0207ab7c(10);
            break;
        case 6:
            func_0207abcc(11, 1, 4, 7, 32);
            func_0207ab7c(10);
            break;
        case 7:
            func_0207abcc(11, 1, 4, 7, 33);
            func_0207ab7c(10);
            break;
        case 8:
            func_0207abcc(11, 1, 4, 7, 34);
            func_0207ab7c(10);
            break;
        case 9:
            func_0207abcc(11, 1, 4, 7, 37);
            func_0207ab7c(10);
            break;
        case 10:
            func_0207abcc(11, 1, 4, 7, 44);
            func_0207ab7c(10);
            break;
    }
}

void MenuFile::func_0207cb7c() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 1, 3, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 1, 4, 1, 46);
            func_0207ab7c(10);
            break;
        case 3:
            func_0207abcc(11, 1, 4, 10, 48);
            func_0207ab7c(10);
            break;
        case 4:
            func_0207abcc(11, 9, 2, 0, 0);
            break;
        case 5:
            func_0207abcc(11, 10, 2, 0, 0);
            break;
    }
}

void MenuFile::func_0207cb08() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 8, 3, 0, 0);
            break;
        case 1:
            break;
        case 2:
            func_0207abcc(11, 1, 4, 8, 49);
            func_0207ab7c(10);
            break;
        case 3:
            func_0207abcc(11, 1, 4, 8, 50);
            func_0207ab7c(10);
            break;
    }
}

void MenuFile::func_0207ca94() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 8, 3, 0, 0);
            break;
        case 1:
            break;
        case 2:
            func_0207abcc(11, 1, 4, 9, 51);
            func_0207ab7c(10);
            break;
        case 3:
            func_0207abcc(11, 1, 4, 9, 52);
            func_0207ab7c(10);
            break;
    }
}

void MenuFile::func_0207ca44() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(14, 0, 1, 0, 0);
            break;
        case 1:
            func_0207abcc(11, 12, 2, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 15, 2, 0, 0);
            break;
    }
}

void MenuFile::func_0207c9e8() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 11, 3, 0, 0);
            break;
        case 1:
            break;
        case 2:
            func_0207abcc(11, 13, 2, 0, 0);
            break;
        case 3:
            func_0207abcc(11, 14, 2, 0, 0);
            break;
    }
}

void MenuFile::func_0207c8a4() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 12, 3, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 11, 4, 13, 1);
            func_0207ab7c(12);
            break;
        case 3:
            func_0207abcc(11, 11, 4, 13, 2);
            func_0207ab7c(12);
            break;
        case 4:
            func_0207abcc(11, 11, 4, 13, 3);
            func_0207ab7c(12);
            break;
        case 5:
            func_0207abcc(11, 11, 4, 13, 4);
            func_0207ab7c(12);
            break;
        case 6:
            func_0207abcc(11, 11, 4, 13, 5);
            func_0207ab7c(12);
            break;
        case 7:
            func_0207abcc(11, 11, 4, 13, 6);
            func_0207ab7c(12);
            break;
        case 8:
            func_0207abcc(11, 11, 4, 13, 7);
            func_0207ab7c(12);
            break;
        case 9:
            func_0207abcc(11, 11, 4, 13, 8);
            func_0207ab7c(12);
            break;
        case 10:
            func_0207abcc(11, 11, 4, 13, 9);
            func_0207ab7c(12);
            break;
    }
}

void MenuFile::func_0207c77c() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 12, 3, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 11, 4, 15, 28);
            func_0207ab7c(12);
            break;
        case 3:
            func_0207abcc(11, 11, 4, 15, 29);
            func_0207ab7c(12);
            break;
        case 4:
            func_0207abcc(11, 11, 4, 15, 30);
            func_0207ab7c(12);
            break;
        case 5:
            func_0207abcc(11, 11, 4, 15, 31);
            func_0207ab7c(12);
            break;
        case 6:
            func_0207abcc(11, 11, 4, 15, 32);
            func_0207ab7c(12);
            break;
        case 7:
            func_0207abcc(11, 11, 4, 15, 33);
            func_0207ab7c(12);
            break;
        case 8:
            func_0207abcc(11, 11, 4, 15, 34);
            func_0207ab7c(12);
            break;
        case 9:
            func_0207abcc(11, 11, 4, 15, 37);
            func_0207ab7c(12);
            break;
    }
}

void MenuFile::func_0207c73c() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 11, 3, 0, 0);
            break;
        case 1:
            break;
        case 2:
            func_0207abcc(11, 16, 2, 0, 0);
            break;
    }
}

void MenuFile::func_0207c718() {
    if (mUnk_8198 == 0) {
        func_0207abcc(11, 15, 3, 0, 0);
    }
}

void MenuFile::func_0207c450() {
    s32 n;
    s32 x;
    s32 y;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    n = mUnk_8198;
    if (n != 0) {
        if (mUnk_8188 == 1 || mUnk_8188 == 11) {
            if ((u32) (n - 3) <= 1) {
                mUnk_8198 = ~0;
            } else if (n == 1) {
                func_0208e350(mUnk_7088[n], 3);
                func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[mUnk_8198] + 4), 1, 0, 0, 64, 28);
            } else {
                x = func_02029ef4((u8 *) mUnk_7088[n] + 4);
                y = func_02029eec((Obj *) ((u8 *) mUnk_7088[mUnk_8198] + 4));
                a = func_02029ef4((u8 *) mUnk_7088[1] + 4);
                b = func_02029eec((Obj *) ((u8 *) mUnk_7088[1] + 4));
                c = func_0202a140(mUnk_7088[mUnk_8198]->mUnk_70);
                d = func_0202a140(mUnk_7088[1]->mUnk_70);
                func_0208e2fc(mUnk_7088[mUnk_8198], (s16) a, (s16) b);
                func_0202a148(mUnk_7088[mUnk_8198]->mUnk_70, d);
                func_0208e2fc(mUnk_7088[1], (s16) x, (s16) y);
                func_0208e350(mUnk_7088[1], 3);
                func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[1] + 4), 1, 0, 0, 64, 28);
                func_0202a148(mUnk_7088[1]->mUnk_70, c);
                n = 1;
            }
        } else if (n == 1) {
            return;
        } else if (n == 2) {
            if (mUnk_8188 == 2) {
                func_0208e350(mUnk_7088[n], 6);
                func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[mUnk_8198] + 4), 1, 0, 0, 74, 28);
            } else {
                func_0208e350(mUnk_7088[n], 3);
                func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[mUnk_8198] + 4), 1, 0, 0, 64, 28);
            }
        } else {
            x = func_02029ef4((u8 *) mUnk_7088[n] + 4);
            y = func_02029eec((Obj *) ((u8 *) mUnk_7088[mUnk_8198] + 4));
            a = func_02029ef4((u8 *) mUnk_7088[2] + 4);
            b = func_02029eec((Obj *) ((u8 *) mUnk_7088[2] + 4));
            c = func_0202a140(mUnk_7088[mUnk_8198]->mUnk_70);
            d = func_0202a140(mUnk_7088[2]->mUnk_70);
            func_0208e2fc(mUnk_7088[mUnk_8198], (s16) a, (s16) b);
            func_0202a148(mUnk_7088[mUnk_8198]->mUnk_70, d);
            func_0208e2fc(mUnk_7088[2], (s16) x, (s16) y);
            if (mUnk_8188 == 2) {
                func_0208e350(mUnk_7088[2], 6);
                func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[2] + 4), 1, 0, 0, 74, 28);
            } else {
                func_0208e350(mUnk_7088[2], 3);
                func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[2] + 4), 1, 0, 0, 64, 28);
            }
            func_0202a148(mUnk_7088[2]->mUnk_70, c);
            n = 2;
        }
    }
    func_0208e1d4(mUnk_7088[n], 2, 2, 10, 5);
    func_0208e2c4(mUnk_7088[n], 0);
}

static inline Unk020f4fd0 *func_0207b7c0_inline2() {
    FSFile f;
    u32 n;
    s32 s;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if ((f.mStat & 0x10) != 0 ? 1 : 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

void MenuFile::func_0207c418() {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (mUnk_7088[i]->mUnk_68 != 0) {
            break;
        }
    }
    if (i == 16) {
        mUnk_8180 = mUnk_8184;
    }
}

void MenuFile::func_0207c338() {
    Unk020ea5c4 *e;
    s32 i;
    s16 a;
    s16 b;
    s16 x;
    s16 y;
    e = &data_020ea5c4[mUnk_8188];
    if (e != 0) {
        a = func_02029ef4((u8 *) mUnk_7088[1] + 4);
        b = func_02029eec((Obj *) ((u8 *) mUnk_7088[1] + 4));
        for (i = 2; i < e->mUnk_04; i++) {
            x = func_02029ef4((u8 *) mUnk_7088[i] + 4);
            y = func_02029eec((Obj *) ((u8 *) mUnk_7088[i] + 4));
            if (b < y) {
                y -= 18;
                if (b > y) {
                    y = b;
                }
            } else if (a < x) {
                x -= 18;
                if (a > x) {
                    x = a;
                }
            } else if (mUnk_818c == 1 || mUnk_818c == 11) {
                mUnk_8180 = 13;
                mUnk_81a7 = 2;
            } else {
                mUnk_8180 = 7;
            }
            func_0208e2fc(mUnk_7088[i], x, y);
        }
    }
}

void MenuFile::func_0207c108() {
    Unk020ea5c4 *e;
    s32 i;
    e = &data_020ea5c4[mUnk_818c];
    if (e != 0) {
        for (i = 0; i < 16; i++) {
            func_0208e2c4(mUnk_7088[i], 1);
            if (i < e->mUnk_04) {
                if (i == 0) {
                    func_0208e350(mUnk_7088[i], 1);
                    func_0208e2fc(mUnk_7088[i], e->mUnk_08[i].mUnk_00, e->mUnk_08[i].mUnk_02);
                } else {
                    if (i == 1 && mUnk_818c != 1 && mUnk_818c != 11) {
                        if (mUnk_8188 == 2 || mUnk_818c == 4) {
                            func_0208e350(mUnk_7088[i], 6);
                            func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[i] + 4), 1, 0, 0, 74, 28);
                        } else {
                            func_0208e350(mUnk_7088[i], 3);
                            func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[i] + 4), 1, 0, 0, 64, 28);
                        }
                        func_0207c108_inline(mUnk_7088[i]->mUnk_84, 0);
                    } else if (i == 4 && (mUnk_818c == 1 || mUnk_818c == 11)) {
                        func_0208e350(mUnk_7088[i], 0);
                        func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[i] + 4), 1, 0, 0, 64, 28);
                        func_0207c108_inline(mUnk_7088[i]->mUnk_84, 2);
                    } else {
                        if (mUnk_818c == 2) {
                            func_0208e350(mUnk_7088[i], 7);
                            func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[i] + 4), 1, 0, 0, 74, 28);
                        } else {
                            func_0208e350(mUnk_7088[i], 4);
                            func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[i] + 4), 1, 0, 0, 64, 28);
                        }
                        func_0207c108_inline(mUnk_7088[i]->mUnk_84, 2);
                    }
                    func_0208e2fc(mUnk_7088[i], e->mUnk_08[1].mUnk_00, e->mUnk_08[1].mUnk_02);
                    func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), e->mUnk_08[i].mUnk_00,
                                  e->mUnk_08[i].mUnk_02, 0, 18);
                    func_0208e334(mUnk_7088[i], 0);
                }
            } else {
                func_0208e458(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4));
                func_0208e2fc(mUnk_7088[i], 0, 200);
                func_0208e334(mUnk_7088[i], 1);
            }
            if (i < 14) {
                func_0202a148(mUnk_70c8[i], i);
            }
        }
    }
    func_0207ba68(mUnk_818c);
    func_0207b724(mUnk_818c);
    mUnk_8180 = 8;
}

void MenuFile::func_0207c088() {
    Unk020ea5c4 *e;
    s32 i;
    e = &data_020ea5c4[mUnk_818c];
    if (e != 0) {
        for (i = 0; i < e->mUnk_04; i++) {
            if (mUnk_7088[i]->mUnk_80 == 0 && mUnk_7088[i]->mUnk_7f == 0 && i == e->mUnk_04 - 1 &&
                mUnk_7088[0]->mUnk_80 == 0 && mUnk_7088[0]->mUnk_7f == 0) {
                mUnk_8180 = 4;
                mUnk_8188 = mUnk_818c;
                func_0207b038();
            }
        }
    }
}

void MenuFile::func_0207bfe8() {
    if (mUnk_818c == 1) {
        func_0208e2fc(mUnk_7088[4], 0x102, 106);
        func_0208e350(mUnk_7088[4], 4);
        func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[4] + 4), 1, 0, 0, 64, 28);
        func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[4], 4), 176, 106, 0, 18);
        func_0208e334(mUnk_7088[4], 0);
        func_0207ba68(mUnk_818c);
        func_0207b724(mUnk_818c);
    } else {
        func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[4], 4), 0x102, 106, 0, 18);
    }
    mUnk_8180 = 10;
}

void MenuFile::func_0207bf94() {
    if (mUnk_7088[4]->mUnk_80 == 0 && mUnk_7088[4]->mUnk_7f == 0) {
        mUnk_8188 = mUnk_818c;
        mUnk_8180 = 4;
        func_0207ba68(mUnk_8188);
        func_0207b038();
        func_0207b724(mUnk_8188);
    }
}

void MenuFile::func_0207be3c() {
    Unk020ea5c4 *e;
    s32 i;
    u8 d;
    s32 y;
    e = &data_020ea5c4[mUnk_8188];
    if (e != 0) {
        for (i = 0; i < e->mUnk_04; i++) {
            if (i < 1) {
                y = func_02029eec((Obj *) ((u8 *) mUnk_7088[i] + 4));
                func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), (u16) func_02029ef4((u8 *) mUnk_7088[i] + 4),
                              (u16) y, 0, 18);
            } else {
                d = 0;
                if (mUnk_8198 > 0 && i == 2 && mUnk_8188 != 1 && mUnk_8188 != 11) {
                    d = 20;
                }
                if (mUnk_8198 == 0) {
                    func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), e->mUnk_08[1].mUnk_00,
                                  e->mUnk_08[1].mUnk_02, d, 18);
                } else if (mUnk_8198 == 1 && (mUnk_8188 == 1 || mUnk_8188 == 11)) {
                    func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), e->mUnk_08[1].mUnk_00,
                                  e->mUnk_08[1].mUnk_02, d, 18);
                } else if (i == 1) {
                    func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), e->mUnk_08[1].mUnk_00,
                                  e->mUnk_08[1].mUnk_02, d, 18);
                } else {
                    s32 r = func_02029eec((Obj *) ((u8 *) mUnk_7088[2] + 4));
                    s32 t = func_02029ef4((u8 *) mUnk_7088[2] + 4);
                    func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), t, r, d, 18);
                }
            }
        }
    }
    mUnk_8180 = 12;
}

void MenuFile::func_0207bd4c() {
    Unk020ea5c4 *e;
    s32 i;
    e = &data_020ea5c4[mUnk_8188];
    if (e != 0) {
        for (i = 0; i < e->mUnk_04; i++) {
            if (mUnk_7088[i]->mUnk_80 == 0 && mUnk_7088[i]->mUnk_7f == 0 && i == e->mUnk_04 - 1 &&
                mUnk_7088[1]->mUnk_80 == 0 && mUnk_7088[1]->mUnk_7f == 0 && mUnk_7088[2]->mUnk_80 == 0 &&
                mUnk_7088[2]->mUnk_7f == 0) {
                if (mUnk_8188 == 1 || mUnk_8188 == 11) {
                    if (mUnk_818c == 1 || mUnk_818c == 11) {
                        mUnk_8180 = 7;
                    } else {
                        mUnk_8180 = 13;
                        mUnk_81a7 = 1;
                    }
                } else if (mUnk_818c == 1 || mUnk_818c == 11) {
                    if (mUnk_8198 == 1) {
                        mUnk_8180 = 13;
                    } else {
                        mUnk_8180 = 6;
                    }
                } else if (mUnk_8198 == 1) {
                    mUnk_8180 = 7;
                } else {
                    mUnk_8180 = 6;
                }
            }
        }
    }
}

void MenuFile::func_0207bc10() {
    s32 n;
    s16 l;
    s32 i;
    s32 t;
    s16 x;
    s16 y;
    n = data_020ea5c4[mUnk_8188].mUnk_04;
    if (mUnk_8188 == 1 || mUnk_8188 == 11) {
        l = data_020ea5c4[mUnk_818c].mUnk_08[1].mUnk_00;
        for (i = 0; i < n; i++) {
            if (mUnk_7088[i]->mUnk_80 == 0 && mUnk_7088[i]->mUnk_7f == 0) {
                t = func_02029ef4((u8 *) mUnk_7088[i] + 4);
                x = t;
                y = func_02029eec((Obj *) ((u8 *) mUnk_7088[i] + 4));
                if ((s16) t > l) {
                    x -= 18;
                    if (x < l) {
                        x = l;
                    }
                    func_0208e2fc(mUnk_7088[i], x, y);
                } else if (l == func_02029ef4((u8 *) mUnk_7088[0] + 4)) {
                    mUnk_8180 = 7;
                }
            }
        }
    } else {
        for (i = 0; i < n; i++) {
            if (mUnk_7088[i]->mUnk_80 == 0 && mUnk_7088[i]->mUnk_7f == 0) {
                t = func_02029ef4((u8 *) mUnk_7088[i] + 4);
                x = t;
                y = func_02029eec((Obj *) ((u8 *) mUnk_7088[i] + 4));
                if ((s16) t < 176) {
                    x += 18;
                    if (x > 176) {
                        x = 176;
                    }
                    func_0208e2fc(mUnk_7088[i], x, y);
                } else if (func_02029ef4((u8 *) mUnk_7088[0] + 4) == 176) {
                    mUnk_8180 = 7;
                }
            }
        }
    }
}

void MenuFile::func_0207bb48() {
    Unk020ea5c4 *e;
    s32 i;
    e = &data_020ea5c4[mUnk_8188];
    if (e != 0) {
        for (i = 0; i < e->mUnk_04; i++) {
            if (i < 0) {
                func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), -82,
                              func_02029eec((Obj *) ((u8 *) mUnk_7088[i] + 4)), (u8) (i << 2), 18);
            } else if (i == 0) {
                func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), 0x102,
                              func_02029eec((Obj *) ((u8 *) mUnk_7088[i] + 4)), 0, 18);
            } else {
                func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), 0x102,
                              func_02029eec((Obj *) ((u8 *) mUnk_7088[i] + 4)), (u8) ((5 - i) << 2), 18);
            }
        }
    }
    mUnk_8180 = 15;
}

static inline void func_0207c108_inline(TouchShadowObj *a, s16 b) {
    a->mUnk_50 = b;
    a->mUnk_52 = b;
}

void MenuFile::func_0207babc() {
    Unk020ea5c4 *e;
    e = &data_020ea5c4[mUnk_8188];
    if (e != 0) {
        if (mUnk_7088[1]->mUnk_80 == 0 && mUnk_7088[1]->mUnk_7f == 0 && mUnk_7088[0]->mUnk_80 == 0 &&
            mUnk_7088[0]->mUnk_7f == 0) {
            mUnk_8180 = 0;
            mUnk_8188 = mUnk_818c;
            mUnk_81ad = 1;
            func_0208cca4(this, 1, 1, 10, 0);
            func_02065ccc(data_020f458c, 16);
        }
    }
}

void MenuFile::func_0207ba68(s32 a) {
    Unk020ea5c4 *e;
    s32 i;
    e = &data_020ea5c4[a];
    if (e != 0) {
        for (i = 0; i < e->mUnk_04; i++) {
            func_0207b7c0(a, i);
        }
        for (; i < 14; i++) {
            func_02029f10(mUnk_70c8[i], 0, 200);
            func_02029f5c(mUnk_70c8[i], 1);
        }
    }
}

void MenuFile::func_0207b7c0(s32 a, s32 b) {
    s32 i;
    Unk020ea5c4 *e;
    Unk020f4fd0 *g;
    u16 *w;
    u32 *q;
    u32 m;
    u16 h;
    if (b < 14) {
        i = b;
        if (func_0202a140((Obj *) ((u8 *) mUnk_7088[b] + 4)) == 6 ||
            func_0202a140((Obj *) ((u8 *) mUnk_7088[b] + 4)) == 7) {
            if (b == 1) {
                i = b + 10;
            } else {
                i = b + 9;
            }
        }
        e = &data_020ea5c4[a];
        if (i < 11) {
            func_02096610(&mUnk_3f90, 8, 2, (u32 *) ((u8 *) this + 0x3d10));
        } else {
            func_02096610(&mUnk_3f90, 10, 2, (u32 *) ((u8 *) this + 0x3d10));
        }
        g = func_0207b7c0_inline2();
        func_02096468(&mUnk_3f90, g->mUnk_00);
        switch (func_0202a140((Obj *) ((u8 *) mUnk_7088[b] + 4))) {
            case 0:
                func_02096608(&mUnk_3f90, 1, 9, 0);
                break;
            case 1:
                func_02096608(&mUnk_3f90, 3, 5, 0);
                break;
            case 2:
                func_02096608(&mUnk_3f90, 2, 6, 0);
                break;
            case 3:
            case 6:
                func_02096608(&mUnk_3f90, 1, 7, 0);
                break;
            case 4:
            case 7:
                func_02096608(&mUnk_3f90, 1, 8, 0);
                break;
        }
        mUnk_3f90.mUnk_00 &= ~2;
        func_020965f8(&mUnk_3f90, 0, 0);
        func_020965e8(&mUnk_3f90, 0, 0);
        func_02096524(&mUnk_3f90);
        w = func_02097f74(data_020f474c, 22, e->mUnk_0c[b]);
        func_02096594(&mUnk_3f90, w);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        q = mUnk_3f90.mUnk_04;
        m = mUnk_70c8[0]->mUnk_20->mUnk_00->mUnk_00;
        h = mUnk_3f90.mUnk_08;
        if (i < 11) {
            GX_LoadOBJ(q, m + (b << 9), h);
        } else {
            GX_LoadOBJ(q, m + (((i - 11) * 20 + 176) << 5), h);
        }
        func_02029f10(mUnk_70c8[b], 0, 200);
        func_0202a148(mUnk_70c8[b], i);
        func_0208e448((CursorObjBase *) ((u8 *) mUnk_7088[b] + 4), mUnk_70c8[b], 0, 4);
        if (e->mUnk_0c[b] != 0xd40001) {
            func_02029f5c(mUnk_70c8[b], 0);
        } else {
            func_02029f5c(mUnk_70c8[b], 1);
        }
    }
}

void MenuFile::func_0207b724(s32 a) {
    s32 i;
    s32 k;
    switch (a) {
        case 7:
            for (i = 1; i < 10; i++) {
                func_0202a148(mUnk_7100[i], data_020e8600[i]);
                func_0208e448((CursorObjBase *) ((u8 *) mUnk_7088[i + 1] + 4), mUnk_7100[i], 24, 8);
            }
            break;
        case 14:
            for (i = 1; i < 10; i++) {
                func_0202a148(mUnk_7100[i], data_020e8600[i]);
                func_0208e448((CursorObjBase *) ((u8 *) mUnk_7088[i + 1] + 4), mUnk_7100[i], 24, 8);
            }
            break;
        default:
            for (i = 1, k = 0; i < 10; i++) {
                func_02029f10(mUnk_7100[i], k, 200);
            }
            break;
    }
}

void MenuFile::func_0207b554() {
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    u16 h;
    if ((mUnk_8188 == 1 || mUnk_8188 == 11) && (mUnk_818c == 1 || mUnk_818c == 11)) {
        if (mUnk_81a0 != 0) {
            func_0208e140(mUnk_707c[0], 64, 9);
            func_0208e020(mUnk_707c[0], 0);
            mUnk_707c[0]->mUnk_69 = 1;
        } else {
            func_0208e020(mUnk_707c[0], 1);
            mUnk_707c[0]->mUnk_69 = 0;
        }
        if (mUnk_81a2 > mUnk_81a0 + 7) {
            func_0208e140(mUnk_707c[1], 64, 143);
            func_0208e020(mUnk_707c[1], 0);
            mUnk_707c[1]->mUnk_69 = 1;
        } else {
            func_0208e020(mUnk_707c[1], 1);
            mUnk_707c[1]->mUnk_69 = 0;
        }
        n = mUnk_81a4;
        if (mUnk_7fca[mUnk_81a0 + n] != 0) {
            func_0208e140(mUnk_707c[2], 32, n * 16 + 32);
            func_0208e020(mUnk_707c[2], 0);
            mUnk_707c[2]->mUnk_69 = 1;
        } else {
            func_0208e020(mUnk_707c[2], 1);
        }
    } else {
        for (i = 0, k = 0; i < 3; i++) {
            func_0208e020(mUnk_707c[i], 1);
            mUnk_707c[i]->mUnk_69 = k;
        }
    }
    for (i = 0, j = 0; i < 7; i++) {
        func_02029f10(mUnk_7128[i], 16 - mUnk_8190, i * 16 + 32);
        if (16 - mUnk_8190 >= 0) {
            h = mUnk_7fca[mUnk_81a0 + i];
            if (mUnk_8178 < 11) {
                if (h != 0 && func_02079fbc(h) != 0) {
                    func_02029f5c(mUnk_7128[i], j);
                } else {
                    func_02029f5c(mUnk_7128[i], 1);
                }
            } else {
                if (h != 0 && func_02079f04(h) != 0) {
                    func_02029f5c(mUnk_7128[i], j);
                } else {
                    func_02029f5c(mUnk_7128[i], 1);
                }
            }
        } else {
            func_02029f5c(mUnk_7128[i], 1);
        }
    }
}

static inline s32 func_0207b038_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_0207b038_inline2() {
    FSFile f;
    u32 n;
    s32 s;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_0207b038_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

void MenuFile::func_0207b038() {
    u16 *r;
    u16 *p;
    u16 h;
    u32 q;
    Unk020f4fd0 *g;
    func_02029f10(mUnk_7100[0], 0, 200);
    func_02096610(&mUnk_3f90, 12, 2, &mUnk_11d0);
    g = func_0207b038_inline2();
    func_02096468(&mUnk_3f90, g->mUnk_00);
    func_02096608(&mUnk_3f90, 1, 2, 3);
    mUnk_3f90.mUnk_00 &= ~2;
    r = (u16 *) func_020b20e8(200);
    switch (mUnk_8178) {
        case 1:
            switch (mUnk_817c) {
                case 46:
                    func_02090248(0, r, 0xd4005f, 1);
                    break;
                case 47:
                    func_02090248(func_02090248(0, r, 0xd40061, 0), r, 0xd4005f, 1);
                    break;
            }
            break;
        case 12:
            switch (mUnk_817c) {
                case 46:
                    func_02090248(func_02090248(0, r, 0xd40060, 0), r, 0xd4005f, 1);
                    break;
                case 47:
                    func_02090248(func_02090248(0, r, 0xd40061, 0), r, 0xd4005f, 1);
                    break;
            }
            break;
        case 2:
        case 13:
            func_02090248(func_02090248(func_02090248(0, r, 0xd40033, 0), r, 0xd40071, 0), r,
                          data_020e9338[mUnk_817c - 1], 1);
            break;
        case 3:
            func_02090248(func_02090248(func_02090248(0, r, 0xd40034, 0), r, 0xd40071, 0), r,
                          data_020e94d0[mUnk_817c - 10], 1);
            break;
        case 6:
            func_02090248(0, r, data_020e9560[mUnk_817c - 10], 1);
            break;
        case 7:
        case 15:
            func_02090248(func_02090248(0, r, 0xd40038, 0), r, 0xd40071, 1);
            func_02029f10(mUnk_7100[0], 220, 4);
            func_0202a148(mUnk_7100[0], mUnk_817c - 28);
            break;
        case 8:
        case 16:
            switch (mUnk_817c) {
                case 49:
                    func_02090248(0, r, 0xd40063, 1);
                    break;
                case 50:
                    func_02090248(0, r, 0xd40064, 1);
                    break;
            }
            break;
        case 9:
        case 17:
            switch (mUnk_817c) {
                case 51:
                    func_02090248(0, r, 0xd40066, 1);
                    break;
                case 52:
                    func_02090248(0, r, 0xd40067, 1);
                    break;
            }
            break;
        case 10:
            func_02090248(0, r, 0xd40037, 1);
            break;
    }
    func_020965f8(&mUnk_3f90, 2, 0);
    func_020965e8(&mUnk_3f90, 0, 3);
    func_02096524(&mUnk_3f90);
    func_020965c8(&mUnk_3f90, r);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    h = mUnk_3f90.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_6fc4)) + 0x260;
    func_020b6674(data_020f5008, 63, (s32) mUnk_3f90.mUnk_04, q, h);
    if ((u32) mUnk_8188 <= 1) {
        p = func_02097f74(data_020f474c, 22, 0xd4007b);
    } else if (mUnk_8188 == 11) {
        p = func_02097f74(data_020f474c, 22, 0xd4007c);
    } else {
        p = func_02097f74(data_020f474c, 22, 0xd4007d);
    }
    func_02096610(&mUnk_3f90, 28, 2, (u32 *) ((u8 *) &mUnk_11d0 + 0x300));
    g = func_0207b038_inline2();
    func_02096468(&mUnk_3f90, g->mUnk_00);
    func_02096608(&mUnk_3f90, 1, 2, 3);
    mUnk_3f90.mUnk_00 &= ~2;
    func_020965f8(&mUnk_3f90, 2, 0);
    func_020965e8(&mUnk_3f90, 0, 3);
    func_02096524(&mUnk_3f90);
    func_02096594(&mUnk_3f90, p);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    h = mUnk_3f90.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_6fc4)) + 0x560;
    func_020b6674(data_020f5008, 63, (s32) mUnk_3f90.mUnk_04, q, h);

    func_020b20b0(r);
}

static inline void func_0207acdc_inline(Unk02096248 *a, u8 *p, u32 o) {
    o = o << 5;
    o &= ~3;
    func_02096610(a, 19, 2, (u32 *) (p + o));
}

static inline Unk02096248B *func_0207acdc_inline3(UnkStruct_020e89dc *e) {
    FSFile f;
    u32 n;
    const char *u;
    s32 s;
    Unk02096248B *r = new Unk02096248B;
    if (r != 0) {
        u8 a = e->mUnk_0d;
        s = e->mUnk_08;
        u = e->mUnk_04;
        r->mUnk_08 = e->mUnk_0c;
        r->mUnk_09 = a;
        func_020b46d8(&f, u);
        n = func_020b4554(&f);
        r->mUnk_00 = (u8 *) func_020b20e8(n);
        func_020b44a0(&f, r->mUnk_00, 0);
        DC_FlushRange(r->mUnk_00, n);
        func_020b45b8(&f, (const char *) s);
        n = func_020b4554(&f);
        r->mUnk_04 = (u8 *) func_020b20e8(n);
        func_020b44a0(&f, r->mUnk_04, 0);
        DC_FlushRange(r->mUnk_04, n);
        if ((f.mStat & 0x10) != 0 ? 1 : 0) {
            FS_CloseFile(&f);
        }
    }
    return r;
}

static inline Unk020f4fd0 *func_0207acdc_inline2() {
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        g->mUnk_00 = func_0207acdc_inline3(e);
    }
    return g;
}

static inline s32 func_0207acdc_inline4(u16 *w, s32 v) {
    s32 t = func_02090248(0, w, 0xd4007e, 0);
    t = func_020901d4(t, w, v, 3, 1, 0);
    t = func_02090248(t, w, 0xd40071, 0);
    return t;
}

void MenuFile::func_0207acdc() {
    Unk020f4fd0 *g;
    u16 *p;
    u16 *o;
    s32 a;
    s32 b;
    s32 i;
    s32 t;
    u16 v1;
    u16 v;
    u16 *w;
    u32 q;
    w = (u16 *) func_020b20e8(200);
    a = 63;
    b = 0;
    for (i = 0; i < 7; i++) {
        func_0207acdc_inline(&mUnk_3f90, (u8 *) this + 0x1bd0, b);
        g = func_0207acdc_inline2();
        func_02096468(&mUnk_3f90, g->mUnk_00);
        if (((mUnk_81a0 + i) & 1) != 0) {
            func_02096608(&mUnk_3f90, 1, 2, 3);
        } else {
            func_02096608(&mUnk_3f90, 1, 2, 4);
        }
        mUnk_3f90.mUnk_00 &= ~2;
        v1 = mUnk_7fca[mUnk_81a0 + i];
        if (v1 != 0) {
            if (mUnk_8178 < 11) {
                Unk0207e554C c = mUnk_7150.mUnk_04[v1];
                if (v1 != 0) {
                    t = func_0207acdc_inline4(w, v1);
                    if (func_0207a018(v1) != 0 || func_02079fbc(v1) != 0) {
                        if (c.mUnk_02 == 213) {
                            p = func_02098000(data_020f474c, c.mUnk_02, mUnk_81ac);
                        } else {
                            p = func_02098000(data_020f474c, c.mUnk_02, 0);
                        }
                        func_0209026c(t, w, p, 1);
                    } else {
                        func_02090248(t, w, 0xd40070, 1);
                    }
                } else {
                    func_0209026c(0, w, data_020e8548, 1);
                }
            } else {
                Unk0207e554B d = mUnk_7150.mUnk_08[v1];
                if (v1 != 0) {
                    t = func_02090248(func_020901d4(0, w, v1, 2, 1, 0), w, 0xd40071, 0);
                    p = func_02097f74(data_020f474c, 1, data_020f4734->mUnk_04[d.mUnk_00].mUnk_04);
                    func_0209026c(t, w, p, 1);
                } else {
                    func_0209026c(0, w, data_020e8548, 1);
                }
            }
            o = w;
        } else {
            o = data_020e8548;
        }
        func_020965f8(&mUnk_3f90, 16, 0);
        func_020965e8(&mUnk_3f90, 0, 3);
        func_02096524(&mUnk_3f90);
        func_020965c8(&mUnk_3f90, o);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        v = mUnk_3f90.mUnk_08;
        q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_6fec)) + (a << 5);
        func_020b6674(data_020f5008, 64, (s32) mUnk_3f90.mUnk_04, q, v);
        a += 38;
        b += 38;
    }
    func_020b20b0(w);
}

static inline s32 func_02079dd8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_0207a9a0_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void MenuFile::func_0207ac7c(s32 a) {
    s32 b;
    s32 c;
    s32 i;
    if (a > 0) {
        b = mUnk_81a2;
        for (i = 0; i < a; i++) {
            c = mUnk_81a0 + 8;
            if (c > b) {
                break;
            }
            mUnk_81a0++;
            if (c == b) {
                break;
            }
            if (mUnk_7fca[c] == 0) {
                break;
            }
        }
    } else if (a < 0) {
        mUnk_81a0 = mUnk_81a0 + a;
        if (mUnk_81a0 < 0) {
            mUnk_81a0 = 0;
        }
    }
}

void MenuFile::func_0207abcc(s32 a, s32 b, s32 c, s32 d, s32 e) {
    mUnk_8180 = 5;
    mUnk_8184 = a;
    mUnk_818c = b;
    if (d != 0) {
        mUnk_8178 = d;
        data_020f4724->mUnk_2d4 = d;
    }
    if (e != 0) {
        mUnk_817c = e;
        data_020f4724->mUnk_2d8 = e;
    }
    switch (c) {
        case 0:
            OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(31);
            break;
        case 1:
            OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(30);
            break;
        case 2:
            OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(31);
            break;
        case 3:
            OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(32);
            break;
        case 4:
            OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(36);
            break;
    }
}

void MenuFile::func_0207ab7c(s32 a) {
    if (mUnk_7150.mUnk_14 == 0 && a == 10) {
        mUnk_81a5 = 0;
    }
    if (func_02083c0c(&mUnk_7150, a) != 0) {
        mUnk_81ae = 1;
    }
    func_0207a9a0();
    func_0207acdc();
    func_02078c98(1);
}

void MenuFile::func_0207a9a0() {
    Unk020b4f84 u;
    FSFile f;
    void *n;
    Unk0207e554F *p;
    if (mUnk_8178 == 0) {
        return;
    }
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_8178 < 11) {
        func_020b45b8(&f, "menu/pokemon_sort.dat");
        n = func_020b20e8(func_0207a9a0_inline(&f, 1));
        func_020b44a0(&f, n, 0);
        DC_FlushRange(n, func_020b4554(&f));
        func_020b5148(&u, n, func_020b4554(&f));
        p = (Unk0207e554F *) func_020b4fb0(&u, "pokemon_sort");
    } else {
        func_020b45b8(&f, "menu/yakumono_sort.dat");
        n = func_020b20e8(func_0207a9a0_inline(&f, 1));
        func_020b44a0(&f, n, 0);
        DC_FlushRange(n, func_020b4554(&f));
        func_020b5148(&u, n, func_020b4554(&f));
        p = (Unk0207e554F *) func_020b4fb0(&u, "yakumono_sort");
    }
    MI_CpuFill8(mUnk_7fca, 0, 0x1ac);
    mUnk_81a0 = 0;
    mUnk_81a2 = 0;
    mUnk_81a4 = 0;
    switch (mUnk_8178) {
        case 1:
            func_0207a7f4(p);
            break;
        case 2:
            func_0207a788(p);
            break;
        case 8:
            func_0207a728(p);
            break;
        case 9:
            func_0207a6c8(p);
            break;
        case 3:
            func_0207a630();
            break;
        case 6:
            func_0207a524();
            break;
        case 7:
            func_0207a418();
            break;
        case 10:
            func_0207a3ac(p);
            break;
        case 12:
            func_0207a350();
            break;
        case 13:
            func_0207a2e4(p);
            break;
        case 15:
            func_0207a1a8();
            break;
        case 16:
            func_0207a148(p);
            break;
        case 17:
            func_0207a0e8(p);
            break;
    }
    func_020b20b0(n);
    if (func_02079dd8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

u16 MenuFile::func_0207a8c0(Unk0207e554F *a, u16 b) {
    switch (mUnk_817c) {
        case 49:
            return a[b].mUnk_06;
        case 50:
            return a[b].mUnk_04;
        case 51:
            return a[b].mUnk_02;
        case 52:
            return a[b].mUnk_00;
        case 48:
            return a[b].mUnk_08;
        case 1:
            return a[b].mUnk_0a;
        case 2:
            return a[b].mUnk_0c;
        case 3:
            return a[b].mUnk_0e;
        case 4:
            return a[b].mUnk_10;
        case 5:
            return a[b].mUnk_12;
        case 6:
            return a[b].mUnk_14;
        case 7:
            return a[b].mUnk_16;
        case 8:
            return a[b].mUnk_18;
        case 9:
            return a[b].mUnk_1a;
        case 0:
        default:
            return 0;
    }
}

void MenuFile::func_0207a7f4(Unk0207e554F *a) {
    s32 r = mUnk_7150.mUnk_0c;
    u16 k = 0;
    s32 j;
    u16 v;
    switch (mUnk_817c) {
        case 46:
            for (j = 0; j < 213; j++) {
                while (k < 214) {
                    k = k + 1;
                    if (r != 0) {
                        if (func_0207a018(k) != 0 || func_02079fbc(k) != 0) {
                            r = r - 1;
                        }
                        mUnk_7fca[j] = k;
                        mUnk_81a2 = mUnk_81a2 + 1;
                        break;
                    }
                }
                if (k >= 214) {
                    break;
                }
            }
            break;
        case 47:
            for (j = 0; j < 213; j++) {
                while (k <= 214) {
                    v = func_0207a8c0(a, k);
                    k = k + 1;
                    if (func_0207a018(v) != 0 || func_02079fbc(v) != 0) {
                        mUnk_7fca[j] = v;
                        mUnk_81a2 = mUnk_81a2 + 1;
                        break;
                    }
                }
                if (k >= 214) {
                    break;
                }
            }
            break;
    }
}

void MenuFile::func_0207a788(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 214; j++) {
        while (k <= 214) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_0207a018(v) != 0 || func_02079fbc(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 215;
            }
        }
        if (k > 214) {
            break;
        }
    }
}

void MenuFile::func_0207a728(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 214; j++) {
        while (k <= 214) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_02079fbc(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 215;
            }
        }
        if (k > 214) {
            break;
        }
    }
}

void MenuFile::func_0207a6c8(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 214; j++) {
        while (k <= 214) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_02079fbc(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 215;
            }
        }
        if (k > 214) {
            break;
        }
    }
}

void MenuFile::func_0207a630() {
    u16 k;
    s32 j;
    u16 t = mUnk_817c - 10;
    if (mUnk_817c < 10 || t > 16) {
        return;
    }
    k = 0;
    for (j = 0; j < 214; j++) {
        while (k < 213) {
            k = k + 1;
            Unk0207e554C v = mUnk_7150.mUnk_04[k];
            if ((v.mUnk_08 == t || v.mUnk_09 == t) && func_02079fbc(k) != 0) {
                mUnk_7fca[j] = k;
                mUnk_81a2 = mUnk_81a2 + 1;
                break;
            }
        }
        if (k >= 214) {
            break;
        }
    }
}

void MenuFile::func_0207a524() {
    u16 k;
    s32 j;
    u16 t = mUnk_817c - 10;
    if (mUnk_817c < 10 || mUnk_817c > 27) {
        return;
    }
    k = 0;
    if (mUnk_817c == 27) {
        for (j = 0; j < 214; j++) {
            while (k < 213) {
                k = k + 1;
                Unk0207e554C v = mUnk_7150.mUnk_04[k];
                if ((v.mUnk_00 == 191 || v.mUnk_00 == 193) && func_02079fbc(k) != 0) {
                    mUnk_7fca[j] = k;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            }
            if (k >= 214) {
                break;
            }
        }
    } else {
        for (j = 0; j < 214; j++) {
            while (k < 213) {
                k = k + 1;
                Unk0207e554C v = mUnk_7150.mUnk_04[k];
                if (v.mUnk_00 != 0 && t == data_020f398c->mUnk_00[v.mUnk_00].mUnk_00->mUnk_30->mUnk_0c &&
                    func_02079fbc(k) != 0) {
                    mUnk_7fca[j] = k;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            }
            if (k >= 214) {
                break;
            }
        }
    }
}

void MenuFile::func_0207a418() {
    s32 t;
    u16 k;
    s32 j;
    switch (mUnk_817c) {
        case 28:
            t = 2;
            break;
        case 29:
            t = 3;
            break;
        case 30:
            t = 4;
            break;
        case 31:
            t = 5;
            break;
        case 32:
            t = 6;
            break;
        case 33:
            t = 7;
            break;
        case 34:
            t = 10;
            break;
        case 35:
            t = 9;
            break;
        case 36:
            t = 13;
            break;
        case 37:
            t = 14;
            break;
        case 38:
            t = 28;
            break;
        case 40:
            t = 17;
            break;
        case 42:
            t = 18;
            break;
        case 43:
            t = 24;
            break;
        case 44:
            t = 23;
            break;
        case 45:
            t = 30;
            break;
        default:
            return;
    }
    k = 0;
    for (j = 0; j < 214; j++) {
        while (k < 213) {
            k = k + 1;
            Unk0207e554C v = mUnk_7150.mUnk_04[k];
            if (v.mUnk_00 != 0 && t == data_020f398c->mUnk_00[v.mUnk_00].mUnk_00->mUnk_2c->mUnk_08 &&
                func_02079fbc(k) != 0) {
                mUnk_7fca[j] = k;
                mUnk_81a2 = mUnk_81a2 + 1;
                break;
            }
        }
        if (k >= 214) {
            break;
        }
    }
}

void MenuFile::func_0207a3ac(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 214; j++) {
        while (k <= 214) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_0207a018(v) != 0 || func_02079fbc(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 215;
            }
        }
        if (k > 214) {
            break;
        }
    }
}

void MenuFile::func_0207a350() {
    u16 k = 0;
    s32 j = 0;
    s16 *q = &mUnk_81a2;
    for (; j < 46; j++) {
        while (k < 46) {
            k = k + 1;
            if (func_02079f60(k) != 0 || func_02079f04(k) != 0) {
                mUnk_7fca[j] = k;
                *q = *q + 1;
                break;
            }
        }
        if (k > 46) {
            break;
        }
    }
}

void MenuFile::func_0207a2e4(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 47; j++) {
        while (k <= 47) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_02079f60(v) != 0 || func_02079f04(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 48;
            }
        }
        if (k > 47) {
            break;
        }
    }
}

void MenuFile::func_0207a1a8() {
    s32 t;
    u16 k;
    s32 j;
    s32 x;
    s32 y;
    switch (mUnk_817c) {
        case 28:
            t = 2;
            break;
        case 29:
            t = 3;
            break;
        case 30:
            t = 4;
            break;
        case 31:
            t = 5;
            break;
        case 32:
            t = 6;
            break;
        case 33:
            t = 7;
            break;
        case 34:
            t = 10;
            break;
        case 35:
            t = 9;
            break;
        case 36:
            t = 13;
            break;
        case 37:
            t = 14;
            break;
        default:
            return;
    }
    k = 0;
    for (j = 0; j < 46; j++) {
        while (k < 46) {
            k = k + 1;
            Unk0207e554B v = mUnk_7150.mUnk_08[k];
            for (x = 0; x < 4; x++) {
                for (y = 0; y < 4; y++) {
                    if (t == ((Unk020f4734B *) ((u8 *) data_020f4734->mUnk_04 + v.mUnk_00 * 80))
                                 ->mUnk_20[x]
                                 .mUnk_04[y]
                                 .mUnk_00) {
                        if (func_02079f60(k) != 0 || func_02079f04(k) != 0) {
                            mUnk_7fca[j] = k;
                            mUnk_81a2 = mUnk_81a2 + 1;
                        }
                        x = 4;
                        y = x;
                    }
                }
            }
            if (mUnk_7fca[j] != 0) {
                break;
            }
        }
        if (k > 46) {
            break;
        }
    }
}

void MenuFile::func_0207a148(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 47; j++) {
        while (k <= 47) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_02079f04(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 48;
            }
        }
        if (k > 47) {
            break;
        }
    }
}

void MenuFile::func_0207a0e8(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 47; j++) {
        while (k <= 47) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_02079f04(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 48;
            }
        }
        if (k > 47) {
            break;
        }
    }
}

void MenuFile::func_0207a074() {
    switch (mUnk_81a7) {
        case 1:
        case 4:
            mUnk_8190 += 16;
            if (mUnk_8190 > 160) {
                mUnk_8190 = 160;
                mUnk_81a7 = 0;
            }
            break;
        case 2:
            mUnk_8190 -= 16;
            if (mUnk_8190 < 0) {
                mUnk_8190 = 0;
                mUnk_81a7 = 0;
            }
            break;
    }
    func_020b66c8(data_020f5008, 97, mUnk_8190 & 0x1ff, 0);
}

s32 MenuFile::func_0207a018(s32 a) {
    Unk0207e554C v = mUnk_7150.mUnk_04[a];
    if (func_02019250(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], v.mUnk_02) == 1) {
        return 1;
    }
    return 0;
}

s32 MenuFile::func_02079fbc(s32 a) {
    Unk0207e554C v = mUnk_7150.mUnk_04[a];
    if (func_02019218(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], v.mUnk_02) == 1) {
        return 1;
    }
    return 0;
}

s32 MenuFile::func_02079f60(s32 a) {
    Unk0207e554B v = mUnk_7150.mUnk_08[a];
    if (func_0201920c(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], v.mUnk_00) == 1) {
        return 1;
    }
    return 0;
}

s32 MenuFile::func_02079f04(s32 a) {
    Unk0207e554B v = mUnk_7150.mUnk_08[a];
    if (func_02019208(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], v.mUnk_00) == 1) {
        return 1;
    }
    return 0;
}

void MenuFile::func_02079dd8() {
    Unk020b4f84 u;
    FSFile f;
    u32 n;
    u32 m;
    u8 *p;
    Unk0202ba08C *c;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_6fbc == 0) {
        func_020b45b8(&f, data_020eb158);
        n = func_020b4554(&f);
        func_020b45b8(&f, data_020eb170);
        m = func_020b4554(&f);
        if (n < m) {
            n = func_020b4554(&f);
        }
        mUnk_6fbc = func_020b20e8(((n >> 2) + 1) << 2);
        func_0202b6f4((Unk0202ba08 *) &mUnk_7014, 0x800);
        func_0202b688((Unk0202ba08 *) &mUnk_7014, mUnk_5fb4);
        func_0202b5c8((Unk0202ba08 *) &mUnk_7014, 5, 0x2800, 0x60, 0x800);
    }
    if (mUnk_7150.mUnk_14 != 0) {
        func_020b45b8(&f, data_020eb158);
    } else {
        func_020b45b8(&f, data_020eb170);
    }
    func_020b44a0(&f, mUnk_6fbc, 0);
    DC_FlushRange(mUnk_6fbc, func_020b4554(&f));
    func_020b5148(&u, mUnk_6fbc, func_020b4554(&f));
    p = func_020b4f84(&u, 0);
    c = ((Unk0202ba08B *) p)->mUnk_04;
    if (mUnk_7150.mUnk_14 == 0) {
        c->mUnk_04 = 0x1060;
    }
    func_0202b708((Unk0202ba08 *) &mUnk_7014, (Unk0202ba08B *) p, 5, 0, 0);
    if (func_02079dd8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuFile::func_02079d88() {
    if (mUnk_7150.mUnk_14 != 0) {
        func_0207932c(mUnk_7fca[mUnk_81a0 + mUnk_81a4]);
    } else {
        func_02078df0(mUnk_7fca[mUnk_81a0 + mUnk_81a4]);
    }
}

static inline s32 func_0207932c_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk02096248B *func_0207932c_inline3(UnkStruct_020e89dc *e) {
    FSFile f;
    u32 n;
    const char *u;
    s32 s;
    Unk02096248B *r = new Unk02096248B;
    if (r != 0) {
        u8 a = e->mUnk_0d;
        s = e->mUnk_08;
        u = e->mUnk_04;
        r->mUnk_08 = e->mUnk_0c;
        r->mUnk_09 = a;
        func_020b46d8(&f, u);
        n = func_020b4554(&f);
        r->mUnk_00 = (u8 *) func_020b20e8(n);
        func_020b44a0(&f, r->mUnk_00, 0);
        DC_FlushRange(r->mUnk_00, n);
        func_020b45b8(&f, (const char *) s);
        n = func_020b4554(&f);
        r->mUnk_04 = (u8 *) func_020b20e8(n);
        func_020b44a0(&f, r->mUnk_04, 0);
        DC_FlushRange(r->mUnk_04, n);
        if (func_0207932c_inline(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    return r;
}

static inline Unk020f4fd0 *func_0207932c_inline2() {
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        g->mUnk_00 = func_0207932c_inline3(e);
    }
    return g;
}

void MenuFile::func_0207932c(s32 a) {
    u16 *r = (u16 *) func_020b20e8(200);
    u16 t = 125;
    Unk0207e554C v = mUnk_7150.mUnk_04[a];
    u32 b = v.mUnk_02;
    Unk020f4fd0 *g;
    u16 *p;
    void *w;
    s32 x;
    s32 y;
    if (mUnk_81a5 != 0) {
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        g = func_0207932c_inline2();
        func_02096468(&mUnk_3f90, g->mUnk_00);
        func_02096608(&mUnk_3f90, 2, 3, 1);
        mUnk_3f90.mUnk_00 &= ~2;
        func_020965f8(&mUnk_3f90, 2, 0);
        func_020965e8(&mUnk_3f90, 0, 3);
        if (func_02079fbc(a) == 0) {
            x = func_02090248(0, r, 0xd40070, 0);
        } else {
            x = func_0209026c(
                0, r, b == 0xd5 ? func_02097fc4(data_020f474c, b, mUnk_81ac) : func_02097fc4(data_020f474c, b, 0), 0);
        }
        func_02090248(x, r, 0xd4002d, 1);
        func_02096524(&mUnk_3f90);
        func_020965c8(&mUnk_3f90, r);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0xfa0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_020965f8(&mUnk_3f90, 2, 0);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40077);
        func_020965c8(&mUnk_3f90, p);
        if (func_02079fbc(a) == 0) {
            func_02090248(0, r, 0xd40070, 1);
        } else {
            u16 c = v.mUnk_04;
            y = func_02090248(func_020900d4(0, r, c / 100, 0), r, 0xd40089, 0);
            func_02090248(func_020901d4(y, r, c % 100, 2, 1, 0), r, 0xd4008a, 1);
        }
        mUnk_3f90.mUnk_0b = 40;
        func_020965c8(&mUnk_3f90, r);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x13a0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_020965f8(&mUnk_3f90, 2, 0);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40078);
        func_020965c8(&mUnk_3f90, p);
        if (func_02079fbc(a) == 0) {
            x = func_02090248(0, r, 0xd40070, 0);
        } else {
            u16 d = v.mUnk_06;
            y = func_02090248(func_020900d4(0, r, d / 10, 0), r, 0xd4006d, 0);
            x = func_020901d4(y, r, d % 10, 1, 1, 0);
        }
        func_02090248(x, r, 0xd4006f, 1);
        mUnk_3f90.mUnk_0b = 40;
        func_020965c8(&mUnk_3f90, r);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x17a0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40074);
        func_020965c8(&mUnk_3f90, p);
        mUnk_3f90.mUnk_0b = 40;
        if (func_02079fbc(a) == 0) {
            func_02090248(0, r, 0xd40070, 1);
            func_020965c8(&mUnk_3f90, r);
        } else {
            u8 q = v.mUnk_09;
            u8 o = v.mUnk_08;
            if (o == q) {
                func_02090248(0, r, data_020e94d0[o], 1);
                func_020965c8(&mUnk_3f90, r);
            } else {
                mUnk_3f90.mUnk_00 &= ~2;
                x = func_02090248(0, r, data_020e94d0[o], 0);
                x = func_02090248(x, r, 0xd40072, 0);
                func_02090248(x, r, data_020e94d0[q], 1);
                func_020965c8(&mUnk_3f90, r);
                mUnk_3f90.mUnk_00 &= ~2;
            }
        }
        func_02096608(&mUnk_3f90, 2, 3, 1);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x1ba0, mUnk_3f90.mUnk_08);
        t += 0x80;
    } else {
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        g = func_0207932c_inline2();
        func_02096468(&mUnk_3f90, g->mUnk_00);
        func_02096608(&mUnk_3f90, 2, 3, 1);
        mUnk_3f90.mUnk_00 &= ~2;
        func_020965f8(&mUnk_3f90, 2, 0);
        func_020965e8(&mUnk_3f90, 0, 3);
        x = func_02090248(0, r, 0xd40073, 0);
        x = func_02090248(x, r, 0xd4007e, 0);
        func_020901d4(x, r, a, 3, 1, 1);
        func_02096524(&mUnk_3f90);
        func_020965c8(&mUnk_3f90, r);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0xfa0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40079);
        func_020965c8(&mUnk_3f90, p);
        mUnk_3f90.mUnk_0b = 75;
        if (func_02079fbc(a) == 0) {
            p = func_02097f74(data_020f474c, 22, 0xd40070);
            func_020965c8(&mUnk_3f90, p);
        } else {
            p = func_02097f74(data_020f474c, 22, data_020e94d0[data_020f398c->mUnk_00[v.mUnk_00].mUnk_00->mUnk_02]);
            func_020965c8(&mUnk_3f90, p);
        }
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x13a0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40075);
        func_020965c8(&mUnk_3f90, p);
        if (func_02079fbc(a) == 0) {
            mUnk_3f90.mUnk_0b = 75;
            p = func_02097f74(data_020f474c, 22, 0xd40070);
            func_020965c8(&mUnk_3f90, p);
        } else if (data_020f398c->mUnk_00[v.mUnk_00].mUnk_00->mUnk_2c->mUnk_08 == 0) {
            mUnk_3f90.mUnk_0b = 75;
            p = func_02097f74(data_020f474c, 22, 0xd40056);
            func_020965c8(&mUnk_3f90, p);
        }
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x17a0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40076);
        func_020965c8(&mUnk_3f90, p);
        if (func_02079fbc(a) == 0) {
            func_02090248(0, r, 0xd40070, 1);
        } else if (v.mUnk_00 != 0) {
            func_02090248(0, r, data_020e9560[data_020f398c->mUnk_00[v.mUnk_00].mUnk_00->mUnk_30->mUnk_0c], 1);
        } else {
            func_0209026c(0, r, data_020e8548, 1);
        }
        mUnk_3f90.mUnk_0b = 75;
        func_020965c8(&mUnk_3f90, r);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x1ba0, mUnk_3f90.mUnk_08);
        t += 0x80;
    }
    func_02096610(&mUnk_3f90, 10, 2, &mUnk_0050);
    func_02096524(&mUnk_3f90);
    if (func_0207a018(a) != 0 || func_02079fbc(a) != 0) {
        if (b == 0xd5) {
            func_02096594(&mUnk_3f90, func_02098000(data_020f474c, b, mUnk_81ac));
        } else {
            func_02096594(&mUnk_3f90, func_02098000(data_020f474c, b, 0));
        }
    } else {
        func_02096594(&mUnk_3f90, func_02097f74(data_020f474c, 22, 0xd40070));
    }
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    func_020c4af4(mUnk_3f90.mUnk_04, t << 5, mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 15, 2, &mUnk_0050);
    func_02096608(&mUnk_3f90, 2, 4, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_02096524(&mUnk_3f90);
    func_020965c8(&mUnk_3f90, func_02097f74(data_020f474c, 22, 0xd4007f));
    func_020901d4(0, r, mUnk_7150.mUnk_10, 3, 0, 1);
    mUnk_3f90.mUnk_0b = 80;
    func_020965c8(&mUnk_3f90, r);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    w = mUnk_3f90.mUnk_04;
    func_020c4bc4(w, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_703c)) + 0x20,
                  mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 28, 5, &mUnk_0050);
    if (func_02079fbc(a) == 0) {
        p = func_02097f74(data_020f474c, 22, 0xd40070);
    } else {
        p = func_02097f74(data_020f474c, 20, b);
    }
    func_020965f8(&mUnk_3f90, 2, 3);
    func_020965e8(&mUnk_3f90, 0, 5);
    func_02096608(&mUnk_3f90, 2, 4, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_02096524(&mUnk_3f90);
    func_020965c8(&mUnk_3f90, p);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    w = mUnk_3f90.mUnk_04;
    func_020c4bc4(w, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_703c)) + 0x3e0,
                  mUnk_3f90.mUnk_08);
    func_020b20b0(r);
}

static inline s32 func_02078df0_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_02078df0_inline2() {
    FSFile f;
    u32 n;
    s32 s;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_02078df0_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

void MenuFile::func_02078df0(u16 a) {
    u16 *r = (u16 *) func_020b20e8(200);
    Unk0207e554B v = mUnk_7150.mUnk_08[a];
    Unk020f4fd0 *g;
    u16 *t;
    void *w;
    func_02096610(&mUnk_3f90, 14, 2, &mUnk_0050);
    g = func_02078df0_inline2();
    func_02096468(&mUnk_3f90, g->mUnk_00);
    func_02096608(&mUnk_3f90, 2, 3, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_020965f8(&mUnk_3f90, 2, 0);
    func_020965e8(&mUnk_3f90, 0, 3);
    func_02096524(&mUnk_3f90);
    func_02096594(&mUnk_3f90, func_02097f74(data_020f474c, 22, 0xd40004));
    func_020964f8(&mUnk_3f90);
    func_02096594(&mUnk_3f90, func_02097f74(data_020f474c, 22, 0xd40005));
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    func_020c4af4(mUnk_3f90.mUnk_04, 0x1060, mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 14, 2, &mUnk_0050);
    g = func_02078df0_inline2();
    func_02096468(&mUnk_3f90, g->mUnk_00);
    func_02096608(&mUnk_3f90, 2, 3, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_020965f8(&mUnk_3f90, 2, 0);
    func_020965e8(&mUnk_3f90, 0, 3);
    func_02096524(&mUnk_3f90);
    func_02096594(&mUnk_3f90, data_020e8548);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    func_020c4af4(mUnk_3f90.mUnk_04, 0x13e0, mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 13, 2, &mUnk_0050);
    g = func_02078df0_inline2();
    func_02096468(&mUnk_3f90, g->mUnk_00);
    func_02096608(&mUnk_3f90, 2, 3, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_020965f8(&mUnk_3f90, 2, 0);
    func_020965e8(&mUnk_3f90, 0, 3);
    t = func_02097f74(data_020f474c, 1, data_020f4734->mUnk_04[v.mUnk_00].mUnk_04);
    func_02096524(&mUnk_3f90);
    func_02096594(&mUnk_3f90, t);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    func_020c4af4(mUnk_3f90.mUnk_04, 0x1760, mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 15, 2, &mUnk_0050);
    func_020901d4(func_02090248(0, r, 0xd4007f, 0), r, mUnk_7150.mUnk_10, 2, 0, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_02096608(&mUnk_3f90, 2, 4, 1);
    func_02096524(&mUnk_3f90);
    func_020965c8(&mUnk_3f90, r);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    w = mUnk_3f90.mUnk_04;
    func_020c4bc4(w, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_703c)) + 0x20,
                  mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 28, 5, &mUnk_0050);
    func_020965f8(&mUnk_3f90, 2, 3);
    func_020965e8(&mUnk_3f90, 0, 5);
    t = func_02097f74(data_020f474c, 2, data_020f4734->mUnk_04[v.mUnk_00].mUnk_1c);
    func_02096608(&mUnk_3f90, 2, 4, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_02096524(&mUnk_3f90);
    func_020965c8(&mUnk_3f90, t);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    w = mUnk_3f90.mUnk_04;
    func_020c4bc4(w, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_703c)) + 0x3e0,
                  mUnk_3f90.mUnk_08);
    func_020b20b0(r);
}

void MenuFile::func_02078cdc() {
    switch (mUnk_81a6) {
        case 1:
            mUnk_8194 -= 64;
            if (mUnk_8194 <= 0) {
                mUnk_8194 += 512;
            }
            if (mUnk_8194 < 256) {
                mUnk_8194 = 256;
                mUnk_81a6 = 3;
                func_02079dd8();
            }
            break;
        case 4:
            mUnk_8194 -= 64;
            if (mUnk_8194 <= 0) {
                mUnk_8194 += 512;
            }
            if (mUnk_8194 < 256) {
                mUnk_8194 = 256;
                mUnk_81a6 = 5;
            }
            break;
        case 3:
            func_02079d88();
            func_020789b4();
            func_02078ac0();
            mUnk_81a6 = 2;
            mUnk_7168.mUnk_0e4c = 3;
            mUnk_7168.mUnk_0e50 = 4;
            mUnk_7168.mUnk_0e52 = 0;
            func_02065c30(data_020f458c, 16);
            break;
        case 2:
            mUnk_8194 -= 64;
            if (mUnk_8194 < 0) {
                mUnk_8194 = 0;
                mUnk_81a6 = 0;
                mUnk_81ae = 0;
            }
            break;
        case 5:
            break;
    }
    func_020b66c8(data_020f5008, 128, mUnk_8194 & 0x1ff, 0);
}

void MenuFile::func_02078c98(u8 a) {
    if (mUnk_81a6 == 0) {
        mUnk_81a6 = a;
        mUnk_7168.mUnk_0e4c = 4;
        mUnk_7168.mUnk_0e50 = 4;
        mUnk_7168.mUnk_0e52 = 0;
        func_02065ccc(data_020f458c, 16);
    }
}

void MenuFile::func_02078b74() {
    s32 i;
    u16 a;
    if (mUnk_81af != 0) {
        if (mUnk_81a5 == 0) {
            for (i = 0; i < 3; i++) {
                func_02029f10(mUnk_7144[i], i * 16 + 194 - mUnk_8194, 88);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            func_02029f10(mUnk_7144[i], i * 40 + 144 - mUnk_8194, 72);
        }
    }
    a = mUnk_7fca[mUnk_81a0 + mUnk_81a4];
    if (mUnk_7150.mUnk_14 != 0) {
        Unk0207e554C v = mUnk_7150.mUnk_04[a];
        func_020701d0(data_020f4724, (v.mUnk_0a + 67 - mUnk_8194) & 0x1ff, v.mUnk_0c + 112);
    } else {
        Unk0207e554B v = mUnk_7150.mUnk_08[a];
        func_020701d0(data_020f4724, (v.mUnk_04 + 63 - mUnk_8194) & 0x1ff, v.mUnk_06 + 106);
    }
}

enum Unk02078ac0A { Unk02078ac0A_0 };

void MenuFile::func_02078ac0() {
    u16 a = mUnk_7fca[mUnk_81a0 + mUnk_81a4];
    Unk0207e554C v = mUnk_7150.mUnk_04[a];
    Unk02078ac0A g = (Unk02078ac0A) v.mUnk_00;
    u16 c = v.mUnk_02;
    if (g != 0 && (func_0207a018(a) != 0 || func_02079fbc(a) != 0)) {
        if (c == 213) {
            func_02070318(data_020f4724, mUnk_81ac);
            mUnk_81ac = mUnk_81ac + 1;
            if (mUnk_81ac == 4) {
                mUnk_81ac = 0;
            }
        } else {
            func_02070578(data_020f4724, c, 0);
        }
    } else {
        func_0207018c(data_020f4724, 1);
    }
}

void MenuFile::func_020789b4() {
    u16 a = mUnk_7fca[mUnk_81a0 + mUnk_81a4];
    s32 c;
    s32 d;
    s32 e;
    if (mUnk_7150.mUnk_14 != 0) {
        Unk0207e554C v = mUnk_7150.mUnk_04[a];
        u32 b = v.mUnk_00;
        s32 i;
        for (i = 0; i < 3; i++) {
            func_02029f5c(mUnk_7144[i], 1);
        }
        if (mUnk_81a5 == 0 && b != 0) {
            c = func_0208cc4c(this, data_020f398c->mUnk_00[b].mUnk_00->mUnk_2c->mUnk_08);
            d = func_0202c408(data_020f398c, b);
            if (c != -1) {
                if (func_02079fbc(a) == 1) {
                    e = 0;
                    for (i = 0; i < d; i++) {
                        func_02029f10(mUnk_7144[i], i * 16 + 194 - mUnk_8194, 88);
                        func_0202a148(mUnk_7144[i], c);
                        func_02029f5c(mUnk_7144[i], e);
                    }
                }
            }
        }
        mUnk_81af = 1;
    } else {
        mUnk_81af = 0;
    }
}

CaptureWinObj::CaptureWinObj(s16 a, s16 b)
    : mUnk_04(0), mUnk_08(0), mUnk_0c(0), mUnk_0e(a), mUnk_10(b), mUnk_12(0), mUnk_14(0), mUnk_16(0), mUnk_18(0),
      mUnk_1a(0) {}

CaptureWinObj::~CaptureWinObj() {
    if (mUnk_04 != 0) {
        delete (Unk0207890cB *) mUnk_04;
    }
    if (mUnk_08 != 0) {
        func_020b20b0(mUnk_08);
    }
}

static inline u32 func_02077398_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_02077398_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void CaptureWinObj::func_02078718() {
    Obj *p = mUnk_04;
    if (p != 0) {
        switch (mUnk_0c) {
            case 1:
                if (mUnk_1a != 0) {
                    mUnk_1a = mUnk_1a - 1;
                } else {
                    mUnk_0c = 2;
                    func_02029e84(mUnk_04);
                    func_0202a148(mUnk_04, 0);
                    mUnk_1a = 8;
                }
                break;
            case 2:
                if (mUnk_0e > mUnk_12) {
                    mUnk_0e = mUnk_0e - 16;
                    if (mUnk_0e < mUnk_12) {
                        mUnk_0e = mUnk_12;
                    }
                } else if (mUnk_0e < mUnk_12) {
                    mUnk_0e = mUnk_0e + 16;
                    if (mUnk_0e > mUnk_12) {
                        mUnk_0e = mUnk_12;
                    }
                }
                if (mUnk_10 > mUnk_14) {
                    mUnk_10 = mUnk_10 - 16;
                    if (mUnk_10 < mUnk_14) {
                        mUnk_10 = mUnk_14;
                    }
                } else if (mUnk_10 < mUnk_14) {
                    mUnk_10 = mUnk_10 + 16;
                    if (mUnk_10 > mUnk_14) {
                        mUnk_10 = mUnk_14;
                    }
                }
                if (mUnk_0e == mUnk_12 && mUnk_10 == mUnk_14) {
                    mUnk_1a = mUnk_1a - 1;
                    if (mUnk_1a == 0) {
                        mUnk_0c = 3;
                        func_02029e84(mUnk_04);
                        func_0202a148(mUnk_04, 1);
                    }
                }
                break;
            case 3:
                if (func_0202a074(p) != 0) {
                    func_020786c4(mUnk_0e, mUnk_10);
                }
                break;
            case 4:
                func_v4();
                break;
            case 5:
                mUnk_0c = 6;
                func_02029e84(mUnk_04);
                func_0202a148(mUnk_04, 3);
                func_v3();
                break;
            case 6:
                if (func_0202a074(p) != 0) {
                    mUnk_0c = 7;
                    func_02029e84(mUnk_04);
                    func_0202a148(mUnk_04, 0);
                    mUnk_1a = 8;
                }
                break;
            case 7:
                if (mUnk_1a != 0) {
                    mUnk_1a = mUnk_1a - 1;
                } else {
                    if (mUnk_0e > mUnk_12) {
                        mUnk_0e = mUnk_0e - 16;
                        if (mUnk_0e < mUnk_12) {
                            mUnk_0e = mUnk_12;
                        }
                    } else if (mUnk_0e < mUnk_12) {
                        mUnk_0e = mUnk_0e + 16;
                        if (mUnk_0e > mUnk_12) {
                            mUnk_0e = mUnk_12;
                        }
                    }
                    if (mUnk_10 > mUnk_14) {
                        mUnk_10 = mUnk_10 - 16;
                        if (mUnk_10 < mUnk_14) {
                            mUnk_10 = mUnk_14;
                        }
                    } else if (mUnk_10 < mUnk_14) {
                        mUnk_10 = mUnk_10 + 16;
                        if (mUnk_10 > mUnk_14) {
                            mUnk_10 = mUnk_14;
                        }
                    }
                    if (mUnk_0e == mUnk_12 && mUnk_10 == mUnk_14) {
                        mUnk_0c = 0;
                    }
                }
                break;
        }
        func_02029f10(mUnk_04, mUnk_0e + mUnk_16, mUnk_10 + mUnk_18);
    }
}

void CaptureWinObj::func_020786ec(s32 a, s32 b, s32 c, u8 d) {
    if (d != 0) {
        func_020785e4(1, a, b);
        mUnk_1a = c;
    } else {
        func_020786c4(a, b);
    }
}

void CaptureWinObj::func_020786c4(s32 a, s32 b) {
    mUnk_0c = 4;
    func_02029e84(mUnk_04);
    func_0202a148(mUnk_04, 2);
    func_v2();
    mUnk_0e = a;
    mUnk_10 = b;
}

void CaptureWinObj::func_020785fc(const char *a) {
    Unk020b4f84 c;
    FSFile d;
    s32 e;
    func_020b5124(&c);
    func_020cbe2c(&d);
    if (mUnk_08 == 0) {
        func_020b45b8(&d, a);
        mUnk_08 = func_020b20e8(func_02077398_inline(&d, 1));
        func_020b44a0(&d, mUnk_08, 0);
        DC_FlushRange(mUnk_08, func_020b4554(&d));
        func_020b5148(&c, mUnk_08, func_020b4554(&d));
        e = (s32) func_020b4f84(&c, 0);
        mUnk_04 = new Obj(0x1020);
        func_0202a088(mUnk_04, e, 2, 1);
        func_02029ee4(mUnk_04, 0);
        func_02029f10(mUnk_04, mUnk_0e, mUnk_10);
        func_02029f1c(mUnk_04, 1);
    }
    if (func_02077398_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

void CaptureWinObj::func_020785e4(s32 a, s32 b, s32 c) {
    mUnk_0c = a;
    if (b != -1) {
        mUnk_12 = b;
    }
    if (c != -1) {
        mUnk_14 = c;
    }
}

CaptureNameWinObj::CaptureNameWinObj(s16 a, s16 b) : CaptureWinObj(a, b) {
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_24 = 0;
}

CaptureNameWinObj::~CaptureNameWinObj() {
    if (mUnk_1c != 0) {
        func_020b20b0(mUnk_1c);
    }
}

void CaptureNameWinObj::func_020784ec() {
    Unk020b4f84 c;
    FSFile d;
    func_020785fc("menu/menu_capwin1.dat");
    if (mUnk_1c == 0) {
        func_020b5124(&c);
        func_020cbe2c(&d);
        func_020b45b8(&d, "menubg/menu_capwin1_paPalt.dat");
        mUnk_1c = func_020b20e8(func_02077398_inline(&d, 1));
        func_020b44a0(&d, mUnk_1c, 0);
        DC_FlushRange(mUnk_1c, func_020b4554(&d));
        func_020b5148(&c, mUnk_1c, func_020b4554(&d));
        mUnk_20 = (void **) func_020b4f84(&c, 0);
        if (func_02077398_inline2(&d)) {
            FS_CloseFile(&d);
        }
    }
}

void CaptureNameWinObj::func_v4() {
    if (mUnk_24 == 0) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, *mUnk_20, 32);
    } else if (mUnk_24 == 60) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 32, 32);
    } else if (mUnk_24 == 62) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 64, 32);
    } else if (mUnk_24 == 64) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 32, 32);
    } else if (mUnk_24 == 66) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, *mUnk_20, 32);
    } else if (mUnk_24 == 68) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 32, 32);
    } else if (mUnk_24 == 70) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 64, 32);
    } else if (mUnk_24 == 72) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 32, 32);
    } else if (mUnk_24 == 74) {
        mUnk_24 = -1;
    }
    mUnk_24 = mUnk_24 + 1;
}

void CaptureNameWinObj::func_v2() {
    mUnk_24 = 0;
}

void CaptureNameWinObj::func_v3() {}

enum Unk02078154A { Unk02078154A_0 };

CaptureTimeWinObj::CaptureTimeWinObj(s16 a, s16 b) : CaptureWinObj(a, b) {
    mUnk_1c = 0;
    mUnk_34 = 0;
}

CaptureTimeWinObj::~CaptureTimeWinObj() {
    for (s32 i = 0; i < 5; i++) {
        Obj *p = mUnk_20[i];
        if (p != 0) {
            delete p;
        }
    }
    if (mUnk_1c != 0) {
        func_020b20b0(mUnk_1c);
    }
}

void CaptureTimeWinObj::func_020782a0() {
    Unk020b4f84 c;
    FSFile d;
    s32 e;
    func_020785fc("menu/menu_capwin3.dat");
    if (mUnk_1c == 0) {
        func_020b5124(&c);
        func_020cbe2c(&d);
        func_020b45b8(&d, "menu/menu_capture.dat");
        mUnk_1c = func_020b20e8(func_02077398_inline(&d, 1));
        func_020b44a0(&d, mUnk_1c, 0);
        DC_FlushRange(mUnk_1c, func_020b4554(&d));
        func_020b5148(&c, mUnk_1c, func_020b4554(&d));
        e = (s32) func_020b4f84(&c, 0);
        mUnk_20[0] = new Obj(0x20);
        func_0202a088(mUnk_20[0], e, 1, 1);
        func_02029ee4(mUnk_20[0], 0);
        func_02029f5c(mUnk_20[0], 1);
        for (s32 i = 1; i < 5; i++) {
            mUnk_20[i] = new Obj(*mUnk_20[0]);
        }
        if (func_02077398_inline2(&d)) {
            FS_CloseFile(&d);
        }
    }
}

void CaptureTimeWinObj::func_v2() {
    func_02078154();
    for (s32 i = 0; i < 5; i++) {
        func_02029f5c(mUnk_20[i], 0);
    }
}

void CaptureTimeWinObj::func_02078238(s32 a, s32 b, s32 c, u32 d, u8 e) {
    switch (d) {
        case 0:
        case 8:
        case 11:
        case 14:
        case 15:
        case 17:
        case 18:
            return;
        default:
            func_020786ec(a, b, c, e);
            break;
    }
}

void CaptureTimeWinObj::func_v3() {
    for (s32 i = 0; i < 5; i++) {
        func_02029f5c(mUnk_20[i], 1);
    }
}

void CaptureTimeWinObj::func_v4() {
    func_02078154();
}

void CaptureTimeWinObj::func_02078154() {
    Unk02078154A b;
    s32 a;
    a = mUnk_16;
    b = (Unk02078154A) mUnk_18;
    func_0202a148(mUnk_20[0], mUnk_34 / 600 % 10);
    b = (Unk02078154A) (b + 125);
    func_02029f10(mUnk_20[0], a + 166, b);
    func_0202a148(mUnk_20[1], mUnk_34 / 60 % 10);
    func_02029f10(mUnk_20[1], a + 182, b);
    func_0202a148(mUnk_20[2], 10);
    func_02029f10(mUnk_20[2], a + 197, b);
    func_0202a148(mUnk_20[3], mUnk_34 % 60 * 100 / 600 + 11);
    func_02029f10(mUnk_20[3], a + 205, b);
    func_0202a148(mUnk_20[4], mUnk_34 % 60 * 100 / 60 % 10 + 11);
    func_02029f10(mUnk_20[4], a + 219, b);
}

void CaptureTimeWinObj::func_02078150(u32 a) {
    mUnk_34 = a;
}

CaptureExpWinObj::CaptureExpWinObj(s16 a, s16 b) : CaptureWinObj(a, b) {
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_24 = 0;
    mUnk_28 = 0;
    mUnk_2c = 0;
}

CaptureExpWinObj::~CaptureExpWinObj() {
    Obj *p = mUnk_20;
    if (p != 0) {
        delete p;
    }
    if (mUnk_1c != 0) {
        func_020b20b0(mUnk_1c);
    }
    if (mUnk_24 != 0) {
        func_020b20b0(mUnk_24);
    }
}

void CaptureExpWinObj::func_02077f80() {
    Unk020b4f84 c;
    FSFile d;
    s32 e;
    func_020785fc("menu/menu_capwin2.dat");
    func_020b5124(&c);
    func_020cbe2c(&d);
    if (mUnk_1c == 0) {
        func_020b45b8(&d, "menu/menu_capicon.dat");
        mUnk_1c = func_020b20e8(func_02077398_inline(&d, 1));
        func_020b44a0(&d, mUnk_1c, 0);
        DC_FlushRange(mUnk_1c, func_020b4554(&d));
        func_020b5148(&c, mUnk_1c, func_020b4554(&d));
        e = (s32) func_020b4f84(&c, 0);
        mUnk_20 = new Obj(0x60);
        func_0202a088(mUnk_20, e, 3, 1);
        func_02029ee4(mUnk_20, 0);
        func_02029f10(mUnk_20, -64, -200);
        func_02029f5c(mUnk_20, 0);
        func_02029f1c(mUnk_20, 1);
    }
    if (mUnk_24 == 0) {
        func_020b45b8(&d, "menubg/menu_capwin2_paPalt.dat");
        mUnk_24 = func_020b20e8(func_02077398_inline(&d, 1));
        func_020b44a0(&d, mUnk_24, 0);
        DC_FlushRange(mUnk_24, func_020b4554(&d));
        func_020b5148(&c, mUnk_24, func_020b4554(&d));
        mUnk_28 = (void **) func_020b4f84(&c, 0);
    }
    if (func_02077398_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

void CaptureExpWinObj::func_02077f08(s32 a, s32 b, s32 c, s32 d, u8 e) {
    switch (d) {
        case 0:
        case 8:
        case 11:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            return;
        case 5:
        case 6:
        case 10:
            func_0202a148(mUnk_20, 4);
            break;
        case 2:
        case 3:
        case 4:
        case 12:
            func_0202a148(mUnk_20, 0);
            break;
        case 1:
        case 7:
        case 9:
        case 13:
            func_0202a148(mUnk_20, 1);
            break;
    }
    func_020786ec(a, b, c, e);
}

void CaptureExpWinObj::func_v2() {
    func_02029f10(mUnk_20, 200, 47);
    mUnk_2c = 0;
}

void CaptureExpWinObj::func_v3() {
    func_02029f10(mUnk_20, -64, -200);
}

void CaptureExpWinObj::func_v4() {
    if (mUnk_2c == 0) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, *mUnk_28, 32);
    } else if (mUnk_2c == 60) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 32, 32);
    } else if (mUnk_2c == 62) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 64, 32);
    } else if (mUnk_2c == 64) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 32, 32);
    } else if (mUnk_2c == 66) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, *mUnk_28, 32);
    } else if (mUnk_2c == 68) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 32, 32);
    } else if (mUnk_2c == 70) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 64, 32);
    } else if (mUnk_2c == 72) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 32, 32);
    } else if (mUnk_2c == 74) {
        mUnk_2c = -1;
    }
    mUnk_2c = mUnk_2c + 1;
}

MenuCapture::MenuCapture(s32 *a)
    : MenuBase(*(Unk020737c8D *) a), mUnk_3b68(0), mUnk_3b6c(0), mUnk_3b70(0), mUnk_3b74(0), mUnk_3b78(0), mUnk_3ba0(0),
      mUnk_3bc8(0), mUnk_3bf0(0), mUnk_3c18(0), mUnk_3c1c(0), mUnk_3c20(0), mUnk_3c24(0), mUnk_3c28(0), mUnk_3c2c(0),
      mUnk_3c30(0), mUnk_3c34(80, -28), mUnk_3c5c(0x138, 127), mUnk_3c94(0x138, 47), mUnk_3cc4(0), mUnk_3cc6(15),
      mUnk_3cc7(0), mUnk_3cc8(0), mUnk_3cc9(0), mUnk_3cca(0), mUnk_3ccc(0), mUnk_3cce(0), mUnk_3cd0(0), mUnk_3cd2(0),
      mUnk_3cd4(0), mUnk_3cd6(0), mUnk_3cd8(0, 3), mUnk_3d48(0, 2), mUnk_3db8(-1), mUnk_3dbc(-1), mUnk_3dc0(0),
      mUnk_3dc4(0), mUnk_3dc5(0) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    mUnk_3c34.func_020784ec();
    mUnk_3c5c.func_020782a0();
    mUnk_3c94.func_02077f80();
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020200cc(this, 22);
    func_020b66c8(data_020f5008, 128, 0, 0);
    func_020b66c8(data_020f5008, 129, 0, 0);
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 2;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 1;
    func_020b45b8(&d, "menubg/menu_capture1.dat");
    mUnk_3b6c = func_020b20e8(func_02077398_inline(&d, 1));
    func_020b44a0(&d, mUnk_3b6c, 0);
    DC_FlushRange(mUnk_3b6c, func_020b4554(&d));
    func_020b5148(&c, mUnk_3b6c, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, "menu_capture1Desc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_3ba0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_3ba0, &mUnk_1b68);
    func_0202b5c8((Unk0202ba08 *) &mUnk_3ba0, 4, 0x4000, 32, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_3ba0, e, 4, 0, 0);
    func_020b45b8(&d, "menubg/menu_capture3.dat");
    mUnk_3b70 = func_020b20e8(func_02077398_inline(&d, 1));
    func_020b44a0(&d, mUnk_3b70, 0);
    DC_FlushRange(mUnk_3b70, func_020b4554(&d));
    func_020b5148(&c, mUnk_3b70, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, "menu_capture3Desc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_3bc8, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_3bc8, &mUnk_2368);
    func_0202b5c8((Unk0202ba08 *) &mUnk_3bc8, 5, 0x2400, 0x60, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_3bc8, e, 5, 0, 0);
    func_020b45b8(&d, "menubg/menu_capture2.dat");
    mUnk_3b74 = func_020b20e8(func_02077398_inline(&d, 1));
    func_020b44a0(&d, mUnk_3b74, 0);
    DC_FlushRange(mUnk_3b74, func_020b4554(&d));
    func_020b5148(&c, mUnk_3b74, func_020b4554(&d));
    mUnk_3c24 = (Unk0202ba08B *) func_020b4fb0(&c, "menu_capture2Desc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_3bf0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_3bf0, &mUnk_3368);
    func_0202b5c8((Unk0202ba08 *) &mUnk_3bf0, 6, 0x1c00, 0x40, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_3bf0, mUnk_3c24, 6, 0, 0);
    func_020b45b8(&d, data_020e8580[0]);
    mUnk_3c20 = func_020b20e8(func_02077398_inline(&d, 1));
    if (a[5] != 0) {
        func_02076dd0(this, a[6], a[5], 0);
        func_0207675c(this);
    } else {
        func_020765e0(this, 0);
        func_02076508(this, 0);
    }
    func_02065b6c((s32) data_020f458c, 16, 2);
    if (func_02077398_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

MenuCapture::~MenuCapture() {
    Unk02077694C *t = (Unk02077694C *) this;
    func_0207018c(data_020f4724, 1);
    func_020701e4(data_020f4724);
    if (t->mUnk_3c20 != 0) {
        func_020b20b0(t->mUnk_3c20);
    }
    if (t->mUnk_3c1c != 0) {
        func_020b20b0(t->mUnk_3c1c);
    }
    if (t->mUnk_3c18 != 0) {
        func_020b20b0(t->mUnk_3c18);
    }
    if (t->mUnk_3b68 != 0) {
        func_020b20b0(t->mUnk_3b68);
    }
    if (t->mUnk_3b70 != 0) {
        func_020b20b0(t->mUnk_3b70);
    }
    if (t->mUnk_3b74 != 0) {
        func_020b20b0(t->mUnk_3b74);
    }
    if (t->mUnk_3b6c != 0) {
        func_020b20b0(t->mUnk_3b6c);
    }
    func_020b66c8(data_020f5008, 127, 0, 4);
    func_020b66c8(data_020f5008, 128, 0, 0);
    func_020b66c8(data_020f5008, 129, 0, 0);
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
}

s32 MenuCapture::func_v2() {
    Unk02077694C *t = (Unk02077694C *) this;
    s32 a;
    func_0208ea0c(&t->mUnk_3cd8);
    func_0208ea0c(&t->mUnk_3d48);
    t->mUnk_3c34.func_02078718();
    t->mUnk_3c5c.func_02078718();
    t->mUnk_3c94.func_02078718();
    t->mUnk_3cc6 += 1;
    if (t->mUnk_3cc6 >= 15) {
        t->mUnk_3cc6 = 0;
        t->mUnk_3cc7 += 1;
        if (t->mUnk_3cc7 >= 16) {
            t->mUnk_3cc7 = 0;
        }
        func_0202b638((Unk0202ba08 *) &t->mUnk_3bc8, 5, *t->mUnk_3c2c + (t->mUnk_3cc7 << 5), 32);
    }
    func_02076424(this);
    switch (t->mUnk_3dc4) {
        case 0:
            func_02076984(this);
            func_0207675c(this);
            if (func_020193c8(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]], 12) == 0) {
                mUnk_0014.mUnk_1f = 0;
            }
            func_0208cc78((MenuClearChecker *) this, 10);
            t->mUnk_3dc4 = 1;
        case 1:
            func_02076adc(this);
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
                a = func_v9(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                t->mUnk_3dbc = a;
                switch (t->mUnk_3dbc) {
                    case 19:
                    case 21:
                    case 23:
                    case 24:
                        data_020f18c8->vfunc_80(0);
                        func_0208e938(&t->mUnk_3cd8, (s8) (u8) t->mUnk_3dbc, 5, 5, 2, 4, 4);
                        t->mUnk_3dc4 = 2;
                        func_0208cca4(this, 0, 1, 8, 0);
                        t->mUnk_3dc0 = 16;
                        func_02065d68(data_020f458c, 16, 11, 5, 127);
                        func_02065ccc(data_020f458c, 16);
                        break;
                    case 18:
                    case 22:
                        t->mUnk_3dc4 = 2;
                        func_0208e938(&t->mUnk_3cd8, (s8) (u8) t->mUnk_3dbc, 4, 4, 2, 10, 5);
                        data_020f18c8->vfunc_81(0);
                        break;
                    case 20:
                        break;
                }
                if (func_v18() != 0) {
                    a = func_0208ea70(&t->mUnk_3d48, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                    if (a == 34) {
                        t->mUnk_3db8 = 0;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(35);
                        func_0208e938(&t->mUnk_3d48, (s8) (u8) a, 6, 6, 2, 10, 5);
                    }
                }
                a = func_0208ea70(&t->mUnk_3d48, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                switch (a) {
                    case 14:
                        t->mUnk_3db8 = 0;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(36);
                        func_0208e938(&t->mUnk_3d48, (s8) (u8) a, 6, 6, 2, 10, 5);
                        break;
                    case 15:
                        t->mUnk_3db8 = 1;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(37);
                        func_0208e938(&t->mUnk_3d48, (s8) (u8) a, 6, 6, 2, 10, 5);
                        break;
                }
            }
            break;
        case 2:
            if (func_v5() != 0) {
                if (t->mUnk_3dc0 != 0) {
                    return t->mUnk_3dc0;
                }
            }
            break;
    }
    return 20;
}

static inline s32 func_02075fcc_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_02075fcc_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline Unk020f4fd0 *func_02075fcc_inline3() {
    FSFile f;
    u32 n;
    s32 s;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 b = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = b;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_02075fcc_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

void MenuCapture::func_v4() {
    func_0208cca4(this, 0, 1, 16, 0);
    if (func_020193c8(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]], 12) == 0) {
        *OFFSET_PTR(s16, this, 0x1c) = 24;
        *OFFSET_PTR(s16, this, 0x1e) = -32;
    }
    func_02065d68(data_020f458c, 16, 11, 5, 127);
    func_02065ccc(data_020f458c, 16);
    ((Unk02077694C *) this)->mUnk_3dc0 = 0;
}

s32 MenuCapture::func_v5() {
    return func_0202025c(this);
}

s32 MenuCapture::func_v9(s32 a, s32 b) {
    Unk02077694C *t = (Unk02077694C *) this;
    u8 r;
    if (func_0208e8e8(&t->mUnk_3cd8)) {
        r = func_0208ea70(&t->mUnk_3cd8, a, b);
        if (r != 0) {
            return r;
        }
    }
    if (func_0208e8e8(&t->mUnk_3d48)) {
        r = func_0208ea70(&t->mUnk_3d48, a, b);
        if (r != 0) {
            return r;
        }
    }
    return -1;
}

void MenuCapture::func_v10(s32 a) {
    Unk02077694C *t = (Unk02077694C *) this;
    UnkStruct_0208802cD **p;
    s32 i;
    s32 j;
    s32 k;
    switch (a) {
        case 16:
            if (data_020f18c8->vfunc_21(0) == 0) {
                if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000 == 0) {
                    func_0208ee40(&t->mUnk_3cd8, 16, 0);
                } else {
                    func_0208ee40(&t->mUnk_3cd8, 17, 0);
                }
            } else {
                func_0208ee40(&t->mUnk_3cd8, 20, 0);
            }
            i = func_0208eac8(&t->mUnk_3cd8, 23);
            j = func_0208eac8(&t->mUnk_3cd8, 22);
            k = func_0208eac8(&t->mUnk_3cd8, 24);
            if (i == -1) {
                i = func_0208eac8(&t->mUnk_3cd8, 19);
            }
            if (i != -1) {
                if (t->mUnk_3cd8.mUnk_48[i] != 0) {
                    func_0208f5ec(t->mUnk_3cd8.mUnk_48[i], 0x116, 214);
                }
            }
            if (j != -1) {
                p = &t->mUnk_3cd8.mUnk_48[j];
                if (*p != 0) {
                    func_0208fbcc(*p, -24, 214);
                }
                if (*p != 0) {
                    func_0208f5ec(*p, -24, 214);
                }
            }
            if (k != -1) {
                p = &t->mUnk_3cd8.mUnk_48[k];
                if (*p != 0) {
                    func_0208fbcc(*p, 0x116, -24);
                }
                if (*p != 0) {
                    func_0208f5ec(*p, 0x116, -24);
                }
            }
            break;
        case 15:
            func_0208ee58(&t->mUnk_3d48, 15, 128, 96, 30, 0);
            t->mUnk_3db8 = -1;
            break;
    }
}

void MenuCapture::func_v11(s32 a) {
    Unk02077694C *t = (Unk02077694C *) this;
    switch (a) {
        case 16:
            func_0208e938(&t->mUnk_3cd8, 0, 6, 6, 2, 10, 5);
            break;
        case 15:
        case 18:
            func_0208e938(&t->mUnk_3d48, 0, 6, 6, 2, 10, 5);
            break;
    }
}

void MenuCapture::func_v12(s32 a) {
    Unk02077694C *t = (Unk02077694C *) this;
    s32 i = func_0208eac8(&t->mUnk_3cd8, (s8) a);
    UnkStruct_0208802cD **p;
    UnkStruct_0208802cD *q;
    if (i == -1) {
        if (a == 18) {
            i = func_0208eac8(&t->mUnk_3cd8, 22);
        } else if (a == 19) {
            i = func_0208eac8(&t->mUnk_3cd8, 23);
        } else if (a == 21) {
            i = func_0208eac8(&t->mUnk_3cd8, 24);
        }
    }
    if (i != -1) {
        p = &t->mUnk_3cd8.mUnk_48[i];
        q = *p;
        if (q != 0 && q->mUnk_cc1 == 1) {
            q->mUnk_ca0 = 1;
        }
        if (*p != 0) {
            func_0208f7d4(*p, 4, 0);
        }
        if (*p != 0) {
            func_0208f878((Unk0208f878 *) *p, 0);
        }
    }
}

void MenuCapture::func_v13(s32 a) {
    Unk02077694C *t = (Unk02077694C *) this;
    s32 i = func_0208eac8(&t->mUnk_3cd8, (s8) a);
    UnkStruct_0208802cD **p;
    UnkStruct_0208802cD *q;
    if (i == -1) {
        if (a == 18) {
            i = func_0208eac8(&t->mUnk_3cd8, 22);
        } else if (a == 19) {
            i = func_0208eac8(&t->mUnk_3cd8, 23);
        } else if (a == 21) {
            i = func_0208eac8(&t->mUnk_3cd8, 24);
        }
    }
    if (i != -1) {
        p = &t->mUnk_3cd8.mUnk_48[i];
        q = *p;
        if (q != 0 && q->mUnk_cc1 == 1) {
            q->mUnk_ca0 = 4;
        }
        if (*p != 0) {
            func_0208f7d4(*p, 4, 0);
        }
    }
}

void MenuCapture::func_v14() {
    func_v13(18);
    func_v13(19);
}

void MenuCapture::func_v15() {
    func_v10(16);
    func_v12(19);
    func_v13(21);
}

void MenuCapture::func_v16(s32 a) {
    Unk02077694C *t = (Unk02077694C *) this;
    t->mUnk_3c5c.func_02078150(a);
}

void MenuCapture::func_v17(s32 a, s32 b) {
    Unk02077694C *t = (Unk02077694C *) this;
    s32 i = func_0208eac8(&t->mUnk_3cd8, (s8) a);
    UnkStruct_0208802cD **p;
    if (i == -1) {
        if (a == 18) {
            i = func_0208eac8(&t->mUnk_3cd8, 22);
        } else if (a == 19) {
            i = func_0208eac8(&t->mUnk_3cd8, 23);
        } else if (a == 21) {
            i = func_0208eac8(&t->mUnk_3cd8, 24);
        }
    }
    if (i != -1) {
        p = &t->mUnk_3cd8.mUnk_48[i];
        if (*p != 0) {
            func_0208f878((Unk0208f878 *) *p, b);
        }
        if (*p != 0) {
            func_0208f674((Unk0208f674 *) *p, b == 0);
        }
    }
}

void MenuCapture::func_v21(s32 a, s32 b) {
    Unk02077694C *t = (Unk02077694C *) this;
    t->mUnk_3cd0 = a;
    t->mUnk_3ccc = b;
    *OFFSET_PTR(s32, this, 0x28) = b;
    *OFFSET_PTR(s32, this, 0x2c) = a;
}

enum Unk02076dd0A { Unk02076dd0A_0 };

void func_02076dd0(void *a, u16 b, u16 c, u8 d) {
    Unk02077694C *t = (Unk02077694C *) a;
    u8 e;
    if (t->mUnk_3cce == 0) {
        t->mUnk_3cca = c;
        t->mUnk_3cce = b;
        if ((u16) (t->mUnk_3cca + 0xffe4) <= 1) {
            if (d == 0) {
                func_02070418(data_020f4724, t->mUnk_3cca, data_020ead1c, 0);
                t->mUnk_3cc8 = 4;
            } else {
                func_02070418(data_020f4724, t->mUnk_3cca, "walk_standObjDesc", 1);
                t->mUnk_3cc8 = 3;
            }
            func_020701d0(data_020f4724, 78, 130 - t->mUnk_3cd2);
        } else {
            func_02070578(data_020f4724, t->mUnk_3cca, 0);
            if (d == 0) {
                func_020701d0(data_020f4724, 78, 130);
                t->mUnk_3cc8 = 4;
            } else {
                func_020701d0(data_020f4724, 144, 0);
                t->mUnk_3cc8 = 1;
            }
        }
        Unk02076dd0A f = (Unk02076dd0A) t->mUnk_3cce;
        e = data_020f398c->mUnk_00[f].mUnk_00->mUnk_30->mUnk_0c;
        t->mUnk_3c34.func_020786ec(80, 20, 32, d);
        t->mUnk_3c5c.func_02078238(200, 127, 16, e, d);
        t->mUnk_3c94.func_02077f08(200, 47, 10, e, d);
        func_020765e0(a, e);
        func_02076508(a, e);
        t->mUnk_3cc9 = 0;
    }
}

void MenuCapture::func_v22() {
    Unk02077694C *t = (Unk02077694C *) this;
    if ((u16) (t->mUnk_3cca + 0xffe4) <= 1) {
        func_02070418(data_020f4724, t->mUnk_3cca, "stand_walkObjDesc", 1);
        func_020701d0(data_020f4724, 78, 130 - t->mUnk_3cd2);
        t->mUnk_3cc8 = 6;
    } else {
        t->mUnk_3cc8 = 5;
        t->mUnk_3cc9 = 0;
    }
    t->mUnk_3c34.func_020785e4(5, 80, -28);
    t->mUnk_3c5c.func_020785e4(5, 0x138, 127);
    t->mUnk_3c94.func_020785e4(5, 0x138, 47);
    func_020765e0(this, 0);
    func_02076508(this, 0);
    if (t->mUnk_3cd0 == 0) {
        *OFFSET_PTR(s32, this, 0x28) = 0;
        *OFFSET_PTR(s32, this, 0x2c) = 0;
    }
}

void func_02076adc(void *a) {
    Unk02077694C *t = (Unk02077694C *) a;
    s32 b;
    s32 c;
    switch (t->mUnk_3cc8) {
        case 0:
            if (t->mUnk_3cd0 != 0) {
                func_02076dd0(a, t->mUnk_3cd0, t->mUnk_3ccc, 1);
                t->mUnk_3cd0 = 0;
                t->mUnk_3ccc = 0;
                func_0207675c(a);
            }
            break;
        case 1:
            t->mUnk_3cc9 += 1;
            b = (s16) func_020701b8((Unk0207018c *) data_020f4724);
            c = (s16) func_020701a0((Unk0207018c *) data_020f4724);
            c = (s16) (c + t->mUnk_3cc9 / 3 * 2);
            func_020701d0(data_020f4724, (s16) (b - 4), c);
            if ((s16) (b - 4) <= 78) {
                t->mUnk_3cc9 = 0;
                t->mUnk_3cc8 = 2;
                func_020701d0(data_020f4724, 78, 130);
            }
            break;
        case 3:
            if (func_02070174((Unk0207018c *) data_020f4724) != 0) {
                func_02070418(data_020f4724, t->mUnk_3cca, data_020ead1c, 1);
                t->mUnk_3cc8 = 4;
            }
            func_020701d0(data_020f4724, 78, 130 - t->mUnk_3cd2);
            break;
        case 2: {
            t->mUnk_3cc9 += 1;
            if (t->mUnk_3cc9 < 5) {
                s32 f[5] = {0, 3, 5, 4, 2};
                func_020701d0(data_020f4724, 78, 130 - f[t->mUnk_3cc9]);
            } else {
                func_020701d0(data_020f4724, 78, 130);
                t->mUnk_3cc8 = 4;
            }
            break;
        }
        case 4:
            func_020701d0(data_020f4724, 78, 130 - t->mUnk_3cd2);
            if (t->mUnk_3cd0 != 0) {
                ((MenuCapture *) a)->func_v22();
            }
            break;
        case 5:
            t->mUnk_3cc9 += 1;
            b = (s16) func_020701b8((Unk0207018c *) data_020f4724);
            c = (s16) func_020701a0((Unk0207018c *) data_020f4724);
            c = (s16) (c - (4 - t->mUnk_3cc9 / 3));
            func_020701d0(data_020f4724, (s16) (b - 2), c);
            if ((s16) (b - 2) <= -8) {
                t->mUnk_3cc8 = 0;
                t->mUnk_3cca = 0;
                t->mUnk_3cce = 0;
                func_0207018c(data_020f4724, 1);
            }
            break;
        case 6:
            func_020701d0(data_020f4724, 78, 130 - t->mUnk_3cd2);
            if (func_02070174((Unk0207018c *) data_020f4724) != 0) {
                t->mUnk_3cc8 = 0;
                t->mUnk_3cca = 0;
                t->mUnk_3cce = 0;
                func_0207018c(data_020f4724, 1);
            }
            break;
    }
}

void func_02076984(void *a) {
    Unk02077694C *t = (Unk02077694C *) a;
    Unk020f4fd0 *g;
    u8 *e;
    func_02096610(&t->mUnk_1344, 28, 2, OFFSET_PTR(u32, t, 0x44));
    g = func_02075fcc_inline3();
    func_02096468(&t->mUnk_1344, g->mUnk_00);
    func_02096608(&t->mUnk_1344, 2, 3, 1);
    t->mUnk_1344.mUnk_00 &= ~2;
    func_020965f8(&t->mUnk_1344, 2, 0);
    func_020965e8(&t->mUnk_1344, 0, 3);
    func_02096524(&t->mUnk_1344);
    func_020965c8(&t->mUnk_1344, data_020e8548);
    DC_FlushRange(t->mUnk_1344.mUnk_04, t->mUnk_1344.mUnk_08);
    e = (u8 *) t->mUnk_1344.mUnk_04;
    func_0202b680((Unk0202b680 *) &t->mUnk_3ba0);
    func_020c4bc4(e, func_0201cf50() + 0x200, t->mUnk_1344.mUnk_08);
}

void func_0207675c(void *a) {
    Unk02077694C *t = (Unk02077694C *) a;
    Unk020f4fd0 *g;
    u16 *e;
    func_02096610(&t->mUnk_1344, 10, 2, OFFSET_PTR(u32, t, 0xe44));
    g = func_02075fcc_inline3();
    func_02096468(&t->mUnk_1344, g->mUnk_00);
    func_02096608(&t->mUnk_1344, 2, 3, 1);
    t->mUnk_1344.mUnk_00 &= ~2;
    func_020965f8(&t->mUnk_1344, 0, 0);
    func_020965e8(&t->mUnk_1344, 0, 2);
    if (t->mUnk_3cce != 0) {
        e = func_02097f74(data_020f474c, 22, 0xd40019);
    } else {
        e = data_020e8548;
    }
    func_02096524(&t->mUnk_1344);
    func_02096594(&t->mUnk_1344, e);
    DC_FlushRange(t->mUnk_1344.mUnk_04, t->mUnk_1344.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) t->mUnk_1344.mUnk_04,
                  t->mUnk_3c5c.mUnk_04->mUnk_20->mUnk_00->mUnk_00 + 0x1a0, t->mUnk_1344.mUnk_08);
    func_02096610(&t->mUnk_1344, 10, 2, OFFSET_PTR(u32, t, 0x10c4));
    func_02096608(&t->mUnk_1344, 2, 3, 1);
    t->mUnk_1344.mUnk_00 &= ~2;
    if (t->mUnk_3cce != 0) {
        e = func_02098000(data_020f474c, t->mUnk_3cca, 0);
    } else {
        e = data_020e8548;
    }
    func_02096524(&t->mUnk_1344);
    func_02096594(&t->mUnk_1344, e);
    DC_FlushRange(t->mUnk_1344.mUnk_04, t->mUnk_1344.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) t->mUnk_1344.mUnk_04,
                  t->mUnk_3c34.mUnk_04->mUnk_20->mUnk_00->mUnk_00 + 0xc0, t->mUnk_1344.mUnk_08);
}

void MenuCapture::func_v23(s32 *a) {
    Unk02077694C *t = (Unk02077694C *) this;
    s32 b;
    s32 c;
    t->mUnk_3dc5 = 1;
    b = a[0] >> 8;
    c = a[2] >> 8;
    func_020b66c8(data_020f5008, 128, b, c);
    func_020b66c8(data_020f5008, 129, b, c);
    t->mUnk_3c34.mUnk_16 = b;
    t->mUnk_3c34.mUnk_18 = c;
    t->mUnk_3c5c.mUnk_16 = b;
    t->mUnk_3c5c.mUnk_18 = c;
    t->mUnk_3c94.mUnk_16 = b;
    t->mUnk_3c94.mUnk_18 = c;
}

void MenuCapture::func_v24() {
    Unk02077694C *t = (Unk02077694C *) this;
    if (t->mUnk_3dc5 != 0) {
        t->mUnk_3dc5 = 0;
        func_020b66c8(data_020f5008, 128, 0, 0);
        func_020b66c8(data_020f5008, 129, 0, 0);
        t->mUnk_3c34.mUnk_16 = 0;
        t->mUnk_3c34.mUnk_18 = 0;
        t->mUnk_3c5c.mUnk_16 = 0;
        t->mUnk_3c5c.mUnk_18 = 0;
        t->mUnk_3c94.mUnk_16 = 0;
        t->mUnk_3c94.mUnk_18 = 0;
    }
}

void func_020765e0(void *a, s32 b) {
    Unk02077694C *t = (Unk02077694C *) a;
    Unk020b4f84 c;
    FSFile d;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020e9514[b]);
    if (t->mUnk_3c1c == 0) {
        t->mUnk_3c1c = func_020b20e8(func_02075fcc_inline2(&d, 1));
    }
    func_020b44a0(&d, t->mUnk_3c1c, 0);
    DC_FlushRange(t->mUnk_3c1c, func_020b4554(&d));
    func_020b5148(&c, t->mUnk_3c1c, func_020b4554(&d));
    t->mUnk_3c2c = (u8 **) func_020b4f84(&c, 0);
    if (func_02075fcc_inline(&d)) {
        FS_CloseFile(&d);
    }
}

void func_02076508(void *a, s32 b) {
    Unk02077694C *t = (Unk02077694C *) a;
    Unk020b4f84 c;
    FSFile d;
    if (data_020e93a4[b].mUnk_01 != -1) {
        func_020b5124(&c);
        func_020cbe2c(&d);
        func_020b45b8(&d, data_020e8580[data_020e93a4[b].mUnk_00]);
        func_020b44a0(&d, t->mUnk_3c20, 0);
        DC_FlushRange(t->mUnk_3c20, func_020b4554(&d));
        func_020b5148(&c, t->mUnk_3c20, func_020b4554(&d));
        t->mUnk_3c30 = (u8 **) func_020b4f84(&c, 0);
        func_0202b638((Unk0202ba08 *) &t->mUnk_3bf0, 6, *t->mUnk_3c30 + (data_020e93a4[b].mUnk_01 << 5), 64);
        if (func_02075fcc_inline(&d)) {
            FS_CloseFile(&d);
        }
    } else {
        func_0202b638((Unk0202ba08 *) &t->mUnk_3bf0, 6, t->mUnk_3c24->mUnk_08->mUnk_00, 64);
    }
}

void func_02076424(void *a) {
    Unk02077694C *t = (Unk02077694C *) a;
    u16 b = t->mUnk_3cd4;
    if (b < 10) {
        if ((b & 3) == 0) {
            if (t->mUnk_3cd6 == 0) {
                t->mUnk_3cd2 -= 1;
            } else {
                t->mUnk_3cd2 += 1;
            }
        }
    } else if (b < 20) {
        if ((b & 1) == 0) {
            if (t->mUnk_3cd6 == 0) {
                t->mUnk_3cd2 -= 1;
            } else {
                t->mUnk_3cd2 += 1;
            }
        }
    } else if (b < 30) {
        if ((b & 3) == 0) {
            if (t->mUnk_3cd6 == 0) {
                t->mUnk_3cd2 -= 1;
            } else {
                t->mUnk_3cd2 += 1;
            }
        }
    } else {
        u16 c = t->mUnk_3cd6;
        if (c == 0 && b == 40) {
            t->mUnk_3cd4 = 0;
            t->mUnk_3cd6 = 1;
        } else if (c != 0 && b == 50) {
            t->mUnk_3cd4 = 0;
            t->mUnk_3cd6 = 0;
        }
    }
    t->mUnk_3cd4 += 1;
    func_020b66c8(data_020f5008, 129, 0, t->mUnk_3cd2);
}

MenuContest::MenuContest(s32 *a)
    : MenuBase(*(Unk020737c8D *) a), mUnk_1328(0), mUnk_132c(0), mUnk_1354(0, 3), mUnk_13c4(0, 2), mUnk_1434(-1),
      mUnk_1438(0), mUnk_143c(0), mUnk_1440(0), mUnk_1490(-1), mUnk_1494(-1), mUnk_1498(-1), mUnk_149c(0),
      mUnk_14a0(0) {
    func_020200cc(this, 20);
    func_02075bf4((MenuClearChecker *) this);
    func_020759fc((MenuClearChecker *) this);
    func_020756c4((MenuClearChecker *) this);
    func_0208cc78((MenuClearChecker *) this, 10);
}

MenuContest::~MenuContest() {
    MenuClearChecker *t = (MenuClearChecker *) this;
    for (s32 i = 0; i < 4; i++) {
        Obj *p = t->mUnk_1480[i];
        if (p != 0) {
            delete p;
        }
    }
    for (s32 i = 0; i < 7; i++) {
        Obj *p = t->mUnk_1464[i];
        if (p != 0) {
            delete p;
        }
    }
    for (s32 i = 0; i < 3; i++) {
        Obj *p = t->mUnk_1458[i];
        if (p != 0) {
            delete p;
        }
    }
    for (s32 i = 0; i < 5; i++) {
        Obj *p = t->mUnk_1444[i];
        if (p != 0) {
            delete p;
        }
    }
    {
        Obj *p = t->mUnk_1440;
        if (p != 0) {
            delete p;
        }
    }
    if (t->mUnk_1328 != 0) {
        func_020b20b0(t->mUnk_1328);
    }
    if (t->mUnk_143c != 0) {
        func_020b20b0((void *) t->mUnk_143c);
    }
}

s32 MenuContest::func_v2() {
    s32 a;
    s32 b;
    MenuClearChecker *t = (MenuClearChecker *) this;
    func_0208ea0c((UnkStruct_0208eebc *) t->mUnk_1354);
    func_0208ea0c((UnkStruct_0208eebc *) &t->mUnk_1354[0x70]);
    ((MenuClearChecker *) this)->func_02075528();
    ((MenuClearChecker *) this)->func_0207548c();
    ((MenuClearChecker *) this)->func_020753f0();
    if (t->mUnk_14a0[0] == 0) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            a = func_v9(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
            if (a == 18 || a == 22) {
                t->mUnk_14a0[0] = 1;
                func_0208e938((UnkStruct_0208eebc *) t->mUnk_1354, (s8) (u8) a, 4, 4, 2, 10, 5);
                data_020f18c8->vfunc_81(0);
            }
        }
        b = func_02075eac(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
        switch (b) {
            case 14:
                *OFFSET_PTR(s32, this, 0x1434) = 0;
                OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(36);
                func_0208e938((UnkStruct_0208eebc *) &t->mUnk_1354[0x70], (s8) (u8) b, 6, 6, 2, 10, 5);
                break;
            case 15:
                *OFFSET_PTR(s32, this, 0x1434) = 1;
                OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(37);
                func_0208e938((UnkStruct_0208eebc *) &t->mUnk_1354[0x70], (s8) (u8) b, 6, 6, 2, 10, 5);
                break;
        }
    }
    return 28;
}

static inline s32 func_020756c4_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020756c4_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline Unk02096248B *func_020756c4_inline4(UnkStruct_020e89dc *e) {
    FSFile f;
    u32 n;
    const char *u;
    s32 s;
    Unk02096248B *r = new Unk02096248B;
    if (r != 0) {
        u8 b = e->mUnk_0d;
        s = e->mUnk_08;
        u = e->mUnk_04;
        r->mUnk_08 = e->mUnk_0c;
        r->mUnk_09 = b;
        func_020b46d8(&f, u);
        n = func_020b4554(&f);
        r->mUnk_00 = (u8 *) func_020b20e8(n);
        func_020b44a0(&f, r->mUnk_00, 0);
        DC_FlushRange(r->mUnk_00, n);
        func_020b45b8(&f, (const char *) s);
        n = func_020b4554(&f);
        r->mUnk_04 = (u8 *) func_020b20e8(n);
        func_020b44a0(&f, r->mUnk_04, 0);
        DC_FlushRange(r->mUnk_04, n);
        if (func_020756c4_inline(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    return r;
}

static inline Unk020f4fd0 *func_020756c4_inline3() {
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        g->mUnk_00 = func_020756c4_inline4(e);
    }
    return g;
}

void MenuContest::func_v4() {
    func_0208cca4(this, 1, 1, 10, 0);
    *OFFSET_PTR(u8, this, 0x14a0) = 1;
}

s32 MenuContest::func_v5() {
    if (func_02020278(this)) {
        if (func_0202025c(this)) {
            return 1;
        }
    }
    return 0;
}

s32 MenuContest::func_v9(s32 a, s32 b) {
    u8 r;
    if (func_0208e8e8(OFFSET_PTR(UnkStruct_0208eebc, this, 0x1354))) {
        r = func_0208ea70((UnkStruct_0208eebc *) ((u32) this + 0x1354), a, b);
        if (r != 0) {
            return r;
        }
    }
    if (func_0208e8e8(OFFSET_PTR(UnkStruct_0208eebc, this, 0x13c4))) {
        r = func_0208ea70((UnkStruct_0208eebc *) ((u32) this + 0x13c4), a, b);
        if (r != 0) {
            return r;
        }
    }
    return -1;
}

s32 func_02075eac(MenuContest *a, s32 b, s32 c) {
    if (func_0208e8bc(&a->mUnk_13c4)) {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
            u8 r = func_0208ea70(&a->mUnk_13c4, b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1 && *OFFSET_PTR(s32, a, 0x1430) == 0) {
            if (func_02001af4(&data_020f1878->mUnk_1c) & 1) {
                return 14;
            }
            if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
                return 15;
            }
        }
    }
    return -1;
}

void MenuContest::func_v10(s32 a) {
    UnkStruct_0208802cD **t;
    s32 i;
    switch (a) {
        case 19:
            func_0208ee40(&mUnk_1354, 20, 0);
            i = func_0208eac8(&mUnk_1354, 22);
            t = &OFFSET_PTR(UnkStruct_0208802cD *, this, 0x139c)[i];
            if (OFFSET_PTR(UnkStruct_0208802cD *, this, 0x139c)[i] != 0) {
                func_0208fbcc(OFFSET_PTR(UnkStruct_0208802cD *, this, 0x139c)[i], -24, 214);
            }
            if (*t != 0) {
                func_0208f5ec(*t, -24, 214);
            }
            break;
        case 15:
            func_0208ee58(&mUnk_13c4, 15, 128, 96, 30, 0);
            *OFFSET_PTR(s32, this, 0x1434) = -1;
            break;
    }
}

void MenuContest::func_v11(s32 a) {
    switch (a) {
        case 19:
            func_0208e938(&mUnk_1354, 0, 6, 6, 2, 10, 5);
            break;
        case 15:
            func_0208e938(&mUnk_13c4, 0, 6, 6, 2, 10, 5);
            break;
    }
}

void MenuContest::func_v12(s32 a) {
    s32 i = func_0208eac8(&mUnk_1354, (signed char) a);
    UnkStruct_0208802cD **t;
    if (i == -1 && a == 18) {
        i = func_0208eac8(&mUnk_1354, 22);
    }
    if (i != -1) {
        UnkStruct_0208802cD *q;
        t = &OFFSET_PTR(UnkStruct_0208802cD *, this, 0x139c)[i];
        q = OFFSET_PTR(UnkStruct_0208802cD *, this, 0x139c)[i];
        if (q != 0 && q->mUnk_cc1 == 1) {
            q->mUnk_ca0 = 1;
        }
        if (*t != 0) {
            func_0208f7d4(*t, 8, 0);
        }
        if (*t != 0) {
            func_0208f878((Unk0208f878 *) *t, 0);
        }
    }
}

void MenuContest::func_v13(s32 a) {
    s32 i = func_0208eac8(&mUnk_1354, (signed char) a);
    UnkStruct_0208802cD **t;
    if (i == -1 && a == 18) {
        i = func_0208eac8(&mUnk_1354, 22);
    }
    if (i != -1) {
        UnkStruct_0208802cD *q;
        t = &OFFSET_PTR(UnkStruct_0208802cD *, this, 0x139c)[i];
        q = OFFSET_PTR(UnkStruct_0208802cD *, this, 0x139c)[i];
        if (q != 0 && q->mUnk_cc1 == 1) {
            q->mUnk_ca0 = 4;
        }
        if (*t != 0) {
            func_0208f7d4(*t, 8, 0);
        }
    }
}

void MenuContest::func_v14() {
    func_v13(18);
}

void MenuContest::func_v25(s32 a) {
    *OFFSET_PTR(s32, this, 0x149c) += a;
}

void func_02075bf4(MenuClearChecker *a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, "menubg/capture_taikai_BG.dat");
    a->mUnk_1328 = func_020b20e8(func_020756c4_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_1328, 0);
    DC_FlushRange(a->mUnk_1328, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_1328, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&u, "capture_taikai_BGDesc");
    func_0202b6f4(&a->mUnk_132c, 0x400);
    func_0202b688(&a->mUnk_132c, &a->mUnk_b28);
    func_0202b5c8(&a->mUnk_132c, 6, 0x4000, 0x80, 0x400);
    func_0202b708(&a->mUnk_132c, b, 6, 0, 0);
    if (func_020756c4_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_020759fc(MenuClearChecker *a) {
    Unk020b4f84 u;
    FSFile f;
    s32 i;
    s32 x;
    if (a->mUnk_143c == 0) {
        func_020b5124(&u);
        func_020cbe2c(&f);
        func_020b45b8(&f, "menu/capture_taikai.dat");
        a->mUnk_143c = (u32) func_020b20e8(func_020756c4_inline2(&f, 1));
        func_020b44a0(&f, (void *) a->mUnk_143c, 0);
        DC_FlushRange((void *) a->mUnk_143c, func_020b4554(&f));
        func_020b5148(&u, (void *) a->mUnk_143c, func_020b4554(&f));
        a->mUnk_1438 = (u32) func_020b4fb0(&u, data_020ead1c);
        if (func_020756c4_inline(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (a->mUnk_1440 == 0) {
        a->mUnk_1440 = new Obj(32);
        func_0202a088(a->mUnk_1440, a->mUnk_1438, 4, 1);
        func_0202a148(a->mUnk_1440, 30);
        func_02029f10(a->mUnk_1440, 128, 96);
    }
    x = 40;
    for (i = 0; i < 5; i++) {
        a->mUnk_1444[i] = new Obj(*a->mUnk_1440);
        func_02029f10(a->mUnk_1444[i], x, 60);
        if ((i & 1) == 0) {
            x += 48;
        } else {
            x += 40;
        }
    }
    x = 60;
    for (i = 0; i < 3; i++) {
        a->mUnk_1458[i] = new Obj(*a->mUnk_1440);
        func_0202a148(a->mUnk_1458[i], 31);
        func_02029f10(a->mUnk_1458[i], x, 32);
        if ((i & 1) == 0) {
            x += 84;
        } else {
            x += 8;
        }
    }
    for (i = 0; i < 7; i++) {
        a->mUnk_1464[i] = new Obj(*a->mUnk_1440);
        func_02029f10(a->mUnk_1464[i], i * 15 + 89, 122);
    }
    for (i = 0; i < 4; i++) {
        a->mUnk_1480[i] = new Obj(*a->mUnk_1440);
        func_02029f10(a->mUnk_1480[i], i * 12 + 150, 166);
    }
    a->func_02075528();
    a->func_0207548c();
    a->func_020753f0();
}

void func_020756c4(MenuClearChecker *a) {
    Unk020f4fd0 *g;
    u32 e;
    func_02096610(OFFSET_PTR(Unk02096248, a, 0xb04), 12, 2, OFFSET_PTR(u32, a, 0x44));
    g = func_020756c4_inline3();
    func_02096468(OFFSET_PTR(Unk02096248, a, 0xb04), g->mUnk_00);
    func_02096608(OFFSET_PTR(Unk02096248, a, 0xb04), 1, 2, 0);
    OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_00 &= ~2;
    func_020965f8(OFFSET_PTR(Unk02096248, a, 0xb04), 0, 0);
    func_020965e8(OFFSET_PTR(Unk02096248, a, 0xb04), 0, 2);
    func_02096524(OFFSET_PTR(Unk02096248, a, 0xb04));
    func_02096594(OFFSET_PTR(Unk02096248, a, 0xb04), func_02097f74(data_020f474c, 22, 0xd40028));
    DC_FlushRange(OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04, OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    e = a->mUnk_1440->mUnk_20->mUnk_00->mUnk_00 + 0x1280;
    func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04, e,
                  OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    func_02096610(OFFSET_PTR(Unk02096248, a, 0xb04), 8, 2, OFFSET_PTR(u32, a, 0x44) + 0xc0);
    func_02096524(OFFSET_PTR(Unk02096248, a, 0xb04));
    func_02096594(OFFSET_PTR(Unk02096248, a, 0xb04), func_02097f74(data_020f474c, 22, 0xd40029));
    DC_FlushRange(OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04, OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    e = a->mUnk_1440->mUnk_20->mUnk_00->mUnk_00 + 0x1580;
    func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04, e,
                  OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    func_02096610(OFFSET_PTR(Unk02096248, a, 0xb04), 5, 2, OFFSET_PTR(u32, a, 0x44) + 0x140);
    func_02096524(OFFSET_PTR(Unk02096248, a, 0xb04));
    func_02096594(OFFSET_PTR(Unk02096248, a, 0xb04), func_02097f74(data_020f474c, 22, 0xd4002a));
    DC_FlushRange(OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04, OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    e = a->mUnk_1440->mUnk_20->mUnk_00->mUnk_00 + 0x1780;
    func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04, e,
                  OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    func_02096610(OFFSET_PTR(Unk02096248, a, 0xb04), 13, 2, OFFSET_PTR(u32, a, 0x44) + 0x190);
    func_02096524(OFFSET_PTR(Unk02096248, a, 0xb04));
    func_02096594(OFFSET_PTR(Unk02096248, a, 0xb04), func_02097f74(data_020f474c, 22, 0xd4002b));
    DC_FlushRange(OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04, OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    e = a->mUnk_1440->mUnk_20->mUnk_00->mUnk_00 + 0x18c0;
    func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04, e,
                  OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    func_02096610(OFFSET_PTR(Unk02096248, a, 0xb04), 5, 2, OFFSET_PTR(u32, a, 0x44) + 0x260);
    func_02096524(OFFSET_PTR(Unk02096248, a, 0xb04));
    func_02096594(OFFSET_PTR(Unk02096248, a, 0xb04), func_02097f74(data_020f474c, 22, 0xd4002c));
    DC_FlushRange(OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04, OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    e = a->mUnk_1440->mUnk_20->mUnk_00->mUnk_00 + 0x1c00;
    func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04, e,
                  OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
}

void MenuClearChecker::func_02075528() {
    u32 v;
    u32 a;
    u32 h;
    u32 m;
    u32 s;
    s32 i;

    a = mUnk_149c;
    if (a != 0) {
        if ((s32) a < 20) {
            ((UnkStruct_020f18c8B *) data_020f18c8)->vfunc_29(0, a);
            mUnk_149c = 0;
        } else {
            ((UnkStruct_020f18c8B *) data_020f18c8)->vfunc_29(0, 20);
            mUnk_149c = mUnk_149c - 20;
        }
    }
    v = ((UnkStruct_020f18c8B *) data_020f18c8)->vfunc_28(0);
    if (v >= 0x8ca0) {
        v = 0x8c9f;
    }
    if (mUnk_1490 == v) {
        return;
    }
    if (mUnk_1490 > 0x258 && v <= 0x258) {
        for (i = 0; i < 5; i++) {
            mUnk_1444[i]->mUnk_2d = 1;
        }
        for (i = 0; i < 3; i++) {
            mUnk_1458[i]->mUnk_2d = 1;
        }
    } else if (mUnk_1490 <= 0x258 && v > 0x258) {
        for (i = 0; i < 5; i++) {
            mUnk_1444[i]->mUnk_2d = 0;
        }
        for (i = 0; i < 3; i++) {
            mUnk_1458[i]->mUnk_2d = 0;
        }
    }
    mUnk_1490 = v;
    if (v < 0x8c9f) {
        h = v / 3600;
        m = (v - h * 3600) / 60;
        s = (v % 60) * 100 / 60;
    } else {
        h = 9;
        m = 59;
        s = 99;
    }
    func_0202a148(mUnk_1444[0], h + 20);
    func_0202a148(mUnk_1444[1], m / 10 + 20);
    func_0202a148(mUnk_1444[2], m % 10 + 20);
    func_0202a148(mUnk_1444[3], s / 10 + 20);
    func_0202a148(mUnk_1444[4], s % 10 + 20);
}

void MenuClearChecker::func_0207548c() {
    u32 v;
    s32 i;
    s32 f;

    v = ((UnkStruct_020f18c8B *) data_020f18c8)->vfunc_25(0);
    if (v >= 0x98967f) {
        v = 0x98967f;
    }
    if (mUnk_1494 != v) {
        mUnk_1494 = v;
        f = 1;
        for (i = 0; i < 7; i++) {
            if (f) {
                func_02029f5c(mUnk_1464[6 - i], 0);
                func_0202a148(mUnk_1464[6 - i], v % 10 + 10);
                v = v / 10;
                if (v == 0) {
                    f = 0;
                }
            } else {
                func_02029f5c(mUnk_1464[6 - i], 1);
            }
        }
    }
}

void MenuClearChecker::func_020753f0() {
    u32 v;
    s32 i;
    s32 f;

    v = ((UnkStruct_020f18c8B *) data_020f18c8)->vfunc_27(0);
    if (v >= 0x270f) {
        v = 0x270f;
    }
    if (mUnk_1498 != v) {
        mUnk_1498 = v;
        f = 1;
        for (i = 0; i < 4; i++) {
            if (f) {
                func_02029f5c(mUnk_1480[3 - i], 0);
                func_0202a148(mUnk_1480[3 - i], v % 10);
                v = v / 10;
                if (v == 0) {
                    f = 0;
                }
            } else {
                func_02029f5c(mUnk_1480[3 - i], 1);
            }
        }
    }
}

MenuClearChecker::MenuClearChecker(s32 *a)
    : mUnk_8748(0), mUnk_874c(0), mUnk_8750(0), mUnk_8778(0), mUnk_a2c0(0), mUnk_a2c4(0), mUnk_a2c8(0), mUnk_a2dc(3) {
    mUnk_a310 = 0;
    mUnk_a312 = 0;
    mUnk_a313 = 0;
    mUnk_a314 = 0;
    mUnk_a315 = 0;
    func_0201d5e0(*this, 2);
    func_0208a028((MenuPlayerSub *) this);
    func_020899f4((MenuPlayerSub *) this);
    func_0208e818(&mUnk_87a0, (s32) data_020ea990[9].mUnk_00);
    func_02029f10(&mUnk_87a0.mUnk_0e00, 24, -32);
    func_02029f5c(&mUnk_87a0.mUnk_0e00, 0);
    mUnk_87a0.mUnk_0e4c = 3;
    mUnk_87a0.mUnk_0e50 = 8;
    mUnk_87a0.mUnk_0e52 = 0;
}

MenuClearChecker::~MenuClearChecker() {
    s32 i;
    CursorObjBase *p;

    p = mUnk_a2c8;
    if (p != 0) {
        if (p != 0) {
            func_0208e19c(p);
            ::operator delete(p);
        }
    }
    for (i = 0; i < 4; i++) {
        p = mUnk_a2cc[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                ::operator delete(p);
            }
        }
    }
    if (mUnk_a2c4 != 0) {
        func_020b20b0(mUnk_a2c4);
    }
    if (mUnk_a2c0 != 0) {
        func_020b20b0(mUnk_a2c0);
    }
    if (mUnk_8748 != 0) {
        func_020b20b0(mUnk_8748);
    }
    if (mUnk_874c != 0) {
        func_020b20b0(mUnk_874c);
    }
    func_0201d5a8(*this);
    func_020b6714(data_020f5008, 0x56, 1);
}

int MenuClearChecker::func_02074b84() {
    s32 a;
    s32 b;
    s32 v1;
    s32 e;
    s32 v2;
    s32 f1;
    s32 t1;
    s32 u1;
    s32 h1;
    s32 f2;
    s32 h2;
    s32 f3;
    s32 t3;
    s32 u3;
    s32 h3;
    s32 f4;
    s32 h4;
    s32 i;
    s32 r;
    s32 t2;
    s32 t4;
    u8 c;
    u8 d;

    func_0208e6f4(&mUnk_87a0);
    func_0208a04c((MenuPlayerSub *) this);
    switch (mUnk_a312) {
        case 0:
            func_020745ec(this);
            func_020746f8(this);
            mUnk_a312 = 2;
            func_0208cc78(this, 10);
            break;
        case 2:
            if (func_02020278(this) == 0) {
                break;
            }
            a = data_020f1878->mUnk_1c.mUnk_02;
            b = data_020f1878->mUnk_1c.mUnk_04;
            func_0208dc20(&mUnk_a2dc, a, b);
            if (mUnk_a315 == 1) {
                for (i = 0; i < 4; i++) {
                    if (mUnk_a2cc[i]->mUnk_7c != 0) {
                        break;
                    }
                    if (mUnk_a2cc[i]->mUnk_7b != 0) {
                        break;
                    }
                }
                if (i == 4) {
                    mUnk_a315 = 0;
                }
            }
            if (mUnk_a315 == 0) {
                c = mUnk_a2dc.mUnk_15;
                d = mUnk_a314;
                if (c != d) {
                    e = d + 3;
                    r = e % 4;
                    if (d < c) {
                        if (c - d > 1) {
                            mUnk_a314 = c - 1;
                            f1 = 0;
                            h1 = 0;
                            for (i = 0; i < 4; i++) {
                                v1 = mUnk_a314 + i;
                                func_02073eb8(this, v1 % 4, (signed char) v1);
                                func_0208e020(mUnk_a2cc[(mUnk_a314 + i) % 4], f1);
                                t1 = func_02029ef4(mUnk_a2cc[0]);
                                func_0208e140(mUnk_a2cc[(mUnk_a314 + i) % 4], t1, i * 48 + 64);
                                u1 = func_02029ef4(mUnk_a2cc[i]);
                                func_0208e468(mUnk_a2cc[(mUnk_a314 + i) % 4], u1, (i - 1) * 48 + 64, h1, 16);
                            }
                        } else {
                            func_02073eb8(this, r, (signed char) e);
                            t2 = func_02029ef4(mUnk_a2cc[0]);
                            func_0208e140(mUnk_a2cc[r], (s16) t2, 0xd0);
                            f2 = 0;
                            h2 = 0;
                            for (i = 0; i < 4; i++) {
                                t2 = func_02029ef4(mUnk_a2cc[i]);
                                func_0208e468(mUnk_a2cc[(mUnk_a314 + i) % 4], t2, (i - 1) * 48 + 64, f2, 16);
                                func_0208e020(mUnk_a2cc[(mUnk_a314 + i) % 4], h2);
                            }
                        }
                        func_02073e00(this, 2);
                        mUnk_a314 = mUnk_a314 + 1;
                    } else {
                        if (d - c > 1) {
                            mUnk_a314 = c;
                            f3 = 0;
                            h3 = 0;
                            for (i = 0; i < 4; i++) {
                                v2 = mUnk_a314 + i;
                                func_02073eb8(this, v2 % 4, (signed char) v2);
                                func_0208e020(mUnk_a2cc[(mUnk_a314 + i) % 4], f3);
                                t3 = func_02029ef4(mUnk_a2cc[0]);
                                func_0208e140(mUnk_a2cc[(mUnk_a314 + i) % 4], t3, (i - 1) * 48 + 64);
                                u3 = func_02029ef4(mUnk_a2cc[i]);
                                func_0208e468(mUnk_a2cc[(mUnk_a314 + i) % 4], u3, i * 48 + 64, h3, 16);
                            }
                        } else {
                            func_02073eb8(this, r, (signed char) (d - 1));
                            t4 = func_02029ef4(mUnk_a2cc[0]);
                            func_0208e140(mUnk_a2cc[r], (s16) t4, 16);
                            f4 = 0;
                            h4 = 0;
                            for (i = 0; i < 4; i++) {
                                t4 = func_02029ef4(mUnk_a2cc[i]);
                                func_0208e468(mUnk_a2cc[(mUnk_a314 + i) % 4], t4, ((i + 1) % 4) * 48 + 64, f4, 16);
                                func_0208e020(mUnk_a2cc[(mUnk_a314 + i) % 4], h4);
                            }
                            mUnk_a314 = mUnk_a314 - 1;
                        }
                        func_02073e00(this, 1);
                    }
                    mUnk_a315 = 1;
                    if (mUnk_a2dc.mUnk_18 != 0) {
                        this->UnkStruct_0208a3b0::mUnk_04.vfunc_2(0x25);
                    }
                }
            }
            if (func_02074ad4(a, b)) {
                this->UnkStruct_0208a3b0::mUnk_04.vfunc_2(0x20);
                func_0208df44(mUnk_a2c8, 0, 1, 1, 0, 0);
                mUnk_87a0.mUnk_0e4c = 4;
                mUnk_87a0.mUnk_0e50 = 8;
                mUnk_87a0.mUnk_0e52 = 0;
                mUnk_a312 = 3;
            }
            break;
        case 3:
            if (mUnk_a2c8->mUnk_64 == 0) {
                vfunc_3();
            }
            break;
        case 4:
            if (vfunc_4()) {
                mUnk_1c = 24;
                mUnk_1e = -32;
                return 3;
            }
            break;
    }
    func_02073e3c(this);
    return 27;
}

void MenuClearChecker::func_02074b64() {
    func_0208cca4(this, 1, 0, 10, 0);
    mUnk_a312 = 4;
}

int MenuClearChecker::func_02074b44() {
    if (func_02020278(this)) {
        if (func_0202025c(this)) {
            return 1;
        }
    }
    return 0;
}

int MenuClearChecker::func_02074ad4(int a, int b) {
    if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
        if (func_0208fd3c(mUnk_a2c8, a, b)) {
            return 1;
        }
    } else {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
            return 1;
        }
        if (func_02001af4(&data_020f1878->mUnk_1c) & 8) {
            mUnk_36 = 1;
            return 1;
        }
    }
    return 0;
}

static inline s32 func_02073eb8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_02073eb8_inline2() {
    FSFile f;
    u32 n;
    s32 s;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_02073eb8_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

static inline u32 func_02073eb8_inline3(u32 x) {
    x = x * 0x980;
    return x;
}

static inline u32 func_02073eb8_inline4(u32 n) {
    return (u32) n;
}

void MenuClearChecker::vfunc_2() {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    func_020b5124(&u);
    func_020cbe2c(&f);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
    func_020b6674(data_020f5008, 39, 1, 3, 1);
    func_020b6618(data_020f5008, 74, 1, 0, 1, 4);
    func_020b45b8(&f, "menubg/menu_record2_R.dat");
    if (mUnk_874c == 0) {
        mUnk_874c = func_020b20e8(func_020745ec_inline(&f, 1));
    }
    func_020b44a0(&f, mUnk_874c, 0);
    DC_FlushRange(mUnk_874c, func_020b4554(&f));
    func_020b5148(&u, mUnk_874c, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4f84(&u, 0);
    func_0202b6f4((Unk0202ba08 *) &mUnk_8778, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_8778, &mUnk_6f48[0x800]);
    func_0202b5c8((Unk0202ba08 *) &mUnk_8778, 2, 0x2c00, 0x20, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_8778, b, 2, 0, 0);
    func_020b66c8(data_020f5008, 97, 0, 0);
    if (func_02073eb8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuClearChecker::vfunc_3() {
    func_020b66c8(data_020f5008, 97, 0, 0);
    func_020b6674(data_020f5008, 39, 1, 5, 1);
    func_020b6618(data_020f5008, 76, 2, 0, 1, 4);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1b00;
}

void func_020746f8(MenuClearChecker *a) {
    Unk020b4f84 u;
    FSFile f;
    u8 *t;
    CursorObjBase *p;
    CursorObjBase *q;
    s32 i;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a->mUnk_a2c0 == 0) {
        func_020b45b8(&f, "menu/icon_record2.dat");
        a->mUnk_a2c0 = func_020b20e8(func_020745ec_inline(&f, 1));
        func_020b44a0(&f, a->mUnk_a2c0, 0);
        DC_FlushRange(a->mUnk_a2c0, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_a2c0, func_020b4554(&f));
        t = func_020b4f84(&u, 0);
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_a2c8 = p;
        func_0208e074(a->mUnk_a2c8, (s32) t, 0, 1, 2, 1, 1);
        func_0208e140(a->mUnk_a2c8, 204, 24);
        func_0208e160(a->mUnk_a2c8, 0);
        func_0208fdb4(a->mUnk_a2c8, 1, -32, -12, 32, 8);
        a->mUnk_a2c8->mUnk_69 = 1;
    }
    if (a->mUnk_a2c4 == 0) {
        func_020b45b8(&f, "menu/icon_record1.dat");
        a->mUnk_a2c4 = func_020b20e8(func_020745ec_inline(&f, 1));
        func_020b44a0(&f, a->mUnk_a2c4, 0);
        DC_FlushRange(a->mUnk_a2c4, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_a2c4, func_020b4554(&f));
        t = func_020b4f84(&u, 0);
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_a2cc[0] = p;
        func_0208e074(a->mUnk_a2cc[0], (s32) t, 0, 0, 2, 1, 0);
        func_0208e140(a->mUnk_a2cc[0], 112, 64);
        func_0208e160(a->mUnk_a2cc[0], 0);
        func_0208e114(a->mUnk_a2cc[0], 1, 1);
        func_02073eb8(a, 0, 0);
        for (i = 1; i < 4; i++) {
            q = (CursorObjBase *) ::operator new(0xa4);
            if (q != 0) {
                func_0208e5cc(q, a->mUnk_a2cc[0]);
                q->mUnk_80 = 0;
            }
            a->mUnk_a2cc[i] = q;
            func_0208e140(a->mUnk_a2cc[i], 112, i * 48 + 64);
            func_0208e160(a->mUnk_a2cc[i], i);
            func_02073eb8(a, i, i);
        }
    }
    func_02074308(a);
    a->mUnk_a2dc.func_v0();
    func_0208dc04(&a->mUnk_a2dc, 16, 0);
    if (func_02073eb8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

static inline u32 func_020745ec_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void func_020745ec(MenuClearChecker *a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, "menubg/menu_record1_R.dat");
    if (a->mUnk_8748 == 0) {
        a->mUnk_8748 = func_020b20e8(func_020745ec_inline(&f, 1));
    }
    func_020b44a0(&f, a->mUnk_8748, 0);
    DC_FlushRange(a->mUnk_8748, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_8748, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4f84(&u, 0);
    b->mUnk_04->mUnk_04 = 0xb20;
    func_0202b6f4((Unk0202ba08 *) &a->mUnk_8750, 0x400);
    func_0202b688((Unk0202ba08 *) &a->mUnk_8750, &a->mUnk_6f48);
    func_0202b5c8((Unk0202ba08 *) &a->mUnk_8750, 1, 0x2c00, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &a->mUnk_8750, b, 1, 0, 0);
    func_020b6714(data_020f5008, 86, 0);
    func_02074480(a);
    func_0201d5c4(&(BgHandle &) *a);
    if (func_02073eb8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_02074480(MenuClearChecker *a) {
    Unk020f4fd0 *g;
    u32 *p;
    func_02096610(&a->mUnk_6f24, 12, 2, &a->mUnk_4524);
    g = func_02073eb8_inline2();
    func_02096468(&a->mUnk_6f24, g->mUnk_00);
    a->mUnk_6f24.mUnk_00 &= ~2;
    func_02096608(&a->mUnk_6f24, 1, 14, 13);
    func_020965f8(&a->mUnk_6f24, 0, 0);
    func_020965e8(&a->mUnk_6f24, 0, 2);
    func_02096524(&a->mUnk_6f24);
    func_02096594(&a->mUnk_6f24, func_02097f74(data_020f474c, 22, 0xd40012));
    DC_FlushRange(a->mUnk_6f24.mUnk_04, a->mUnk_6f24.mUnk_08);
    p = a->mUnk_6f24.mUnk_04;
    func_020c4b5c(p, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_8750)) + 0xb20,
                  a->mUnk_6f24.mUnk_08);
}

void func_02074308(MenuClearChecker *a) {
    Unk020f4fd0 *g;
    func_02096610(&a->mUnk_6f24, 4, 2, &a->mUnk_4824);
    g = func_02073eb8_inline2();
    func_02096468(&a->mUnk_6f24, g->mUnk_00);
    a->mUnk_6f24.mUnk_00 &= ~2;
    func_02096608(&a->mUnk_6f24, 1, 2, 0);
    func_020965f8(&a->mUnk_6f24, 0, 0);
    func_020965e8(&a->mUnk_6f24, 0, 2);
    func_02096524(&a->mUnk_6f24);
    func_02096594(&a->mUnk_6f24, func_02097f74(data_020f474c, 22, 0xd40013));
    DC_FlushRange(a->mUnk_6f24.mUnk_04, a->mUnk_6f24.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) a->mUnk_6f24.mUnk_04,
                  a->mUnk_a2c8->mUnk_20->mUnk_00->mUnk_00 + 0x480, a->mUnk_6f24.mUnk_08);
}

void func_02073eb8(MenuClearChecker *a, int b, signed char c) {
    u32 v;
    u32 t;
    u32 m;
    u32 n;
    u32 n2;
    if (c == 9) {
        if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000 == 0) {
            data_020f474c->mUnk_08 = 180;
        } else {
            data_020f474c->mUnk_08 = 179;
        }
    }
    v = 0;
    t = data_020ea6d4[c].mUnk_0c;
    if (t != 0) {
        u32 k = t & 0x0f000000;
        switch (k) {
            case 0x01000000:
                v = func_0201a62c(data_020f18b0, t);
                break;

            case 0x02000000:
                v = func_0201a2ec(data_020f18b0, t);
                break;
        }

    } else {
        switch (c) {
            case 0:
                v = func_0201a7b0(func_0201a180(data_020f18b0, 0x14000000)) +
                    func_0201a788(func_0201a180(data_020f18b0, 0x14000002));
                break;

            case 6:
                v = func_0201a764(func_0201a180(data_020f18b0, 0x14000003)) * 33 / 10 / 100;
                break;

            case 9:
                if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000 == 0) {
                    v = func_0201a5c8(data_020f18b0, 0x21000000, 18);
                } else {
                    v = func_0201a5c8(data_020f18b0, 0x21000000, 17);
                }
                break;

            case 12:
                v = data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_9d4;
                break;
        }
    }
    m = data_020ea6d4[c].mUnk_08;
    if (v > m) {
        v = m;
    }
    data_020f474c->mUnk_18 = v;
    n = func_02073eb8_inline3(b);
    n = func_02073eb8_inline4(n);
    func_02096610(&a->mUnk_6f24, 24, 2, (u32 *) ((u8 *) (&a->mUnk_4924) + (n & ~3)));
    func_02096468(&a->mUnk_6f24, func_02073eb8_inline2()->mUnk_00);
    func_02096608(&a->mUnk_6f24, 1, 2, 0);
    a->mUnk_6f24.mUnk_00 &= ~2;
    func_020965f8(&a->mUnk_6f24, 0, 0);
    func_02096524(&a->mUnk_6f24);
    func_02096594(&a->mUnk_6f24, func_02097f74(data_020f474c, 19, data_020ea6d4[c].mUnk_00));
    DC_FlushRange(a->mUnk_6f24.mUnk_04, a->mUnk_6f24.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) a->mUnk_6f24.mUnk_04,
                  n + a->mUnk_a2cc[0]->mUnk_20->mUnk_00->mUnk_00, a->mUnk_6f24.mUnk_08);
    b = b * 0x4c + 0x30;
    n2 = b;
    n2 <<= 5;
    func_02096610(&a->mUnk_6f24, 14, 2, (u32 *) ((u8 *) (&a->mUnk_4924) + (n2 & ~3)));
    func_02096468(&a->mUnk_6f24, func_02073eb8_inline2()->mUnk_00);
    func_02096608(&a->mUnk_6f24, 1, 2, 0);
    a->mUnk_6f24.mUnk_00 &= ~2;
    func_020965f8(&a->mUnk_6f24, 0, 0);
    func_02096524(&a->mUnk_6f24);
    func_02096568(&a->mUnk_6f24, func_02097f74(data_020f474c, 19, data_020ea6d4[c].mUnk_04));
    DC_FlushRange(a->mUnk_6f24.mUnk_04, a->mUnk_6f24.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) a->mUnk_6f24.mUnk_04,
                  n2 + a->mUnk_a2cc[0]->mUnk_20->mUnk_00->mUnk_00, a->mUnk_6f24.mUnk_08);
}

static inline s32 func_02072d54_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_02072d54_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void func_02073e3c(MenuClearChecker *a) {
    switch (a->mUnk_a313) {
        case 1:
            a->mUnk_a310 = (a->mUnk_a310 - 16) & 0x1ff;
            func_020b66c8(data_020f5008, 0x61, 0, a->mUnk_a310);
            if (a->mUnk_a310 == 0) {
                a->mUnk_a313 = 0;
            }
            break;
        case 2:
            a->mUnk_a310 = (a->mUnk_a310 + 16) & 0x1ff;
            func_020b66c8(data_020f5008, 0x61, 0, a->mUnk_a310);
            if (a->mUnk_a310 == 0x30) {
                a->mUnk_a313 = 0;
            }
            break;
    }
}

void func_02073e00(MenuClearChecker *a, int b) {
    a->mUnk_a313 = b;
    if (b == 1) {
        a->mUnk_a310 = 0x30;
    }
    if (b == 2) {
        a->mUnk_a310 = 0;
    }
    func_020b66c8(data_020f5008, 0x61, 0, a->mUnk_a310);
}

MenuDictionary::MenuDictionary(const Unk020737c8D &a)
    : MenuBase(a), mUnk_7484(0), mUnk_7488(0), mUnk_748c(0), mUnk_7490(0), mUnk_7494(0), mUnk_7498(0), mUnk_74c0(0),
      mUnk_74e8(0), mUnk_7510(0), mUnk_7540(0), mUnk_7544(0), mUnk_7548(0), mUnk_754c(0), mUnk_7550(0), mUnk_7554(0),
      mUnk_7558(0), mUnk_755c(0), mUnk_7560(0), mUnk_7564(0), mUnk_7568(0), mUnk_756c(0), mUnk_75a0(0), mUnk_75ac(0),
      mUnk_75b0(0), mUnk_75b4(5) {
    s32 i;
    u8 *p;
    mUnk_75e8 = 0;
    mUnk_75ec = 0;
    mUnk_7640 = 0;
    mUnk_7644 = -1;
    mUnk_7648 = 0;
    mUnk_764a = 0;
    mUnk_764b = 0;
    mUnk_764c = 0;
    mUnk_764d = 0;
    mUnk_764e = 0;
    func_0201d5e0(*this, 2);
    for (i = 0; i < 6; i++) {
        mUnk_7570[i] = 0;
        mUnk_7588[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        mUnk_75a4[i] = 0;
    }
    MI_CpuFill8(mUnk_75f0, 0, 0x50);
    i = 1;
    p = &mUnk_7640;
    for (; i < 0x50; i++) {
        if (func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], i) != 0 ||
            func_020190dc(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], i) != 0) {
            u8 t = mUnk_7640;
            *p = *p + 1;
            mUnk_75f0[t] = i;
        }
    }
    func_020735e8(this);
    func_020734f4(this);
    func_02073320(this);
    func_02072f14(this);
    mUnk_764d = data_020f4724->mUnk_2dd;
    func_020714f8(this, 0);
}

MenuDictionary::~MenuDictionary() {
    CursorObjBase *p;
    data_020f4724->mUnk_2dd = mUnk_764d;
    func_02072b4c(this);
    func_02072b10(this);
    p = mUnk_75a0;
    if (p != 0) {
        if (p != 0) {
            func_0208e19c(p);
            ::operator delete(p);
        }
    }
    if (mUnk_75ac != 0) {
        if (mUnk_75ac != 0) {
            ((Unk020f4724C *) mUnk_75ac)->vfunc_1();
        }
    }
    if (mUnk_75b0 != 0) {
        if (mUnk_75b0 != 0) {
            ((Unk020f4724C *) mUnk_75b0)->vfunc_1();
        }
    }
    if (mUnk_7540 != 0) {
        func_020b20b0(mUnk_7540);
    }
    if (mUnk_7544 != 0) {
        func_020b20b0(mUnk_7544);
    }
    if (mUnk_7548 != 0) {
        func_020b20b0(mUnk_7548);
    }
    if (mUnk_754c != 0) {
        func_020b20b0(mUnk_754c);
    }
    if (mUnk_7550 != 0) {
        func_020b20b0(mUnk_7550);
    }
    if (mUnk_7554 != 0) {
        func_020b20b0(mUnk_7554);
    }
    if (mUnk_7484 != 0) {
        func_020b20b0(mUnk_7484);
    }
    if (mUnk_7488 != 0) {
        func_020b20b0(mUnk_7488);
    }
    if (mUnk_748c != 0) {
        func_020b20b0(mUnk_748c);
    }
    if (mUnk_7490 != 0) {
        func_020b20b0(mUnk_7490);
    }
    if (mUnk_7494 != 0) {
        func_020b20b0(mUnk_7494);
    }
    if (mUnk_75e8 != 0) {
        func_020b20b0(mUnk_75e8);
    }
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1b00;
    func_0201d5a8(*this);
}

void MenuDictionary::vfunc_2() {
    Unk020b4f84 u;
    FSFile f;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b6674(data_020f5008, 0x27, 1, 3, 1);
    func_020b6618(data_020f5008, 0x4a, 1, 0, 1, 4);
    func_0202b6f4((Unk0202ba08 *) &mUnk_74c0, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_74c0, OFFSET_PTR(void, this, 0x4c84));
    func_0202b5c8((Unk0202ba08 *) &mUnk_74c0, 2, 0x4000, 0x20, 0x800);
    if (func_02072d54_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuDictionary::vfunc_3() {
    func_020b6674(data_020f5008, 0x27, 1, 5, 1);
    func_020b6618(data_020f5008, 0x4c, 2, 0, 1, 4);
}

void MenuDictionary::func_v2() {
    u16 b = data_020f1878->mUnk_1c.mUnk_02;
    u16 c = data_020f1878->mUnk_1c.mUnk_04;
    if (mUnk_7648 == 0) {
        func_020717f8(b, c);
    } else {
        func_0207152c(this, b, c);
    }
}

void MenuDictionary::func_v4() {
    func_0208cca4(this, 1, 1, 10, 0);
    mUnk_0014.mUnk_08 = 24;
    mUnk_0014.mUnk_0a = -32;
}

s32 MenuDictionary::func_v5() {
    if (func_02020278(this)) {
        if (func_0202025c(this)) {
            return 1;
        }
    }
    return 0;
}

void func_020735e8(MenuDictionary *a) {
    Unk020b4f84 u;
    FSFile f;
    if (a->mUnk_75ec == 0) {
        func_020b5124(&u);
        func_020cbe2c(&f);
        func_020b45b8(&f, "mainmenu/dictionary_csv.dat");
        if (a->mUnk_75e8 == 0) {
            a->mUnk_75e8 = func_020b20e8(func_02072d54_inline2(&f, 1));
        }
        func_020b44a0(&f, a->mUnk_75e8, 0);
        DC_FlushRange(a->mUnk_75e8, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_75e8, func_020b4554(&f));
        a->mUnk_75ec = (Unk020737c8B *) func_020b4fb0(&u, "dictionary_param");
        if (func_02072d54_inline(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
}

void func_020734f4(MenuDictionary *a) {
    vu16 z;
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    z = 0;
    MIi_CpuClear16(z, a->mUnk_5c84, 0x1000);
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, "mainmenu/ziten_TX.dat");
    a->mUnk_7490 = func_020b20e8(func_02072d54_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_7490, 0);
    DC_FlushRange(a->mUnk_7490, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_7490, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&u, "ziten_TXDesc");
    func_0202b6f4((Unk0202ba08 *) &a->mUnk_74e8, 0x800);
    func_0202b688((Unk0202ba08 *) &a->mUnk_74e8, a->mUnk_5c84);
    func_0202b5c8((Unk0202ba08 *) &a->mUnk_74e8, 5, 0xe00, 0x20, 0x800);
    func_0202b708((Unk0202ba08 *) &a->mUnk_74e8, b, 5, 0, 0);
    if (func_02072d54_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_02073320(MenuDictionary *a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a->mUnk_7484 == 0) {
        func_020b45b8(&f, "mainmenu/menu_rangerdict1.dat");
        a->mUnk_7484 = func_020b20e8(func_02072d54_inline2(&f, 1));
        func_020b44a0(&f, a->mUnk_7484, 0);
        DC_FlushRange(a->mUnk_7484, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_7484, func_020b4554(&f));
        b = (Unk0202ba08B *) func_020b4fb0(&u, "menu_rangerdict1Desc");
        b->mUnk_04->mUnk_04 = 0x400;
        func_0202b6f4((Unk0202ba08 *) &a->mUnk_7498, 0x400);
        func_0202b688((Unk0202ba08 *) &a->mUnk_7498, OFFSET_PTR(void, a, 0x4484));
        func_0202b5c8((Unk0202ba08 *) &a->mUnk_7498, 1, 0x4000, 0x40, 0x400);
        func_0202b708((Unk0202ba08 *) &a->mUnk_7498, b, 1, 0, 0);
    }
    if (a->mUnk_7488 == 0) {
        func_020b45b8(&f, "mainmenu/menu_rangerdict2.dat");
        a->mUnk_7488 = func_020b20e8(func_02072d54_inline2(&f, 1));
        func_020b44a0(&f, a->mUnk_7488, 0);
        DC_FlushRange(a->mUnk_7488, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_7488, func_020b4554(&f));
        a->mUnk_7538 = func_020b4fb0(&u, "menu_rangerdict2Desc");
    }
    if (a->mUnk_748c == 0) {
        func_020b45b8(&f, "mainmenu/menu_rangerdict3.dat");
        a->mUnk_748c = func_020b20e8(func_02072d54_inline2(&f, 1));
        func_020b44a0(&f, a->mUnk_748c, 0);
        DC_FlushRange(a->mUnk_748c, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_748c, func_020b4554(&f));
        a->mUnk_753c = func_020b4fb0(&u, "menu_rangerdict3Desc");
    }
    func_0201d5c4(OFFSET_PTR(BgHandle, a, 0x44));
    if (func_02072d54_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_020732fc(MenuDictionary *a) {
    func_0202b708((Unk0202ba08 *) &a->mUnk_74c0, (Unk0202ba08B *) a->mUnk_7538, 2, 0, 0);
}

void func_020732d8(MenuDictionary *a) {
    func_0202b708((Unk0202ba08 *) &a->mUnk_74c0, (Unk0202ba08B *) a->mUnk_753c, 2, 0, 0);
}

void func_020731a0(MenuDictionary *a, s32 b) {
    Unk020b4f84 u;
    FSFile f;
    void *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a->mUnk_7494 == 0) {
        a->mUnk_7494 = func_020b20e8(0x6400);
        func_0202b6f4((Unk0202ba08 *) &a->mUnk_7510, 0x400);
        func_0202b688((Unk0202ba08 *) &a->mUnk_7510, OFFSET_PTR(void, a, 0x6c84));
        func_0202b5c8((Unk0202ba08 *) &a->mUnk_7510, 6, 0x5000, 0x1e0, 0x400);
    }
    func_020b45b8(&f, "mainmenu/dictionary_filename_csv.dat");
    p = func_020b20e8(func_02072d54_inline2(&f, 1));
    func_020b44a0(&f, p, 0);
    DC_FlushRange(p, func_020b4554(&f));
    func_020b5148(&u, p, func_020b4554(&f));
    func_020b45b8(&f, ((const char **) func_020b4fb0(&u, "dictionary_filename"))[b]);
    func_020b44a0(&f, a->mUnk_7494, 0);
    DC_FlushRange(a->mUnk_7494, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_7494, func_020b4554(&f));
    func_0202b708((Unk0202ba08 *) &a->mUnk_7510, (Unk0202ba08B *) func_020b4f84(&u, 0), 6, 0, 0);
    func_020b20b0(p);
    if (func_02072d54_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_02072f14(MenuDictionary *a) {
    Unk020b4f84 u;
    FSFile f;
    CursorObjBase *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a->mUnk_7540 == 0) {
        func_020b45b8(&f, "mainmenu/icon_rangerdict1.dat");
        a->mUnk_7540 = func_020b20e8(func_02072d54_inline2(&f, 1));
        func_020b44a0(&f, a->mUnk_7540, 0);
        DC_FlushRange(a->mUnk_7540, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_7540, func_020b4554(&f));
        a->mUnk_7558 = (s32) func_020b4fb0(&u, data_020ead1c);
    }
    if (a->mUnk_7544 == 0) {
        func_020b45b8(&f, "mainmenu/icon_rangerdict4.dat");
        a->mUnk_7544 = func_020b20e8(func_02072d54_inline2(&f, 1));
        func_020b44a0(&f, a->mUnk_7544, 0);
        DC_FlushRange(a->mUnk_7544, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_7544, func_020b4554(&f));
        a->mUnk_755c = (s32) func_020b4fb0(&u, data_020ead1c);
    }
    if (a->mUnk_7548 == 0) {
        func_020b45b8(&f, "mainmenu/icon_rangerdict2.dat");
        a->mUnk_7548 = func_020b20e8(func_02072d54_inline2(&f, 1));
        func_020b44a0(&f, a->mUnk_7548, 0);
        DC_FlushRange(a->mUnk_7548, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_7548, func_020b4554(&f));
        a->mUnk_7560 = func_020b4fb0(&u, data_020ead1c);
    }
    if (a->mUnk_75a0 == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_75a0 = p;
        func_0208e074(a->mUnk_75a0, (s32) a->mUnk_7560, 0, 2, 2, 1, 1);
        func_0208e140(a->mUnk_75a0, 0xd7, 0x14);
        func_0208e160(a->mUnk_75a0, 0);
        func_0208e114(a->mUnk_75a0, 0, 1);
        func_0208fdb4(a->mUnk_75a0, 1, -40, -10, 40, 10);
        a->mUnk_75a0->mUnk_69 = 1;
    }
    func_02072390(a);
    if (a->mUnk_754c == 0) {
        func_020b45b8(&f, "mainmenu/icon_rangerdict5.dat");
        a->mUnk_754c = func_020b20e8(func_02072d54_inline2(&f, 1));
        func_020b44a0(&f, a->mUnk_754c, 0);
        DC_FlushRange(a->mUnk_754c, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_754c, func_020b4554(&f));
        a->mUnk_7564 = (s32) func_020b4fb0(&u, data_020ead1c);
    }
    OFFSET_PTR(DictionaryScrollBarCtrl, a, 0x75b4)->func_v0();
    if (func_02072d54_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_02072d54(MenuDictionary *a) {
    Unk020b4f84 u;
    FSFile f;
    CursorObjBase *p;
    Obj *q;
    s32 i;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a->mUnk_7570[0] == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_7570[0] = p;
        func_0208e074(a->mUnk_7570[0], a->mUnk_7558, 0, 0, 2, 1, 0);
        func_0208e140(a->mUnk_7570[0], 0x73, 0x31);
        func_0208e160(a->mUnk_7570[0], 0);
        func_0208e114(a->mUnk_7570[0], 3, 1);
        func_0208fdb4(a->mUnk_7570[0], 1, -100, -16, 100, 16);
        a->mUnk_7570[0]->mUnk_69 = 1;
    }
    for (i = 1; i < 6; i++) {
        if (a->mUnk_7570[i] == 0) {
            p = (CursorObjBase *) ::operator new(0xa4);
            if (p != 0) {
                func_0208e5cc(p, a->mUnk_7570[0]);
                p->mUnk_80 = 0;
            }
            a->mUnk_7570[i] = p;
            func_0208e140(a->mUnk_7570[i], 0x73, i * 30 + 0x31);
            func_0208e160(a->mUnk_7570[i], i);
            func_0208e114(a->mUnk_7570[i], 3, 1);
            func_0208fdb4(a->mUnk_7570[i], 1, -100, -16, 100, 16);
            a->mUnk_7570[i]->mUnk_69 = 1;
        }
    }
    if (a->mUnk_7588[0] == 0) {
        a->mUnk_7588[0] = new Obj(0);
        func_0202a088(a->mUnk_7588[0], a->mUnk_755c, 1, 1);
        func_0202a148(a->mUnk_7588[0], 0);
        func_02029ee4(a->mUnk_7588[0], 2);
        func_02029f5c(a->mUnk_7588[0], 1);
    }
    for (i = 1; i < 6; i++) {
        if (a->mUnk_7588[i] == 0) {
            a->mUnk_7588[i] = new Obj(*a->mUnk_7588[0]);
        }
    }
    if (func_02072d54_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_02072bb8(MenuDictionary *a) {
    Unk020b4f84 g;
    FSFile f;
    CursorObjBase *p;
    func_020b5124(&g);
    func_020cbe2c(&f);
    if (a->mUnk_75a4[0] == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_75a4[0] = p;
        func_0208e074(a->mUnk_75a4[0], a->mUnk_7564, 0, 2, 2, 1, 0);
        func_0208df64(a->mUnk_75a4[0], 0, 2, 1);
        func_0208e140(a->mUnk_75a4[0], 234, 176);
        func_0208e160(a->mUnk_75a4[0], 0);
        func_0208e114(a->mUnk_75a4[0], 0, 1);
        func_0208fdb4(a->mUnk_75a4[0], 1, -12, -8, 16, 8);
        a->mUnk_75a4[0]->mUnk_69 = 1;
    }
    if (a->mUnk_75a4[1] == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e5cc(p, a->mUnk_75a4[0]);
            p->mUnk_80 = 0;
        }
        a->mUnk_75a4[1] = p;
        func_0208df64(a->mUnk_75a4[1], 0, 2, 3);
        func_0208e140(a->mUnk_75a4[1], 22, 176);
        func_0208e160(a->mUnk_75a4[1], 2);
        func_0208e114(a->mUnk_75a4[1], 0, 1);
        func_0208fdb4(a->mUnk_75a4[1], 1, -12, -8, 16, 8);
        a->mUnk_75a4[1]->mUnk_69 = 1;
    }
    if (a->mUnk_764c == 0) {
        func_0208e140(a->mUnk_75a4[0], 234, 176);
        func_0208e140(a->mUnk_75a4[1], 22, 200);
    } else if (a->mUnk_764c >= a->mUnk_7640 - 1) {
        func_0208e140(a->mUnk_75a4[0], 234, 200);
        func_0208e140(a->mUnk_75a4[1], 22, 176);
    }
    if (func_020721ec_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_02072b4c(MenuDictionary *a) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (a->mUnk_7570[i] != 0) {
            func_0208e448(a->mUnk_7570[i], 0, 0, 0);
            CursorObjBase *p = a->mUnk_7570[i];
            if (p != 0) {
                func_0208e19c(p);
                ::operator delete(p);
            }
            a->mUnk_7570[i] = 0;
        }
        if (a->mUnk_7588[i] != 0) {
            delete a->mUnk_7588[i];
            a->mUnk_7588[i] = 0;
        }
    }
}

void func_02072b10(MenuDictionary *a) {
    s32 i;
    for (i = 0; i < 2; i++) {
        CursorObjBase *p = a->mUnk_75a4[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                ::operator delete(p);
            }
            a->mUnk_75a4[i] = 0;
        }
    }
}

static inline s32 func_020721ec_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_020729b8(MenuDictionary *a, u16 *b) {
    FSFile f;
    u32 n;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    s32 s;
    Unk02096248B *r;
    void *w;
    func_02096610((&a->mUnk_4460), 20, 3, OFFSET_PTR(u32, a, 0x60));
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 d = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = d;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_020721ec_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    func_02096468((&a->mUnk_4460), g->mUnk_00);
    func_02096608((&a->mUnk_4460), 1, 3, 2);
    (&a->mUnk_4460)->mUnk_00 &= ~2;
    func_020965f8((&a->mUnk_4460), 0, 3);
    func_020965e8((&a->mUnk_4460), 0, 3);
    func_02096524((&a->mUnk_4460));
    func_02096594((&a->mUnk_4460), b);
    DC_FlushRange((&a->mUnk_4460)->mUnk_04, (&a->mUnk_4460)->mUnk_08);
    w = (&a->mUnk_4460)->mUnk_04;
    func_0202b680(OFFSET_PTR(Unk0202b680, a, 0x7498));
    func_020c4b5c(w, func_0201cf50() + 0x400, (&a->mUnk_4460)->mUnk_08);
}

void func_02072650(MenuDictionary *a, u16 *b) {
    u16 *t;
    s32 i;
    s32 j;
    s32 k;
    void *w;
    FSFile f;
    FSFile f2;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *e2;
    UnkStruct_020e89dc *h;
    UnkStruct_020e89dc *h2;
    s32 m;
    s32 m2;
    s32 s;
    s32 s2;
    Unk020f4fd0 *g;
    Unk020f4fd0 *g2;
    u32 n;
    u32 n2;
    const char *u;
    const char *u2;
    Unk02096248B *r;
    Unk02096248B *r2;
    t = (u16 *) func_020b20e8(0x5c);
    i = 0;
    j = 0;
    k = 0;
    while (b[i] != 0 && k < 8) {
        t[j++] = b[i++];
        if (j == 45 || b[i] == 10 || b[i] == 0) {
            t[j] = 0;
            func_02096610((&a->mUnk_4460), 30, 2, OFFSET_PTR(u32, a, 0x60));
            g = data_020f4fd0;
            if (g->mUnk_00 == 0) {
                e = data_020e89dc;
                for (m = 0; m < 1; m++) {
                    h = &data_020e89dc[m];
                    if (h->mUnk_00 == 0) {
                        e = h;
                        break;
                    }
                }
                r = new Unk02096248B;
                if (r != 0) {
                    u8 d = e->mUnk_0d;
                    s = e->mUnk_08;
                    u = e->mUnk_04;
                    r->mUnk_08 = e->mUnk_0c;
                    r->mUnk_09 = d;
                    func_020b46d8(&f, u);
                    n = func_020b4554(&f);
                    r->mUnk_00 = (u8 *) func_020b20e8(n);
                    func_020b44a0(&f, r->mUnk_00, 0);
                    DC_FlushRange(r->mUnk_00, n);
                    func_020b45b8(&f, (const char *) s);
                    n = func_020b4554(&f);
                    r->mUnk_04 = (u8 *) func_020b20e8(n);
                    func_020b44a0(&f, r->mUnk_04, 0);
                    DC_FlushRange(r->mUnk_04, n);
                    if (func_020721ec_inline(&f) != 0) {
                        FS_CloseFile(&f);
                    }
                }
                g->mUnk_00 = r;
            }
            func_02096468((&a->mUnk_4460), g->mUnk_00);
            if ((k & 1) != 0) {
                func_02096608((&a->mUnk_4460), 1, 4, 3);
            } else {
                func_02096608((&a->mUnk_4460), 1, 4, 2);
            }
            (&a->mUnk_4460)->mUnk_00 &= ~2;
            func_020965f8((&a->mUnk_4460), 14, 0);
            func_020965e8((&a->mUnk_4460), 0, 3);
            func_02096524((&a->mUnk_4460));
            func_020965c8((&a->mUnk_4460), t);
            DC_FlushRange((&a->mUnk_4460)->mUnk_04, (&a->mUnk_4460)->mUnk_08);
            w = (&a->mUnk_4460)->mUnk_04;
            func_0202b680(OFFSET_PTR(Unk0202b680, a, 0x74c0));
            func_020c4a8c(w, k * 0x780 + func_0201cf50(), (&a->mUnk_4460)->mUnk_08);
            j = 0;
            k++;
            if (b[i] == 10) {
                i++;
            }
        }
    }
    t[0] = 0;
    for (; k < 8; k++) {
        func_02096610((&a->mUnk_4460), 30, 2, OFFSET_PTR(u32, a, 0x60));
        g2 = data_020f4fd0;
        if (g2->mUnk_00 == 0) {
            e2 = data_020e89dc;
            for (m2 = 0; m2 < 1; m2++) {
                h2 = &data_020e89dc[m2];
                if (h2->mUnk_00 == 0) {
                    e2 = h2;
                    break;
                }
            }
            r2 = new Unk02096248B;
            if (r2 != 0) {
                u8 d = e2->mUnk_0d;
                s2 = e2->mUnk_08;
                u2 = e2->mUnk_04;
                r2->mUnk_08 = e2->mUnk_0c;
                r2->mUnk_09 = d;
                func_020b46d8(&f2, u2);
                n2 = func_020b4554(&f2);
                r2->mUnk_00 = (u8 *) func_020b20e8(n2);
                func_020b44a0(&f2, r2->mUnk_00, 0);
                DC_FlushRange(r2->mUnk_00, n2);
                func_020b45b8(&f2, (const char *) s2);
                n2 = func_020b4554(&f2);
                r2->mUnk_04 = (u8 *) func_020b20e8(n2);
                func_020b44a0(&f2, r2->mUnk_04, 0);
                DC_FlushRange(r2->mUnk_04, n2);
                if (func_020721ec_inline(&f2) != 0) {
                    FS_CloseFile(&f2);
                }
            }
            g2->mUnk_00 = r2;
        }
        func_02096468((&a->mUnk_4460), g2->mUnk_00);
        if ((k & 1) != 0) {
            func_02096608((&a->mUnk_4460), 1, 4, 3);
        } else {
            func_02096608((&a->mUnk_4460), 1, 4, 2);
        }
        (&a->mUnk_4460)->mUnk_00 &= ~2;
        func_020965f8((&a->mUnk_4460), 0, 0);
        func_020965e8((&a->mUnk_4460), 0, 3);
        func_02096524((&a->mUnk_4460));
        func_020965c8((&a->mUnk_4460), t);
        DC_FlushRange((&a->mUnk_4460)->mUnk_04, (&a->mUnk_4460)->mUnk_08);
        w = (&a->mUnk_4460)->mUnk_04;
        func_0202b680(OFFSET_PTR(Unk0202b680, a, 0x74c0));
        func_020c4a8c(w, k * 0x780 + func_0201cf50(), (&a->mUnk_4460)->mUnk_08);
    }
    func_020b20b0(t);
}

void func_02072500(MenuDictionary *a, u16 *b) {
    FSFile f;
    u32 n;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    s32 s;
    Unk02096248B *r;
    void *w;
    func_02096610((&a->mUnk_4460), 26, 4, OFFSET_PTR(u32, a, 0x60));
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 d = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = d;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_020721ec_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    func_02096468((&a->mUnk_4460), g->mUnk_00);
    func_02096608((&a->mUnk_4460), 1, 2, 0);
    (&a->mUnk_4460)->mUnk_00 &= ~2;
    func_020965f8((&a->mUnk_4460), 2, 0);
    func_020965e8((&a->mUnk_4460), 0, 3);
    func_02096524((&a->mUnk_4460));
    func_020965c8((&a->mUnk_4460), b);
    DC_FlushRange((&a->mUnk_4460)->mUnk_04, (&a->mUnk_4460)->mUnk_08);
    w = (&a->mUnk_4460)->mUnk_04;
    func_0202b680(OFFSET_PTR(Unk0202b680, a, 0x74e8));
    func_020c4af4(w, func_0201cf50() + 32, (&a->mUnk_4460)->mUnk_08);
}

void func_02072390(MenuDictionary *a) {
    FSFile f;
    u32 n;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    s32 s;
    Unk02096248B *r;
    func_02096610((&a->mUnk_4460), 4, 2, OFFSET_PTR(u32, a, 0x20e0));
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 d = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = d;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_020721ec_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    func_02096468((&a->mUnk_4460), g->mUnk_00);
    func_02096608((&a->mUnk_4460), 2, 3, 0);
    (&a->mUnk_4460)->mUnk_00 &= ~2;
    func_020965f8((&a->mUnk_4460), 0, 0);
    func_02096524((&a->mUnk_4460));
    func_020965c8((&a->mUnk_4460), func_02097f74(data_020f474c, 18, 0x00d80002));
    DC_FlushRange((&a->mUnk_4460)->mUnk_04, (&a->mUnk_4460)->mUnk_08);
    func_020b6618(data_020f5008, 0x96, (s32) GX_LoadOBJ, (s32) (&a->mUnk_4460)->mUnk_04,
                  **(u32 **) a->mUnk_75a0->mUnk_20 + 0x400, (&a->mUnk_4460)->mUnk_08);
}

void func_020721ec(MenuDictionary *a, s32 b, u16 *c) {
    FSFile f;
    u32 n;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    s32 s;
    s32 e2;
    Unk02096248B *r;
    func_02096610((&a->mUnk_4460), 23, 2, OFFSET_PTR(u32, a, 0x21e0) + b * 0x170);
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = new Unk02096248B;
        if (r != 0) {
            u8 d = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = d;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_020721ec_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    func_02096468((&a->mUnk_4460), g->mUnk_00);
    if ((b & 1) != 0) {
        func_02096608((&a->mUnk_4460), 1, 4, 3);
    } else {
        func_02096608((&a->mUnk_4460), 1, 4, 2);
    }
    (&a->mUnk_4460)->mUnk_00 &= ~2;
    func_020965f8((&a->mUnk_4460), 0, 0);
    func_02096524((&a->mUnk_4460));
    func_020965c8((&a->mUnk_4460), c);
    DC_FlushRange((&a->mUnk_4460)->mUnk_04, (&a->mUnk_4460)->mUnk_08);
    if (b != 0) {
        b = b * 46 + 88;
        s32 t = b * 32;
        e2 = t + **(u32 **) a->mUnk_7570[0]->mUnk_20;
    } else {
        e2 = **(u32 **) a->mUnk_7570[0]->mUnk_20 + 0x580;
    }
    func_020b6618(data_020f5008, 0x96, (s32) GX_LoadOBJ, (s32) (&a->mUnk_4460)->mUnk_04, e2, (&a->mUnk_4460)->mUnk_08);
}

s32 func_0207218c(MenuDictionary *a, u16 b, u16 c) {
    s32 d = -1;
    s32 i;
    for (i = 0; i < 5; i++) {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
            if (func_0208fd3c(a->mUnk_7570[(a->mUnk_764d + i) % 6], b, c)) {
                d = i;
            }
        }
    }
    return d;
}

s32 func_0207211c(MenuDictionary *a, u16 b, u16 c) {
    if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
        if (func_0208fd3c(a->mUnk_75a0, b, c)) {
            return 1;
        }
    } else {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
            return 1;
        }
        if (func_02001af4(&data_020f1878->mUnk_1c) & 8) {
            a->mUnk_0014.mUnk_22 = 1;
            return 1;
        }
    }
    return 0;
}

s32 func_0207208c(MenuDictionary *a, u16 b, u16 c) {
    s32 d = -1;
    s32 i;
    if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
        for (i = 0; i < 2; i++) {
            if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                if (func_0208fd3c(a->mUnk_75a4[i], b, c)) {
                    d = i;
                }
            }
        }
    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x10) {
        d = 0;
    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x20) {
        d = 1;
    }
    return d;
}

static inline s32 func_020717f8_inline(void *a) {
    return func_02029ef4(a);
}

s32 MenuDictionary::func_020717f8(u16 a, u16 b) {
    s32 i;
    s32 k;
    s32 m;
    s32 n;
    u8 v5;
    u8 v6;
    switch (mUnk_764a) {
        case 0:
            func_02072d54(this);
            func_020729b8(this, func_02097f74(data_020f474c, 18, 0xd80001));
            k = mUnk_764d % 6;
            for (i = 0; i < 6; i++) {
                m = (k + i) % 6;
                func_020721ec(this, m, func_02097f74(data_020f474c, 18, mUnk_75ec[mUnk_75f0[mUnk_764d + i]].mUnk_02));
                func_0208e020(mUnk_7570[m], 0);
                func_0208e140(mUnk_7570[m], func_02029ef4(mUnk_7570[0]), i * 30 + 49);
                func_02029f5c(mUnk_7588[m], func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                          mUnk_75f0[mUnk_764d + i]) == 0);
                func_0208e448(mUnk_7570[m], mUnk_7588[m], -93, 0);
            }
            if (mUnk_7640 > 5) {
                func_0208dc04(OFFSET_PTR(DictionaryScrollBarCtrl, this, 0x75b4), mUnk_7640 - 5, mUnk_764d);
            } else {
                func_0208dc04(OFFSET_PTR(DictionaryScrollBarCtrl, this, 0x75b4), 0, 0);
            }
            func_02072500(this, func_02097f74(data_020f474c, 18, mUnk_75ec->mUnk_06));
            func_020731a0(this, mUnk_75ec->mUnk_01);
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x600;
            func_020202dc(this, 10);
            func_02020294(this, 10);
            mUnk_764a = 1;
            break;
        case 1:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    mUnk_764a = 2;
                }
            }
            break;
        case 2:
            func_0208dc20(OFFSET_PTR(DictionaryScrollBarCtrl, this, 0x75b4), a, b);
            if (mUnk_764e == 1) {
                for (i = 0; i < 6; i++) {
                    if (mUnk_7570[i]->mUnk_7c != 0) {
                        break;
                    }
                    if (mUnk_7570[i]->mUnk_7b != 0) {
                        break;
                    }
                }
                if (i == 6) {
                    mUnk_764e = 0;
                }
            }
            if (mUnk_764e == 0) {
                v5 = mUnk_75b4.mUnk_15;
                v6 = mUnk_764d;
                if (v5 != v6) {
                    n = (v6 + 5) % 6;
                    if (v6 < v5) {
                        if (v5 - v6 > 1) {
                            mUnk_764d = v5 - 1;
                            for (i = 0; i < 6; i++) {
                                m = (mUnk_764d + i) % 6;
                                func_020721ec(
                                    this, m,
                                    func_02097f74(data_020f474c, 18, mUnk_75ec[mUnk_75f0[mUnk_764d + i]].mUnk_02));
                                func_0208e020(mUnk_7570[m], 0);
                                func_0208e140(mUnk_7570[m], func_02029ef4(mUnk_7570[0]), i * 30 + 49);
                                func_0208e468(mUnk_7570[m], func_02029ef4(mUnk_7570[i]), (i - 1) * 30 + 49, 0, 10);
                                func_02029f5c(mUnk_7588[m],
                                              func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                            mUnk_75f0[mUnk_764d + i]) == 0);
                                func_0208e448(mUnk_7570[m], mUnk_7588[m], -93, 0);
                            }
                        } else {
                            func_020721ec(this, n,
                                          func_02097f74(data_020f474c, 18, mUnk_75ec[mUnk_75f0[v6 + 5]].mUnk_02));
                            func_02029f5c(mUnk_7588[n],
                                          func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                        mUnk_75f0[mUnk_764d + 5]) == 0);
                            func_0208e140(mUnk_7570[n], (s16) func_02029ef4(mUnk_7570[0]), 199);
                            for (i = 0; i < 6; i++) {
                                m = (mUnk_764d + i) % 6;
                                func_0208e468(mUnk_7570[m], func_020717f8_inline(mUnk_7570[i]), (i - 1) * 30 + 49, 0,
                                              10);
                                func_0208e020(mUnk_7570[m], 0);
                                if (n != m) {
                                    func_02029f5c(mUnk_7588[m],
                                                  func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                                mUnk_75f0[mUnk_764d + i]) == 0);
                                    func_0208e448(mUnk_7570[m], mUnk_7588[m], -93, 0);
                                }
                            }
                        }
                        mUnk_764d++;
                    } else {
                        if (v6 - v5 > 1) {
                            mUnk_764d = v5;
                            for (i = 0; i < 6; i++) {
                                m = (mUnk_764d + i) % 6;
                                func_020721ec(
                                    this, m,
                                    func_02097f74(data_020f474c, 18, mUnk_75ec[mUnk_75f0[mUnk_764d + i]].mUnk_02));
                                func_0208e020(mUnk_7570[m], 0);
                                func_0208e140(mUnk_7570[m], func_02029ef4(mUnk_7570[0]), (i - 1) * 30 + 49);
                                func_0208e468(mUnk_7570[m], func_02029ef4(mUnk_7570[i]), i * 30 + 49, 0, 10);
                                func_02029f5c(mUnk_7588[m],
                                              func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                            mUnk_75f0[mUnk_764d + i]) == 0);
                                func_0208e448(mUnk_7570[m], mUnk_7588[m], -93, 0);
                            }
                        } else {
                            func_020721ec(this, n,
                                          func_02097f74(data_020f474c, 18, mUnk_75ec[mUnk_75f0[v6 - 1]].mUnk_02));
                            func_0208e140(mUnk_7570[n], (s16) func_020717f8_inline(mUnk_7570[0]), 19);
                            func_02029f5c(mUnk_7588[n],
                                          func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                        mUnk_75f0[mUnk_764d - 1]) == 0
                                              ? 1
                                              : 0);
                            for (i = 0; i < 6; i++) {
                                m = (mUnk_764d + i) % 6;
                                func_0208e468(mUnk_7570[m], func_020717f8_inline(mUnk_7570[i]), ((i + 1) % 6) * 30 + 49,
                                              0, 10);
                                func_0208e020(mUnk_7570[m], 0);
                                if (n != m) {
                                    func_02029f5c(mUnk_7588[m],
                                                  func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                                mUnk_75f0[mUnk_764d + i]) == 0);
                                    func_0208e448(mUnk_7570[m], mUnk_7588[m], -93, 0);
                                }
                            }
                            mUnk_764d--;
                        }
                    }
                    mUnk_764e = 1;
                    if (mUnk_75b4.mUnk_18 != 0) {
                        ((Unk020737c8C *) &mUnk_0050)->vfunc_2(37);
                    }
                } else {
                    mUnk_7644 = func_0207218c(this, a, b);
                }
            }
            if (mUnk_7644 != -1) {
                mUnk_764c = mUnk_764d + mUnk_7644;
                mUnk_764b = mUnk_75f0[mUnk_764c];
                func_02019124(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], mUnk_75f0[mUnk_764c]);
                func_0208df44(mUnk_7570[mUnk_764c % 6], 0, 0, 1, 0, 0);
                ((Unk020737c8C *) &mUnk_0050)->vfunc_2(29);
                mUnk_764a = 3;
            } else {
                if (func_0207211c(this, a, b) != 0 || mUnk_0014.mUnk_22 == 1) {
                    func_0208df44(mUnk_75a0, 0, 2, 1, 0, 0);
                    ((Unk020737c8C *) &mUnk_0050)->vfunc_2(32);
                    mUnk_764a = 5;
                }
            }
            break;
        case 3:
            if (mUnk_7570[(mUnk_764d + mUnk_7644) % 6]->mUnk_64 == 0) {
                func_02020214(this, 10);
                func_020201f0(this, 10);
                mUnk_764a = 4;
            }
            break;
        case 4:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    func_02072b4c(this);
                    ((Unk020737c8C *) &mUnk_75b4)->vfunc_1(1);
                    func_020714f8(this, mUnk_75ec[mUnk_764b].mUnk_00);
                }
            }
            break;
        case 5:
            if (mUnk_75a0->mUnk_64 == 0) {
                func_v4();
                mUnk_764a = 6;
            }
            break;
        case 6:
            if (func_v5() != 0) {
                return 3;
            }
            break;
    }
    return 29;
}

inline HSN::HeapExpBuf::HeapExpBuf(u32 a)
    : std::auto_ptr<u8>(static_cast<u8 *>(func_020b20e8(a))), HeapExp((u32 *) get(), a) {}

inline HSN::HeapExpBuf::~HeapExpBuf() {}

inline HSN::HeapExp::~HeapExp() {}

inline HSN::HeapExpBase::~HeapExpBase() {}

inline HSN::HeapBase::~HeapBase() {}

inline HSN::ObjLinkM<HSN::HeapBase>::~ObjLinkM() {
    func_v8();
}

inline HSN::ObjLinkM<HSN::HeapBase>::Mgr::~Mgr() {}

inline BgMgrBase::~BgMgrBase() {}

inline BgMgr::~BgMgr() {
    data_020f3988 = 0;
}

s32 func_0207152c(MenuDictionary *a, u16 b, u16 c) {
    switch (a->mUnk_764a) {
        case 0:
            func_02072650(a, func_02097f74(data_020f474c, 18, a->mUnk_75ec[a->mUnk_764b].mUnk_04));
            func_020729b8(a, func_02097f74(data_020f474c, 18, a->mUnk_75ec[a->mUnk_764b].mUnk_02));
            func_020731a0(a, a->mUnk_75ec[a->mUnk_764b].mUnk_01);
            func_02072bb8(a);
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x400;
            func_020202dc(a, 10);
            func_02020294(a, 10);
            a->mUnk_764a = 1;
            break;
        case 1:
            if (func_02020278(a) != 0) {
                if (func_0202025c(a) != 0) {
                    a->mUnk_764a = 2;
                }
            }
            break;
        case 2:
            if (func_0207211c(a, b, c) != 0) {
                func_0208df44(a->mUnk_75a0, 0, 2, 1, 0, 0);
                OFFSET_PTR(Unk020737c8C, a, 0x50)->vfunc_2(37);
                a->mUnk_764a = 5;
            } else {
                s32 d = func_0207208c(a, b, c);
                if (d == 1) {
                    if (a->mUnk_764c != 0) {
                        a->mUnk_764c--;
                        if (a->mUnk_764d != 0) {
                            a->mUnk_764d--;
                        }
                        a->mUnk_764b = a->mUnk_75f0[a->mUnk_764c];
                        a->mUnk_764a = 3;
                        func_0208df44(a->mUnk_75a4[d], 0, 2, 1, 0, 0);
                        OFFSET_PTR(Unk020737c8C, a, 0x50)->vfunc_2(29);
                    }
                } else if (d == 0) {
                    if (a->mUnk_764c < a->mUnk_7640 - 1) {
                        a->mUnk_764c++;
                        if (a->mUnk_764d < a->mUnk_7640 - 5) {
                            a->mUnk_764d++;
                        }
                        a->mUnk_764b = a->mUnk_75f0[a->mUnk_764c];
                        a->mUnk_764a = 3;
                        func_0208df44(a->mUnk_75a4[d], 0, 2, 1, 0, 0);
                        OFFSET_PTR(Unk020737c8C, a, 0x50)->vfunc_2(29);
                    }
                }
            }
            break;
        case 3:
            if (a->mUnk_75a4[0]->mUnk_64 == 0) {
                if (a->mUnk_75a4[1]->mUnk_64 == 0) {
                    func_02020214(a, 10);
                    func_020201f0(a, 10);
                    a->mUnk_764a = 4;
                }
            }
            break;
        case 4:
            if (func_02020278(a) != 0) {
                if (func_0202025c(a) != 0) {
                    func_02019124(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], a->mUnk_764b);
                    func_02072b10(a);
                    func_020714f8(a, a->mUnk_75ec[a->mUnk_764b].mUnk_00);
                }
            }
            break;
        case 5:
            if (a->mUnk_75a0->mUnk_64 == 0) {
                func_02020214(a, 10);
                func_020201f0(a, 10);
                a->mUnk_764a = 6;
            }
            break;
        case 6:
            if (func_02020278(a) != 0) {
                if (func_0202025c(a) != 0) {
                    func_02072b10(a);
                    func_020714f8(a, 0);
                }
            }
            break;
    }
    return 29;
}

static void unused_02071058(MenuBase *a) {
    delete a;
}

void func_020714f8(MenuDictionary *a, s32 b) {
    a->mUnk_7648 = b;
    a->mUnk_764a = 0;
    a->mUnk_7644 = -1;
    if (a->mUnk_7648 == 0) {
        func_020732fc(a);
    } else {
        func_020732d8(a);
    }
}

MenuMgr::MenuMgr()
    : mUnk_004(0x22500), mUnk_09c(0), mUnk_0a0(0), mUnk_0a4(0), mUnk_0a8(0), mUnk_0ac(0), mUnk_0b0(0), mUnk_204(0) {
    volatile u32 f;
    u32 e;
    u32 g;
    mUnk_2d0 = 0;
    mUnk_2d4 = 1;
    mUnk_2d8 = 46;
    mUnk_2dc = 0;
    mUnk_2dd = 0;
    data_020f4724 = this;
    func_020706f4(this);
    func_02065f48(data_020f458c, 1);
    func_02065d68(data_020f458c, 16, 8, 7, 127);
    func_02063534(&mUnk_0b4);
    func_0208ce24(&mUnk_208);
    func_02070750(this);
    func_0208ccec(OFFSET_PTR(Unk0208ccecB, this, 0x2ac));
    mUnk_2cb = 1;
    e = (u32) &mUnk_004;
    f = func_0200140c((u32 *) data_020f1864, &e);
    if (mUnk_0a8 == 0) {
        mUnk_0a8 = new SubTextureObj();
    }
    g = f;
    func_0200140c((u32 *) data_020f1864, &g);
    reg_GXS_DB_DISPCNT |= 0x10000;
}

inline SubTextureObj::SubTextureObj() : Obj(0x60) {
    mUnk_54 = 0;
    mUnk_58 = 0x6400;
    mUnk_4c = func_020b20e8(0x6400);
}

MenuMgr::~MenuMgr() {
    if (mUnk_0a8 != 0) {
        delete mUnk_0a8;
        mUnk_0a8 = 0;
    }
    if (mUnk_09c != 0) {
        if (mUnk_09c != 0) {
            mUnk_09c->vfunc_1();
        }
        mUnk_09c = 0;
    }
}

void func_02071104(MenuMgr *a) {
    volatile u32 c;
    u32 b;
    u32 d;
    func_020629d0(OFFSET_PTR(Unk02063384, a, 0xb4));
    OFFSET_PTR(Unk020f4724C, a, 0x208)->vfunc_2();
    b = (u32) OFFSET_PTR(u8, a, 4);
    c = func_0200140c((u32 *) data_020f1864, &b);
    if (a->mUnk_09c != 0) {
        s32 e = a->mUnk_09c->vfunc_2();
        if (e != a->mUnk_0a0) {
            a->mUnk_0a4 = e;
            a->mUnk_2d0 = 1;
        }
    }
    if (a->mUnk_2d0 != 0) {
        if (a->mUnk_09c != 0) {
            if (a->mUnk_09c->vfunc_5() != 0) {
                func_02070fc4(a, a->mUnk_0a4);
            }
        } else {
            func_02070fc4(a, a->mUnk_0a4);
        }
    }
    d = c;
    func_0200140c((u32 *) data_020f1864, &d);
}

void func_020710ec(MenuMgr *a) {
    if (a->mUnk_09c != 0) {
        a->mUnk_09c->vfunc_3();
    }
}

void func_0207107c(MenuMgr *a, s32 b) {
    if (a->mUnk_09c != 0) {
        a->mUnk_09c->vfunc_4();
    }
    if (b == 1 || b == 2) {
        if (func_020193c8(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], 12) == 0) {
            a->mUnk_0a4 = 1;
        } else {
            a->mUnk_0a4 = 2;
        }
    } else {
        a->mUnk_0a4 = b;
    }
    a->mUnk_2d0 = 1;
}

void func_02070fc4(MenuMgr *a, s32 b) {
    Unk020700dc c;
    if (a->mUnk_09c != 0) {
        a->mUnk_09c->vfunc_8(&c);
        if (a->mUnk_09c != 0) {
            a->mUnk_09c->vfunc_1();
        }
        a->mUnk_09c = 0;
        a->mUnk_2ca = c.mUnk_1e;
        a->mUnk_2cb = c.mUnk_1f;
        a->mUnk_2b4 = c.mUnk_08;
        a->mUnk_2b6 = c.mUnk_0a;
        a->mUnk_2ce = c.mUnk_22;
        a->mUnk_2c0 = c.mUnk_14;
        a->mUnk_2c4 = c.mUnk_18;
    }
    func_02070c90(a, b, &a->mUnk_2ac);
}

void func_02070c90(MenuMgr *a, s32 b, s32 *c) {
    switch (b) {
        case 1:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x8e8)) MenuMiniMapFirst(c);
            break;
        case 2:
            if (data_020f18c8->vfunc_21(0)) {
                a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x59b4)) MenuMiniMapCapture(c);
            } else {
                a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x59c0)) MenuMiniMapNormal(c);
            }
            break;
        case 3:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x4dc0)) MenuPlayer(c);
            break;
        case 4:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x4d48)) MenuPlayerNoMenu(c);
            break;
        case 5:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x40a4)) MenuNote(c);
            break;
        case 6:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x3368)) MenuNoteTap(c);
            break;
        case 7:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x5500)) MenuMission(c);
            break;
        case 10:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x81b4)) MenuFile(*(Unk020737c8D *) c);
            break;
        case 13:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x60f0)) MenuPokemon(*(Unk020737c8D *) c, 13, 3);
            break;
        case 14:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x5fe8)) MenuPokemonTap(*(Unk020737c8D *) c, 14);
            break;
        case 15:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x60f0)) MenuPokemon(*(Unk020737c8D *) c, 15, 2);
            break;
        case 16:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x60f0)) MenuPokemon(*(Unk020737c8D *) c, 16, 20);
            break;
        case 17:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x5fe8)) MenuPokemonTap(*(Unk020737c8D *) c, 17);
            break;
        case 18:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x5fd0)) MenuPokemonNewEntry(*(Unk020737c8D *) c);
            break;
        case 19:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x5ff4)) MenuYakumono(*(Unk020737c8D *) c);
            break;
        case 20:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x3dc8)) MenuCapture(c);
            break;
        case 21:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x7d38)) MenuSetUp(c);
            break;
        case 27:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0xa318)) MenuClearChecker(c);
            break;
        case 28:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x14a4)) MenuContest(c);
            break;
        case 22:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x54f8)) MenuRangerTest(c);
            break;
        case 23:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x54f8)) MenuCaptureCompe(c);
            break;
        case 24:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x4814)) MenuRangerTestRanking(c);
            break;
        case 25:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x4814)) MenuCaptureCompeRanking(c);
            break;
        case 29:
            a->mUnk_09c = (Unk020f4724B *) new (::operator new(0x7650)) MenuDictionary(*(Unk020737c8D *) c);
            break;
    }
    a->mUnk_0a0 = b;
    a->mUnk_2d0 = 0;
}

void func_02070c74(MenuMgr *a, s32 b) {
    a->mUnk_2ac = b;
    a->mUnk_2c9 = 0;
    func_0207107c(a, 2);
}

void func_02070c4c(MenuMgr *a, s32 b) {
    a->mUnk_2ac = b;
    a->mUnk_2c9 = 0;
    func_02070aac(a, 15, 128, 96, 0);
}

void func_02070bfc(MenuMgr *a) {
    if (a->mUnk_0a0 != 3) {
        a->mUnk_2b4 = 24;
        a->mUnk_2b6 = -32;
        a->mUnk_2cc = 0;
        a->mUnk_2cd = 0;
        a->mUnk_2c9 = 0;
        a->mUnk_2ce = 0;
        func_0207107c(a, 3);
    }
}

void func_02070aac(MenuMgr *a, s32 b, s32 c, s32 d, u8 e) {
    if (a->mUnk_0a0 == 3) {
        return;
    }
    a->mUnk_2b0 = c;
    a->mUnk_2b2 = d;
    a->mUnk_2b4 = 24;
    a->mUnk_2b6 = -32;
    a->mUnk_2cc = 0;
    a->mUnk_2cd = e;
    a->mUnk_2c9 = 0;
    a->mUnk_2ce = 0;
    switch (b) {
        case 1:
            OFFSET_PTR(Unk020737c8C, a, 0x8c)->vfunc_2(29);
            func_020706f4(a);
            func_02070788(a);
            func_020707c8(a);
            func_0207107c(a, 3);
            break;
        case 2:
            func_0207107c(a, 4);
            break;
        case 8:
            if (a->mUnk_0a0 != 20) {
                func_0207107c(a, 20);
            }
            break;
        case 7:
            a->mUnk_09c->vfunc_10(15);
            break;
        case 9:
            a->mUnk_09c->vfunc_10(18);
            break;
        case 10:
            func_0207107c(a, 15);
            break;
        case 11:
            func_0207107c(a, 22);
            break;
        case 12:
            func_0207107c(a, 23);
            break;
        case 13:
            func_0207107c(a, 24);
            break;
        case 14:
            func_0207107c(a, 25);
            break;
        case 15:
            func_0207107c(a, 6);
            break;
        case 16:
            func_0207107c(a, 28);
            break;
        case 17:
            if (a->mUnk_0a0 == 2) {
                a->mUnk_09c->vfunc_10(29);
            } else {
                func_02070c74(a, a->mUnk_2ac);
                a->mUnk_2c9 = 29;
            }
            break;
    }
}

void func_02070a8c(MenuMgr *a, s32 b, s32 c, s32 d, u8 e) {
    if (a->mUnk_0a0 != 3 && a->mUnk_0a0 != 20) {
        func_020709e4(a, b, c, d, e);
    }
}

void func_020709e4(MenuMgr *a, s32 b, s32 c, s32 d, u8 e) {
    a->mUnk_2bc = c;
    a->mUnk_2b8 = d;
    a->mUnk_2cc = e;
    a->mUnk_2cd = 0;
    a->mUnk_2b0 = 128;
    a->mUnk_2b2 = 96;
    a->mUnk_2b4 = 24;
    a->mUnk_2b6 = -32;
    a->mUnk_2c9 = 0;
    a->mUnk_2ce = 0;
    switch (b) {
        case 3:
            func_0207107c(a, 14);
            break;
        case 4:
            func_0207107c(a, 17);
            break;
        case 5:
            func_0207107c(a, 19);
            break;
        case 6:
            func_0207107c(a, 18);
            break;
    }
}

void func_020709c4(MenuMgr *a, s32 b) {
    a->mUnk_2c8 = b;
    func_02070aac(a, 11, 128, 96, 0);
}

int func_02070968(MenuMgr *a) {
    s32 b = a->mUnk_0a0;
    if (a->mUnk_0a4 == b) {
        switch (b) {
            case 3:
            case 4:
            case 6:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 22:
            case 23:
            case 24:
            case 25:
                return 1;
        }
    }
    return 0;
}

void func_02070950(MenuMgr *a) {
    if (func_02070968(a)) {
        func_0207107c(a, 2);
    }
}

int func_02070920(MenuMgr *a) {
    if (a->mUnk_0a0 == a->mUnk_0a4) {
        if (func_020708f0(a)) {
            return 0;
        }
        if ((u32) a->mUnk_0a0 <= 2) {
            return 0;
        }
    }
    return 1;
}

int func_020708f0(MenuMgr *a) {
    if (a->mUnk_0a0 == 17 || a->mUnk_0a0 == 14 || a->mUnk_0a0 == 19) {
        return 1;
    }
    if (a->mUnk_0a4 == 17 || a->mUnk_0a4 == 14 || a->mUnk_0a4 == 19) {
        return 1;
    }
    return 0;
}

int func_020708cc(MenuMgr *a, s32 b, s32 c) {
    Unk020f4724B *d = a->mUnk_09c;
    if (d != 0 && d->vfunc_9(b, c) != -1) {
        return 1;
    }
    return 0;
}

int func_020708b0(MenuMgr *a) {
    Unk020f4724B *b = a->mUnk_09c;
    if (b == 0) {
        return 0;
    }
    return b->vfunc_18();
}

void func_0207089c(MenuMgr *a, s32 b, s32 c) {
    a->mUnk_204 = b;
    func_02062970(OFFSET_PTR(Unk02063384, a, 0xb4), b, c);
}

void func_02070884(MenuMgr *a, s32 b) {
    a->mUnk_204 = b;
    func_02062958(OFFSET_PTR(Unk02063384, a, 0xb4), a->mUnk_204);
}

void func_02070878(MenuMgr *a, s32 b) {
    func_02062940(OFFSET_PTR(Unk02063384, a, 0xb4), b);
}

void func_0207085c(MenuMgr *a) {
    if (a->mUnk_204 > 0) {
        a->mUnk_204 = a->mUnk_204 - 1;
    }
    func_0206292c(OFFSET_PTR(Unk02063384, a, 0xb4));
}

void func_02070838(MenuMgr *a) {
    if (a->mUnk_204 < 90) {
        a->mUnk_204 = a->mUnk_204 + 1;
    }
    func_02062958(OFFSET_PTR(Unk02063384, a, 0xb4), a->mUnk_204);
}

void func_0207082c(MenuMgr *a, s32 b) {
    func_0206291c(OFFSET_PTR(Unk02063384, a, 0xb4), b);
}

void func_02070820(MenuMgr *a, s32 b) {
    func_02062908(OFFSET_PTR(Unk02063384, a, 0xb4), b);
}

void func_02070814(MenuMgr *a, s32 b) {
    func_020628f8(OFFSET_PTR(Unk02063384, a, 0xb4), b);
}

void func_02070808(MenuMgr *a, s32 b) {
    func_020627e0(OFFSET_PTR(Unk02063384, a, 0xb4), b);
}

void func_020707e8(Unk020707e8 *a) {
    func_02062ea0(&a->mUnk_b4);
    func_02062718((Unk02062244 *) &a->mUnk_b4, 0);
    func_02063384(&a->mUnk_b4);
}

static inline u32 func_02070318_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_02070318_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_020707c8(MenuMgr *a) {
    func_02062718(OFFSET_PTR(Unk02062244, a, 0xb4), 1);
    func_02063260(OFFSET_PTR(Unk02063384, a, 0xb4));
    func_02062d9c(OFFSET_PTR(Unk02063384, a, 0xb4));
}

static inline void *func_02070208_inline(Unk020f4734 *g, s32 n) {
    if (g->mUnk_04[n].mUnk_08 != 0) {
        return *g->mUnk_04[n].mUnk_08;
    } else if (g->mUnk_04[n].mUnk_10 != 0) {
        return *(void **) g->mUnk_04[n].mUnk_10;
    } else {
        return 0;
    }
}

void func_02070798(MenuMgr *a, s32 b) {
    if (data_020f18c8->vfunc_21(0)) {
        func_0208cd80(OFFSET_PTR(MenuCompeTimer, a, 0x208), b);
    }
}

void func_02070788(MenuMgr *a) {
    func_0208cd44(OFFSET_PTR(MenuCompeTimer, a, 0x208));
}

void func_02070750(MenuMgr *a) {
    s32 b = 0;
    s32 c;
    for (c = 0; c < 7; c++) {
        a->mUnk_270[c] = b;
        a->mUnk_28c[c] = b;
    }
    a->mUnk_2a8 = b;
    a->mUnk_2aa = b;
}

void func_02070700(MenuMgr *a, s32 b, s32 c) {
    s32 d;
    for (d = 6; d > 0; d--) {
        a->mUnk_270[d] = a->mUnk_270[d - 1];
        a->mUnk_28c[d] = a->mUnk_28c[d - 1];
    }
    a->mUnk_270[0] = b;
    a->mUnk_28c[0] = c;
    a->mUnk_2a8 = a->mUnk_2a8 + 1;
    a->mUnk_2aa = 1;
}

void func_020706f4(MenuMgr *a) {
    a->mUnk_2dc = 0;
}

void func_02070578(MenuMgr *a, s32 b, s32 c) {
    Unk020b4f84 d;
    FSFile e;
    void *f;
    u8 *g;
    if (b == 0) {
        if (a->mUnk_0a8->mUnk_54 != 0) {
            func_0208ddd4(a->mUnk_0a8);
        }
        func_02029f5c(a->mUnk_0a8, 1);
    } else {
        if (a->mUnk_0ac == b && c == 0) {
            if (a->mUnk_0a8->mUnk_54 != 0) {
                func_0208ddd4(a->mUnk_0a8);
            }
            func_0208de00(a->mUnk_0a8, 1);
        } else if (a->mUnk_0ac != 0 && a->mUnk_0ac == b && c == 0) {
        } else {
            if (a->mUnk_0a8->mUnk_54 != 0) {
                func_0208ddd4(a->mUnk_0a8);
            }
            func_020b5124(&d);
            func_020cbe2c(&e);
            func_020b45b8(&e, data_020ead2c);
            f = func_020b20e8(func_02070318_inline(&e, 1));
            func_020b44a0(&e, f, 0);
            DC_FlushRange(f, func_020b4554(&e));
            func_020b5148(&d, f, func_020b4554(&e));
            g = func_020b4fb0(&d, data_020ead60);
            if ((u32) (b - 28) <= 1) {
                func_0208dea0(a->mUnk_0a8, ((char **) g)[b], data_020ead1c, 1);
            } else {
                func_0208de18(a->mUnk_0a8, ((char **) g)[b], 1);
            }
            func_020b20b0(f);
            if (func_02070318_inline2(&e)) {
                FS_CloseFile(&e);
            }
        }
        func_02029f10(a->mUnk_0a8, -40, 220);
        func_02029eb4(a->mUnk_0a8);
        func_02029f5c(a->mUnk_0a8, 0);
        func_02029ee4(a->mUnk_0a8, 1);
        func_02029f1c(a->mUnk_0a8, 1);
    }
    a->mUnk_0ac = b;
    a->mUnk_0b0 = 0;
}

void func_02070418(MenuMgr *a, s32 b, const char *c, s32 d) {
    Unk020b4f84 e;
    FSFile f;
    void *g;
    if (b == 0) {
        if (a->mUnk_0a8->mUnk_54 != 0) {
            func_0208ddd4(a->mUnk_0a8);
        }
        func_02029f5c(a->mUnk_0a8, 1);
    } else {
        if (a->mUnk_0ac == b && d == 0) {
            if (a->mUnk_0a8->mUnk_54 != 0) {
                func_0208ddd4(a->mUnk_0a8);
            }
            func_0208de00(a->mUnk_0a8, 1);
        } else if (a->mUnk_0ac != 0 && a->mUnk_0ac == b && d == 0) {
        } else {
            if (a->mUnk_0a8->mUnk_54 != 0) {
                func_0208ddd4(a->mUnk_0a8);
            }
            func_020b5124(&e);
            func_020cbe2c(&f);
            func_020b45b8(&f, data_020ead2c);
            g = func_020b20e8(func_02070318_inline(&f, 1));
            func_020b44a0(&f, g, 0);
            DC_FlushRange(g, func_020b4554(&f));
            func_020b5148(&e, g, func_020b4554(&f));
            func_0208dea0(a->mUnk_0a8, ((char **) func_020b4fb0(&e, data_020ead60))[b], c, 1);
            func_020b20b0(g);
            if (func_02070318_inline2(&f)) {
                FS_CloseFile(&f);
            }
        }
        func_02029f10(a->mUnk_0a8, -40, 220);
        func_02029eb4(a->mUnk_0a8);
        func_02029f5c(a->mUnk_0a8, 0);
        func_02029ee4(a->mUnk_0a8, 1);
        func_02029f1c(a->mUnk_0a8, 1);
    }
    a->mUnk_0ac = b;
    a->mUnk_0b0 = 0;
}

void func_02070318(MenuMgr *a, s32 b) {
    Unk020b4f84 c;
    FSFile d;
    void *e;
    if (a->mUnk_0a8->mUnk_54 != 0) {
        func_0208ddd4(a->mUnk_0a8);
    }
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020ead2c);
    e = func_020b20e8(func_02070318_inline(&d, 1));
    func_020b44a0(&d, e, 0);
    DC_FlushRange(e, func_020b4554(&d));
    func_020b5148(&c, e, func_020b4554(&d));
    func_0208de18(a->mUnk_0a8, ((char **) func_020b4fb0(&c, "pokemon_deoxys_filename"))[b], 1);
    func_020b20b0(e);
    if (func_02070318_inline2(&d)) {
        FS_CloseFile(&d);
    }
    func_02029f10(a->mUnk_0a8, -40, 220);
    func_02029eb4(a->mUnk_0a8);
    func_02029f5c(a->mUnk_0a8, 0);
    func_02029ee4(a->mUnk_0a8, 1);
    func_02029f1c(a->mUnk_0a8, 1);
    a->mUnk_0ac = 213;
    a->mUnk_0b0 = 0;
}

void func_02070208(MenuMgr *a, s32 b, s32 c) {
    if (b == 0) {
        if (a->mUnk_0a8->mUnk_54 != 0) {
            func_0208ddd4(a->mUnk_0a8);
        }
        func_02029f5c(a->mUnk_0a8, 1);
    } else {
        if (a->mUnk_0b0 == b && c == 0) {
            if (a->mUnk_0a8->mUnk_54 != 0) {
                func_0208ddd4(a->mUnk_0a8);
            }
            func_0208de00(a->mUnk_0a8, 3);
        } else if (a->mUnk_0b0 != 0 && a->mUnk_0b0 == b && c == 0) {
        } else if (a->mUnk_2b8 == 46) {
            func_0208de18(a->mUnk_0a8, "pz/haganeil_z.dat", 1);
        } else {
            void *f = func_02070208_inline(data_020f4734, b);
            func_0208dea0(a->mUnk_0a8, (const char *) f, data_020ead1c, 3);
        }
        func_02029f10(a->mUnk_0a8, -40, 220);
        func_02029eb4(a->mUnk_0a8);
        func_02029f5c(a->mUnk_0a8, 0);
        func_02029ee4(a->mUnk_0a8, 1);
        func_02029f1c(a->mUnk_0a8, 1);
    }
    a->mUnk_0b0 = b;
    a->mUnk_0ac = 0;
}

void func_020701e4(MenuMgr *a) {
    if (a->mUnk_0a8 != 0) {
        func_02029eb4(a->mUnk_0a8);
        if (a->mUnk_0a8->mUnk_54 != 0) {
            func_0208ddd4(a->mUnk_0a8);
        }
    }
}

void func_020701d0(MenuMgr *p, s32 q, s32 r) {
    if (p->mUnk_0a8 != 0) {
        func_02029f10(p->mUnk_0a8, q, r);
    }
}

s32 func_020701b8(Unk0207018c *a) {
    if (a->mUnk_a8 != 0) {
        return func_02029ef4(a->mUnk_a8);
    }
    return 0;
}

s32 func_020701a0(Unk0207018c *a) {
    if (a->mUnk_a8 != 0) {
        return func_02029eec(a->mUnk_a8);
    }
    return 0;
}

void func_0207018c(MenuMgr *a, s32 b) {
    if (a->mUnk_0a8 != 0) {
        func_02029f5c(a->mUnk_0a8, b);
    }
}

s32 func_02070174(Unk0207018c *a) {
    if (a->mUnk_a8 != 0) {
        return func_0202a074(a->mUnk_a8);
    }
    return 1;
}

void func_02070170(void *a) {}

void func_0207016c(void *a) {}

void func_02070168(void *a) {}

void func_02070164(void *a) {}

void func_02070160(void *a) {}

void func_0207015c(void *a) {}

s32 func_02070158(void *a) {
    return 0;
}

void func_02070154(void *a) {}

void func_02070150(void *a) {}

s32 func_02070148(void *a) {
    return -1;
}

void func_020700dc(Unk020700dcB *a, Unk020700dc *b) {
    b->mUnk_00 = a->mUnk_14;
    b->mUnk_04 = a->mUnk_18;
    b->mUnk_06 = a->mUnk_1a;
    b->mUnk_08 = a->mUnk_1c;
    b->mUnk_0a = a->mUnk_1e;
    b->mUnk_0c = a->mUnk_20;
    b->mUnk_10 = a->mUnk_24;
    b->mUnk_14 = a->mUnk_28;
    b->mUnk_18 = a->mUnk_2c;
    b->mUnk_1c = a->mUnk_30;
    b->mUnk_1d = a->mUnk_31;
    b->mUnk_1e = a->mUnk_32;
    b->mUnk_1f = a->mUnk_33;
    b->mUnk_20 = a->mUnk_34;
    b->mUnk_21 = a->mUnk_35;
    b->mUnk_22 = a->mUnk_36;
}

s32 func_020700d8(void *a) {
    return 0;
}

s32 MenuDictionary::func_v6() {
    return 29;
}

void MenuDictionary::func_v3() {}

s32 func_020700cc(void *a) {
    return 27;
}

void func_020700c8(void *a) {}

s32 func_020700bc(void *a) {
    return *OFFSET_PTR(s32, a, 0x1434);
}

BOOL func_020700ac(void *a) {
    return func_0208e8e8(OFFSET_PTR(UnkStruct_0208eebc, a, 0x13c4));
}

void MenuContest::func_v15() {}

s32 MenuContest::func_v6() {
    return 28;
}

void MenuContest::func_v3() {}

s32 func_02070094(void *a) {
    return *OFFSET_PTR(s32, a, 0x3db8);
}

BOOL func_02070084(void *a) {
    return func_0208e8e8(OFFSET_PTR(UnkStruct_0208eebc, a, 0x3d48));
}

s32 MenuCapture::func_v6() {
    return 20;
}

void MenuCapture::func_v3() {}

void func_02070078(void *a) {}

void func_02070074(void *a) {}

void func_02070070(void *a) {}

s32 MenuFile::func_v6() {
    return 3;
}

void MenuFile::func_v3() {}

s32 MenuPokemonBase::func_v18() {
    return *OFFSET_PTR(u8, this, 0x5fbd);
}

s32 MenuPokemonBase::func_v19() {
    return *OFFSET_PTR(s32, this, 0x5148);
}

void MenuPokemonBase::func_v3() {}

s32 MenuYakumono::func_v6(s32 a, s32 b, s32 c) {
    return 19;
}

s32 MenuPokemonNewEntry::func_v26() {
    return 18;
}

s32 MenuPokemonNewEntry::func_v6(s32 a, s32 b, s32 c) {
    return 18;
}

s32 func_02070034(void *a) {
    return *OFFSET_PTR(s32, a, 0x5fd8);
}

s32 func_02070028(void *a) {
    return *OFFSET_PTR(s32, a, 0x5fe8);
}

s32 func_02070024(void *a) {
    return 0;
}

s32 MenuSetUpBase::func_v6() {
    return 21;
}

void MenuSetUpBase::func_v3() {}

s32 MenuRankingBase::func_v19() {
    return *OFFSET_PTR(s32, this, 0x480c);
}

void MenuRankingBase::func_v3() {}

s32 MenuCaptureCompeRanking::func_v6() {
    return 25;
}

MenuCaptureCompeRanking::~MenuCaptureCompeRanking() {}

s32 MenuRangerTestRanking::func_v6() {
    return 24;
}

MenuRangerTestRanking::~MenuRangerTestRanking() {}

s32 MenuMissionQuestBase::func_v19() {
    return *OFFSET_PTR(s32, this, 0x54d8);
}

void MenuMissionQuestBase::func_v3() {}

s32 MenuCaptureCompe::func_v6() {
    return 23;
}

MenuCaptureCompe::~MenuCaptureCompe() {}

s32 MenuRangerTest::func_v6() {
    return 22;
}

MenuRangerTest::~MenuRangerTest() {}

s32 MenuMission::func_v6() {
    return 5;
}

void func_0206fef4(void *a) {}

s32 func_0206fef0(void *a) {
    return 6;
}

s32 func_0206feec(void *a) {
    return 5;
}

s32 MenuPlayerNoMenu::func_v6() {
    return 4;
}

void MenuPlayerNoMenu::func_v3() {}

s32 MenuPlayer::func_v6() {
    return 3;
}

void MenuPlayer::func_v3() {}

s32 func_0206fed0(void *a) {
    return *OFFSET_PTR(s32, a, 0x599c);
}

BOOL func_0206fec0(void *a) {
    return func_0208e8e8(OFFSET_PTR(UnkStruct_0208eebc, a, 0x592c));
}

s32 MenuMiniMapBase::func_v6() {
    return 2;
}

void MenuMiniMapBase::func_v3() {}

void MenuMiniMapNormal::func_v27() {}

s32 MenuMiniMapFirst::func_v19() {
    return mUnk_08e0;
}

BOOL func_0206fe98(void *a) {
    return func_0208e8e8(OFFSET_PTR(UnkStruct_0208eebc, a, 0x870));
}

s32 MenuMiniMapFirst::func_v6() {
    return 1;
}

void MenuMiniMapFirst::func_v3() {}

void TouchObj::vfunc_10() {
    if (func_02029e68(this) == 0) {
        Obj::vfunc_10();
    }
}

void SubTextureObj::vfunc_10() {
    Obj::vfunc_10();
}

SubTextureObj::~SubTextureObj() {
    func_020b20b0(mUnk_4c);
}
