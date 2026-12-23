#include "Message/message_text_mgr.h"
#include "Menu/menu_screens.h"
#include "Runtime/string_copy.h"
#include "Mission/mission_variables.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "File/file_seek.h"
#include "File/compressible_file_open.h"
#include "file_open_read_and_seek.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "formatted_print_to_buffer_and_stream.h"
#include "Character/character_mgr.h"
#include "Save/game_data.h"
#include "Player/player_data.h"
#include "Mission/mission_load_and_play_stats.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Character/character_talk.h"
#include "File/compressible_file.h"

#pragma thumb on

static const TextKindRow gTextKindTable[24] = {
    {0, 0, 0},        {0, 0x1f5, 0x10}, {1, 0x190, 0x10}, {0, 0x1fa, 0x10}, {1, 0x194, 0x10}, {0, 0x1f9, 0x10},
    {1, 0x193, 0x10}, {1, 0x1f6, 0x10}, {1, 0x191, 0x10}, {0, 0x1f4, 0x10}, {1, 0x12d, 0x10}, {1, 0, 0},
    {0, 0x1fb, 0x10}, {0, 0x1fc, 0x10}, {0, 0x1fd, 0x10}, {1, 0x195, 0x10}, {0, 0xd3, 0x10},  {1, 0xd5, 0x10},
    {0, 0xd8, 0x10},  {1, 0x12f, 0x10}, {1, 0xd7, 0x10},  {1, 0xce, 0x10},  {0, 0xd4, 0x10},  {0, 0x12e, 0x10},
};

static char gNpcNameDatName[] = "text/npc_name.dat";
static char gScenarioTextDatName[] = "text/scenario_text.dat";
static char gYakumonoNameDatName[] = "text/yakumono_name.dat";
static char gPokemonNameDatName[] = "text/pokemon_name.dat";
static char gMessageTapDatName[] = "mission/message_tap.dat";
static char gMapTextDatName[] = "text/map_text.dat";
static char gItemTextDatName[] = "text/item_text.dat";
static char gTrialTextDatName[] = "text/trial_text.dat";
static char gPokemonBunruiDatName[] = "text/pokemon_bunrui.dat";
static char gTrialRanknameDatName[] = "text/trial_rankname.dat";
static char gMessageMissionex1aDatName[] = "mission/message_missionex1a.dat";
static char gMessageMissionex1bDatName[] = "mission/message_missionex1b.dat";
static char gMessageMission001DatName[] = "mission/message_mission001.dat";
static char gMessageMission002DatName[] = "mission/message_mission002.dat";
static char gMessageMission003DatName[] = "mission/message_mission003.dat";
static char gMessageMission004DatName[] = "mission/message_mission004.dat";
static char gMessageMission011DatName[] = "mission/message_mission011.dat";
static char gMessageMission005DatName[] = "mission/message_mission005.dat";
static char gMessageMission006DatName[] = "mission/message_mission006.dat";
static char gMessageMission007DatName[] = "mission/message_mission007.dat";
static char gMessageMission008DatName[] = "mission/message_mission008.dat";
static char gMessageMission009DatName[] = "mission/message_mission009.dat";
static char gMessageMission010DatName[] = "mission/message_mission010.dat";
static char gMessageMission012DatName[] = "mission/message_mission012.dat";
static char gMessageMission013DatName[] = "mission/message_mission013.dat";
static char gMessageMission014DatName[] = "mission/message_mission014.dat";
static char gMessageMission015DatName[] = "mission/message_mission015.dat";
static char gMessageMission016DatName[] = "mission/message_mission016.dat";
static char gMessageMission017DatName[] = "mission/message_mission017.dat";
static char gMessageMission018DatName[] = "mission/message_mission018.dat";
static char gMessageMission019DatName[] = "mission/message_mission019.dat";
static char gMessageMission020DatName[] = "mission/message_mission020.dat";
static char gMessageQuest039DatName[] = "mission/message_quest039.dat";
static char gMessageQuest068DatName[] = "mission/message_quest068.dat";
static char gMessageQuest013DatName[] = "mission/message_quest013.dat";
static char gMessageQuest078DatName[] = "mission/message_quest078.dat";
static char gMessageQuest070DatName[] = "mission/message_quest070.dat";
static char gMessageM001m002DatName[] = "mission/message_m001m002.dat";
static char gMessageM002m003DatName[] = "mission/message_m002m003.dat";
static char gMessageM003m004DatName[] = "mission/message_m003m004.dat";
static char gMessageM004m005DatName[] = "mission/message_m004m005.dat";
static char gMessageM005m006DatName[] = "mission/message_m005m006.dat";
static char gMessageM006m007DatName[] = "mission/message_m006m007.dat";
static char gMessageM007m008DatName[] = "mission/message_m007m008.dat";
static char gMessageM008m009DatName[] = "mission/message_m008m009.dat";
static char gMessageM009m010DatName[] = "mission/message_m009m010.dat";
static char gMessageM010m011DatName[] = "mission/message_m010m011.dat";
static char gMessageQuest021DatName[] = "mission/message_quest021.dat";
static char gMessageM012m013DatName[] = "mission/message_m012m013.dat";
static char gMessageM013m014DatName[] = "mission/message_m013m014.dat";
static char gMessageQuest054DatName[] = "mission/message_quest054.dat";
static char gMessageMission100DatName[] = "mission/message_mission100.dat";
static char gMessageRangertestDatName[] = "mission/message_rangertest.dat";
static char gMessageArenaDatName[] = "mission/message_arena.dat";
static char gMessageOpeningDatName[] = "mission/message_opening.dat";
static char gMessageMcarenaDatName[] = "mission/message_mcarena.dat";
static char gMessageCommuDatName[] = "mission/message_commu.dat";
static char gMessageAstroDatName[] = "mission/message_astro.dat";
static char gMessageNameselectDatName[] = "mission/message_nameselect.dat";
static char gMessageQuest053DatName[] = "mission/message_quest053.dat";
static char gMessageOperateDatName[] = "mission/message_operate.dat";
static char gMessageEndingDatName[] = "mission/message_ending.dat";
static char gScenarioNameDatName[] = "text/scenario_name.dat";
static char gTrialTypenameDatName[] = "text/trial_typename.dat";
static char gMessageFieldDatName[] = "mission/message_field.dat";
static char gMessageMenuDatName[] = "mission/message_menu.dat";
static char gMessageDebugDatName[] = "mission/message_debug.dat";
static char gMessagePowerlineDatName[] = "mission/message_powerline.dat";
static char gMessageQuest051DatName[] = "mission/message_quest051.dat";
static char gMessageDictionaryDatName[] = "mission/message_dictionary.dat";
static char gMessageQuest029DatName[] = "mission/message_quest029.dat";
static char gMessageBrowserDatName[] = "mission/message_browser.dat";
static char gMessageMcharapperDatName[] = "mission/message_mcharapper.dat";
static char gMessageFreenpccityDatName[] = "mission/message_freenpccity.dat";
static char gMessageFreenpcnorthDatName[] = "mission/message_freenpcnorth.dat";
static char gMessageFreenpcsouthDatName[] = "mission/message_freenpcsouth.dat";
static char gMessageFreenpcwestDatName[] = "mission/message_freenpcwest.dat";
static char gMessageQuest074DatName[] = "mission/message_quest074.dat";
static char gMessageQuest031DatName[] = "mission/message_quest031.dat";
static char gMessageQuest025DatName[] = "mission/message_quest025.dat";
static char gMessageQuest012DatName[] = "mission/message_quest012.dat";
static char gMessageTitleDatName[] = "mission/message_title.dat";
static char gMessageWslot382DatName[] = "mission/message_wslot382.dat";
static char gMessageRecordDatName[] = "mission/message_record.dat";
static char gMessageSystemDatName[] = "mission/message_system.dat";
static char gMessageRbDatName[] = "mission/message_rb.dat";
static char gYakumonoTextDatName[] = "text/yakumono_text.dat";
static char gMapNameDatName[] = "text/map_name.dat";
static char gItemNameDatName[] = "text/item_name.dat";
static char gTrialNameDatName[] = "text/trial_name.dat";
static char gMessageContestDatName[] = "mission/message_contest.dat";
static char gMessageQuest008DatName[] = "mission/message_quest008.dat";
static char gMessageQuest045DatName[] = "mission/message_quest045.dat";
static char gMessageQuest050DatName[] = "mission/message_quest050.dat";
static char gMessageQuest007DatName[] = "mission/message_quest007.dat";
static char gMessageQuest005DatName[] = "mission/message_quest005.dat";
static char gMessageQuest002DatName[] = "mission/message_quest002.dat";
static char gMessageQuest001DatName[] = "mission/message_quest001.dat";
static char gMessageQuest003DatName[] = "mission/message_quest003.dat";
static char gMessageQuest009DatName[] = "mission/message_quest009.dat";
static char gMessageYakumonoDatName[] = "mission/message_yakumono.dat";
static char gMessageQuest067DatName[] = "mission/message_quest067.dat";
static char gMessageQuest049DatName[] = "mission/message_quest049.dat";
static char gMessageQuest077DatName[] = "mission/message_quest077.dat";
static char gMessageQuest033DatName[] = "mission/message_quest033.dat";
static char gMessageQuest032DatName[] = "mission/message_quest032.dat";
static char gMessageQuest017DatName[] = "mission/message_quest017.dat";
static char gMessageQuest018DatName[] = "mission/message_quest018.dat";
static char gMessageTutorialDatName[] = "mission/message_tutorial.dat";
static char gMessageQuest027DatName[] = "mission/message_quest027.dat";
static char gMessageQuest020DatName[] = "mission/message_quest020.dat";
static char gMessageM016m018DatName[] = "mission/message_m016m018.dat";
static char gMessageQuest062DatName[] = "mission/message_quest062.dat";
static char gMessageQuest022DatName[] = "mission/message_quest022.dat";
static char gMessageM018m020DatName[] = "mission/message_m018m020.dat";
static char gMessageQuest026DatName[] = "mission/message_quest026.dat";
static char gMessageQuest037DatName[] = "mission/message_quest037.dat";
static char gMessageM014m016DatName[] = "mission/message_m014m016.dat";
static char gMessageQuest024DatName[] = "mission/message_quest024.dat";
static char gMessageQuest030DatName[] = "mission/message_quest030.dat";
static char gMessageQuest061DatName[] = "mission/message_quest061.dat";
static char gMessageQuest057DatName[] = "mission/message_quest057.dat";
static char gMessageQuest016DatName[] = "mission/message_quest016.dat";
static char gMessageQuest073DatName[] = "mission/message_quest073.dat";
static char gMessageQuest036DatName[] = "mission/message_quest036.dat";
static char gMessageQuest060DatName[] = "mission/message_quest060.dat";
static char gMessageM000m001DatName[] = "mission/message_m000m001.dat";
static char gMessageWslot383DatName[] = "mission/message_wslot383.dat";
static char gMessageQuest040DatName[] = "mission/message_quest040.dat";
static char gMessageQuest063DatName[] = "mission/message_quest063.dat";
static char gMessageQuest042DatName[] = "mission/message_quest042.dat";
static char gMessageQuest064DatName[] = "mission/message_quest064.dat";
static char gMessageQuest044DatName[] = "mission/message_quest044.dat";
static char gMessageQuest065DatName[] = "mission/message_quest065.dat";
static char gMessageQuest011DatName[] = "mission/message_quest011.dat";
static char gMessageQuest010DatName[] = "mission/message_quest010.dat";
static char gMessageQuest004DatName[] = "mission/message_quest004.dat";
static char gMessageQuest006DatName[] = "mission/message_quest006.dat";
static char gMessageM011m012DatName[] = "mission/message_m011m012.dat";
static char gMessageWslot151DatName[] = "mission/message_wslot151.dat";
static char gMessageQuest015DatName[] = "mission/message_quest015.dat";
static char gMessageQuest052DatName[] = "mission/message_quest052.dat";
static char gMessageQuest019DatName[] = "mission/message_quest019.dat";
static char gMessageQuest055DatName[] = "mission/message_quest055.dat";
static char gMessageQuest038DatName[] = "mission/message_quest038.dat";
static char gMessageWslot384DatName[] = "mission/message_wslot384.dat";
static char gMessageQuest023DatName[] = "mission/message_quest023.dat";
static char gMessageQuest058DatName[] = "mission/message_quest058.dat";
static char gMessageQuest059DatName[] = "mission/message_quest059.dat";
static char gMessageQuest028DatName[] = "mission/message_quest028.dat";
static char gMessageMcfisherDatName[] = "mission/message_mcfisher.dat";
static char gMessagePokewazaDatName[] = "mission/message_pokewaza.dat";
static char gMessageQuest041DatName[] = "mission/message_quest041.dat";
static char gMessageQuest075DatName[] = "mission/message_quest075.dat";
static char gMessageQuest066DatName[] = "mission/message_quest066.dat";
static char gMessageQuest047DatName[] = "mission/message_quest047.dat";
static char gMessageQuest048DatName[] = "mission/message_quest048.dat";
static char gMessageQuest014DatName[] = "mission/message_quest014.dat";
static char gMessageQuest069DatName[] = "mission/message_quest069.dat";
static char gMessageMex1m009DatName[] = "mission/message_mex1m009.dat";
static char gMessageQuest056DatName[] = "mission/message_quest056.dat";
static char gMessageQuest072DatName[] = "mission/message_quest072.dat";
static char gMessageQuest034DatName[] = "mission/message_quest034.dat";
static char gMessageQuest035DatName[] = "mission/message_quest035.dat";
static char gMessageQuest043DatName[] = "mission/message_quest043.dat";
static char gMessageQuest076DatName[] = "mission/message_quest076.dat";
static char gMessageQuest071DatName[] = "mission/message_quest071.dat";
static char gMessageM008mex1DatName[] = "mission/message_m008mex1.dat";
static char gMessageQuest079DatName[] = "mission/message_quest079.dat";
static char gMessageQuest046DatName[] = "mission/message_quest046.dat";
#pragma explicit_zero_data on
static char gEmptyText[] = "";
#pragma explicit_zero_data reset

static const TextFileRow gTextFileTable[172] = {
    {0x1f4, gNpcNameDatName},
    {0x1f5, gYakumonoNameDatName},
    {0x1f6, gScenarioNameDatName},
    {0x1f7, gPokemonNameDatName},
    {0x1f8, gPokemonBunruiDatName},
    {0x1f9, gMapNameDatName},
    {0x1fa, gItemNameDatName},
    {0x1fb, gTrialNameDatName},
    {0x1fc, gTrialRanknameDatName},
    {0x1fd, gTrialTypenameDatName},
    {0x16, gMessageMissionex1aDatName},
    {0x17, gMessageMissionex1bDatName},
    {1, gMessageMission001DatName},
    {2, gMessageMission002DatName},
    {3, gMessageMission003DatName},
    {4, gMessageMission004DatName},
    {5, gMessageMission005DatName},
    {6, gMessageMission006DatName},
    {7, gMessageMission007DatName},
    {8, gMessageMission008DatName},
    {9, gMessageMission009DatName},
    {0xa, gMessageMission010DatName},
    {0xb, gMessageMission011DatName},
    {0xc, gMessageMission012DatName},
    {0xd, gMessageMission013DatName},
    {0xe, gMessageMission014DatName},
    {0xf, gMessageMission015DatName},
    {0x10, gMessageMission016DatName},
    {0x11, gMessageMission017DatName},
    {0x12, gMessageMission018DatName},
    {0x13, gMessageMission019DatName},
    {0x14, gMessageMission020DatName},
    {0x32, gMessageM000m001DatName},
    {0x33, gMessageM001m002DatName},
    {0x34, gMessageM002m003DatName},
    {0x35, gMessageM003m004DatName},
    {0x36, gMessageM004m005DatName},
    {0x37, gMessageM005m006DatName},
    {0x38, gMessageM006m007DatName},
    {0x39, gMessageM007m008DatName},
    {0x3a, gMessageM008m009DatName},
    {0x3b, gMessageM009m010DatName},
    {0x3c, gMessageM010m011DatName},
    {0x3d, gMessageM011m012DatName},
    {0x3e, gMessageM012m013DatName},
    {0x3f, gMessageM013m014DatName},
    {0x40, gMessageM014m016DatName},
    {0x41, gMessageM016m018DatName},
    {0x42, gMessageM018m020DatName},
    {0x43, gMessageM008mex1DatName},
    {0x44, gMessageMex1m009DatName},
    {0x64, gMessageMission100DatName},
    {0xc8, gMessageRangertestDatName},
    {0xc9, gMessageArenaDatName},
    {0xca, gMessageArenaDatName},
    {0xcb, gMessageOperateDatName},
    {0xcc, gMessageContestDatName},
    {0xcd, gMessageAstroDatName},
    {0x3e6, gMessageDebugDatName},
    {0xce, gMessageNameselectDatName},
    {0xcf, gMessageTutorialDatName},
    {0xd0, gMessageOpeningDatName},
    {0xe0, gMessageEndingDatName},
    {0xd1, gMessageRbDatName},
    {0xd2, gMessageTapDatName},
    {0xd3, gMessageTitleDatName},
    {0xd4, gMessageMenuDatName},
    {0xd5, gMessageCommuDatName},
    {0xd6, gMessagePowerlineDatName},
    {0xd7, gMessagePokewazaDatName},
    {0xd8, gMessageDictionaryDatName},
    {0xd9, gMessageMcfisherDatName},
    {0xda, gMessageMcarenaDatName},
    {0xdb, gMessageMcharapperDatName},
    {0xdc, gMessageFreenpccityDatName},
    {0xdd, gMessageFreenpcnorthDatName},
    {0xde, gMessageFreenpcsouthDatName},
    {0xdf, gMessageFreenpcwestDatName},
    {0xe1, gMessageWslot151DatName},
    {0xe2, gMessageWslot382DatName},
    {0xe3, gMessageWslot383DatName},
    {0xe4, gMessageWslot384DatName},
    {0x12c, gMessageFieldDatName},
    {0x12d, gMessageYakumonoDatName},
    {0x12e, gMessageSystemDatName},
    {0x12f, gMessageRecordDatName},
    {0x190, gYakumonoTextDatName},
    {0x191, gScenarioTextDatName},
    {0x193, gMapTextDatName},
    {0x194, gItemTextDatName},
    {0x195, gTrialTextDatName},
    {0xe7, gMessageBrowserDatName},
    {0x385, gMessageQuest001DatName},
    {0x386, gMessageQuest002DatName},
    {0x387, gMessageQuest003DatName},
    {0x388, gMessageQuest004DatName},
    {0x389, gMessageQuest005DatName},
    {0x38a, gMessageQuest006DatName},
    {0x38b, gMessageQuest007DatName},
    {0x38c, gMessageQuest008DatName},
    {0x38d, gMessageQuest009DatName},
    {0x38e, gMessageQuest010DatName},
    {0x38f, gMessageQuest011DatName},
    {0x390, gMessageQuest012DatName},
    {0x391, gMessageQuest013DatName},
    {0x392, gMessageQuest014DatName},
    {0x393, gMessageQuest015DatName},
    {0x394, gMessageQuest016DatName},
    {0x395, gMessageQuest017DatName},
    {0x396, gMessageQuest018DatName},
    {0x397, gMessageQuest019DatName},
    {0x398, gMessageQuest020DatName},
    {0x399, gMessageQuest021DatName},
    {0x39a, gMessageQuest022DatName},
    {0x39b, gMessageQuest023DatName},
    {0x39c, gMessageQuest024DatName},
    {0x39d, gMessageQuest025DatName},
    {0x39e, gMessageQuest026DatName},
    {0x39f, gMessageQuest027DatName},
    {0x3a0, gMessageQuest028DatName},
    {0x3a1, gMessageQuest029DatName},
    {0x3a2, gMessageQuest030DatName},
    {0x3a3, gMessageQuest031DatName},
    {0x3a4, gMessageQuest032DatName},
    {0x3a5, gMessageQuest033DatName},
    {0x3a6, gMessageQuest034DatName},
    {0x3a7, gMessageQuest035DatName},
    {0x3a8, gMessageQuest036DatName},
    {0x3a9, gMessageQuest037DatName},
    {0x3aa, gMessageQuest038DatName},
    {0x3ab, gMessageQuest039DatName},
    {0x3ac, gMessageQuest040DatName},
    {0x3ad, gMessageQuest041DatName},
    {0x3ae, gMessageQuest042DatName},
    {0x3af, gMessageQuest043DatName},
    {0x3b0, gMessageQuest044DatName},
    {0x3b1, gMessageQuest045DatName},
    {0x3b2, gMessageQuest046DatName},
    {0x3b3, gMessageQuest047DatName},
    {0x3b4, gMessageQuest048DatName},
    {0x3b5, gMessageQuest049DatName},
    {0x3b6, gMessageQuest050DatName},
    {0x3b7, gMessageQuest051DatName},
    {0x3b8, gMessageQuest052DatName},
    {0x3b9, gMessageQuest053DatName},
    {0x3ba, gMessageQuest054DatName},
    {0x3bb, gMessageQuest055DatName},
    {0x3bc, gMessageQuest056DatName},
    {0x3bd, gMessageQuest057DatName},
    {0x3be, gMessageQuest058DatName},
    {0x3bf, gMessageQuest059DatName},
    {0x3c0, gMessageQuest060DatName},
    {0x3c1, gMessageQuest061DatName},
    {0x3c2, gMessageQuest062DatName},
    {0x3c3, gMessageQuest063DatName},
    {0x3c4, gMessageQuest064DatName},
    {0x3c5, gMessageQuest065DatName},
    {0x3c6, gMessageQuest066DatName},
    {0x3c7, gMessageQuest067DatName},
    {0x3c8, gMessageQuest068DatName},
    {0x3c9, gMessageQuest069DatName},
    {0x3ca, gMessageQuest070DatName},
    {0x3cb, gMessageQuest071DatName},
    {0x3cc, gMessageQuest072DatName},
    {0x3cd, gMessageQuest073DatName},
    {0x3ce, gMessageQuest074DatName},
    {0x3cf, gMessageQuest075DatName},
    {0x3d0, gMessageQuest076DatName},
    {0x3d1, gMessageQuest077DatName},
    {0x3d2, gMessageQuest078DatName},
    {0x3d3, gMessageQuest079DatName},
    {0, gEmptyText},
};

static u16 gLetterCasePairs[54] = {
    0x41, 0x61, 0x42, 0x62, 0x43, 0x63, 0x44, 0x64, 0x45, 0x65, 0x46, 0x66, 0x47, 0x67, 0x48, 0x68, 0x49, 0x69,
    0x4a, 0x6a, 0x4b, 0x6b, 0x4c, 0x6c, 0x4d, 0x6d, 0x4e, 0x6e, 0x4f, 0x6f, 0x50, 0x70, 0x51, 0x71, 0x52, 0x72,
    0x53, 0x73, 0x54, 0x74, 0x55, 0x75, 0x56, 0x76, 0x57, 0x77, 0x58, 0x78, 0x59, 0x79, 0x5a, 0x7a, 0,    0,
};

// only the first letter stays capital, and the one after "Mr-"
void FixNameCase(u16 *name) {
    s32 i;
    s32 j;
    for (i = 1; name[i] != 0; i++) {
        for (j = 0; gLetterCasePairs[j * 2] != 0; j++) {
            if (name[i] == gLetterCasePairs[j * 2]) {
                name[i] = gLetterCasePairs[j * 2 + 1];
                break;
            }
        }
    }
    if (name[0] == 0x4d && name[1] == 0x72 && name[2] == 0x2d) {
        s32 pos;
        s32 pair;
        for (pos = 3; name[pos] != 0; pos++) {
            for (pair = 0; gLetterCasePairs[pair * 2] != 0; pair++) {
                if (name[pos] == gLetterCasePairs[pair * 2 + 1]) {
                    name[pos] = gLetterCasePairs[pair * 2];
                    return;
                }
            }
        }
    }
}

const char *GetTextFilePath(u32 textId) {
    u32 fileId = textId >> 16;
    s32 i;
    for (i = 0; gTextFileTable[i].mFileId != 0; i++) {
        if (fileId == gTextFileTable[i].mFileId) {
            return gTextFileTable[i].mPath;
        }
    }
    return gTextFileTable[0].mPath;
}

void CopyAsciiText(u16 *dest, char *source) {
    while (*source != 0) {
        *dest++ = *source++;
    }
    *dest = 0;
}

void ResetMessageArgs(MessageArgs *args) {
    args->mSpeciesNo2 = 0;
    args->mSpeciesNo1 = args->mSpeciesNo2;
    args->mSpeciesNo3 = 0;
    args->mYakumonoId2 = 0;
    args->mYakumonoId1 = args->mYakumonoId2;
    args->mNumber2 = 0;
    args->mNumber1 = args->mNumber2;
    args->mText2 = NULL;
    args->mText1 = args->mText2;
    args->mNoZeroPad = TRUE;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void ResetModeMessageArgs(MessageArgs *args) {
    args->mSpeciesNo2 = 0;
    args->mSpeciesNo1 = args->mSpeciesNo2;
    args->mSpeciesNo3 = 0;
    args->mYakumonoId2 = 0;
    args->mYakumonoId1 = args->mYakumonoId2;
    args->mNumber2 = 0;
    args->mNumber1 = args->mNumber2;
    args->mText2 = NULL;
    args->mText1 = args->mText2;
    args->mNoZeroPad = TRUE;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

u16 *MessageArgs::CopyText(u16 *dest, u16 *source) {
    while (*source != 0) {
        *dest++ = *source++;
    }
    *dest = 0;
    return dest;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

u16 *MessageArgs::AppendText(u16 *dest, u16 *source) {
    while (*dest != 0) {
        dest++;
    }
    return CopyText(dest, source);
}

#pragma thumb on

s32 MessageArgs::GetMessageCodeLength(s32 code) {
    switch (code) {
        case MSG_CODE_BLINK:
            return 4;
        case MSG_CODE_SET_VARIABLE:
            return 3;
        case MSG_CODE_PAUSE:
        case MSG_CODE_CHAR_FRAMES:
        case 8:
        case 9:
        case MSG_CODE_SOUND:
        case MESSAGE_TAG_POKEMON_ARG:
        case MSG_CODE_SOUND_FF08:
        case 0xff09:
        case 0xff0a:
        case MSG_CODE_ICON:
        case MSG_CODE_STREAM_SOUND:
        case MSG_CODE_STYLE:
        case MESSAGE_TAG_MAP_NAME:
        case MESSAGE_TAG_SCENARIO_NAME:
        case MSG_CODE_SAVE_PEN:
        case MSG_CODE_RESTORE_PEN:
        case MSG_CODE_DICTIONARY_ENTRY:
            return 2;
        default:
            return 1;
    }
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

// Copies message text and fills in its tags; returns the end of the output.
u16 *ExpandMessageTags(MessageArgs *args, u16 *source, u16 *dest) {
    s32 inTag;
    u16 *start;
    char *numberText;
    u16 *part = (u16 *) AllocBlock(0x80);
    numberText = (char *) AllocBlock(12);
    start = dest;
    inTag = 0;
    char format[12];
    u16 code;
    PlayerRecord *entry;
    s32 i;
    for (; (code = *source) != 0; source++) {
        if (inTag == 0) {
            if (code == MESSAGE_TAG_BEGIN) {
                inTag = 1;
            } else {
                // Outside a tag, copy each code together with its arguments.
                s32 length = args->GetMessageCodeLength(code);
                for (i = 0; i < length; i++) {
                    *dest++ = *source++;
                }
                source--;
            }
        } else {
            *dest = 0;
            switch (*source) {
                case MESSAGE_TAG_END:
                    inTag = 0;
                    break;
                case MESSAGE_TAG_NAME:
                    entry = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0];
                    // The player's name may itself hold tags.
                    dest = ExpandMessageTags(args, entry->mName, dest);
                    break;
                case MESSAGE_TAG_POKEMON_1:
                    ReadMessageText(args, args->mSpeciesNo1 | TEXT_ID_POKEMON_NAME, part);
                    FixNameCase(part);
                    dest = args->AppendText(dest, part);
                    break;
                case MESSAGE_TAG_POKEMON_2:
                    ReadMessageText(args, args->mSpeciesNo2 | TEXT_ID_POKEMON_NAME, part);
                    FixNameCase(part);
                    dest = args->AppendText(dest, part);
                    break;
                case MESSAGE_TAG_POKEMON_ARG:
                    source++;
                    ReadMessageText(args, *source | TEXT_ID_POKEMON_NAME, part);
                    FixNameCase(part);
                    dest = args->AppendText(dest, part);
                    break;
                case MESSAGE_TAG_POKEMON_3:
                    ReadMessageText(args, args->mSpeciesNo3 | TEXT_ID_POKEMON_NAME, part);
                    FixNameCase(part);
                    dest = args->AppendText(dest, part);
                    break;
                case MESSAGE_TAG_YAKUMONO_1:
                    ReadMessageText(args, args->mYakumonoId1 | TEXT_ID_YAKUMONO_NAME, part);
                    dest = args->AppendText(dest, part);
                    break;
                case MESSAGE_TAG_YAKUMONO_2:
                    ReadMessageText(args, args->mYakumonoId2 | TEXT_ID_YAKUMONO_NAME, part);
                    dest = args->AppendText(dest, part);
                    break;
                case MESSAGE_TAG_NUMBER_1:
                    if (args->mNoZeroPad == 1) {
                        sprintf(numberText, "%d", args->mNumber1);
                    } else {
                        // Pad the number with zeros to the set digit count.
                        strcpy(format, "%01d");
                        format[2] = args->mDigitCount + 48;
                        sprintf(numberText, format, args->mNumber1);
                    }
                    CopyAsciiText(part, numberText);
                    dest = args->AppendText(dest, part);
                    break;
                case MESSAGE_TAG_NUMBER_2:
                    if (args->mNoZeroPad == 1) {
                        sprintf(numberText, "%d", args->mNumber2);
                    } else {
                        strcpy(format, "%01d");
                        format[2] = args->mDigitCount + 48;
                        sprintf(numberText, format, args->mNumber2);
                    }
                    CopyAsciiText(part, numberText);
                    dest = args->AppendText(dest, part);
                    break;
                case MESSAGE_TAG_MAP_NAME:
                    source++;
                    ReadMessageText(args, *source | TEXT_ID_MAP_NAME, part);
                    dest = args->AppendText(dest, part);
                    break;
                case MESSAGE_TAG_SCENARIO_NAME:
                    source++;
                    ReadMessageText(args, *source | TEXT_ID_SCENARIO_NAME, part);
                    dest = args->AppendText(dest, part);
                    break;
                case MESSAGE_TAG_TEXT_1:
                    if (args->mText1 != NULL) {
                        dest = args->AppendText(dest, args->mText1);
                    }
                    break;
                case MESSAGE_TAG_TEXT_2:
                    if (args->mText2 != NULL) {
                        dest = args->AppendText(dest, args->mText2);
                    }
                    break;
                case 0xff2c:
                    sprintf(numberText, "%d", GetVariable(gMissionState, 0x10007e));
                    CopyAsciiText(part, numberText);
                    dest = args->AppendText(dest, part);
                    break;
                case 0xff2d:
                    sprintf(numberText, "%d", GetVariable(gMissionState, 0x1000cf));
                    CopyAsciiText(part, numberText);
                    dest = args->AppendText(dest, part);
                    break;
                case 0xff2e:
                    sprintf(numberText, "%d", GetVariable(gMissionState, 0x1000cd));
                    CopyAsciiText(part, numberText);
                    dest = args->AppendText(dest, part);
                    break;
            }
        }
    }
    *dest = 0;
    args->mLength = (u32) ((u8 *) dest - (u8 *) start) >> 1;
    FreeBlock(numberText);
    FreeBlock(part);
    return dest;
}

// Ids with bank 1000 come from the mission's loaded messages, others from their text file; returns the size.
u32 ReadMessageText(MessageArgs *args, u32 textId, u16 *dest) {
    CompressibleFile file;
    TextFileBuffer buffer;
    u32 size = 0;
    s32 opened;
    TextFile *loaded;
    if ((textId >> 16) != 1000) {
        InitFile(&file);
        const char *path = GetTextFilePath(textId);
        buffer.mTableSize = 0;
        if (OpenCompressibleFile(&file, path) != FALSE) {
            ReadFileData(&file, &buffer.mTableSize, 4);
            ReadFileData(&file, buffer.mOffsets, buffer.mTableSize);
            opened = 1;
        } else {
            opened = 0;
        }
        if (opened != 0) {
            u32 index = textId & 0xffff;
            u32 offset = buffer.mOffsets[index];
            size = (buffer.mOffsets[index + 1] - offset) << 2;
            SeekFileFromStart(&file, buffer.mTableSize + (offset << 2) + 4);
            ReadFileData(&file, dest, size);
        }
        buffer.mTableSize = 0;
        if (IsFileOpen(&file) != FALSE) {
            FS_CloseFile(&file);
        }
    } else {
        u32 index = textId & 0xffff;
        u16 offset;
        u16 *offsets;
        loaded = (TextFile *) gMissionData->mMessages;
        offsets = loaded->mOffsets;
        offset = offsets[index];
        size = (offsets[index + 1] - offset) << 2;
        MIi_CpuCopy16((u8 *) loaded + (loaded->mTableSize + (offset << 2) + 4), dest, size + 2);
    }
    return size;
}

u16 *GetTextFileEntry(MessageTextMgr *mgr, TextFile *file, s32 index) {
    s32 tableSize = file->mTableSize;
    return (u16 *) ((u8 *) file + (tableSize + (file->mOffsets[index & 0xffff] << 2) + 4));
}

u32 LoadMessageText(MessageArgs *args, u32 textId, u16 *dest) {
    u16 raw[4098];
    u32 size;
    u16 *resolved;
    raw[0] = 0;
    size = ReadMessageText(args, textId, raw);
    resolved = (u16 *) AllocBlock((size + 16) * 2);
    ExpandMessageTags(args, args->ResolveMessageConditions(resolved, raw), raw);
    MIi_CpuCopy16(raw, dest, args->mLength * 2 + 2);
    FreeBlock(resolved);
    return size;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

// keeps the branches whose variable test holds
u16 *MessageArgs::ResolveMessageConditions(u16 *dest, u16 *source, ...) {
    u16 *start = dest;
    s32 compare = 1;
    s32 value;
    s32 code;
    u16 *codePos;
    while (*source != 0) {
        switch (*source) {
            case MESSAGE_IF_VARIABLE:
                codePos = source;
                source += 2;
                value = GetVariable(gMissionState, codePos[1] | VARIABLE_SCOPE_RECORD);
                break;
            case MESSAGE_IF_END:
                source++;
                break;
            default:
                if (TestMessageCondition(*source, 0, 0, 0) != FALSE) {
                    codePos = source;
                    source++;
                    code = *codePos;
                    source++;
                    if (TestMessageCondition(code, value, codePos[1], compare) != FALSE) {
                        if (TestMessageCondition(*source, 0, 0, 0) == FALSE) {
                            CopyMessageBranch(&dest, &source);
                        }
                    } else {
                        SkipMessageBranch(&source);
                    }
                } else {
                    code = GetMessageCodeLength(*source);
                    while (code-- != 0) {
                        *dest++ = *source++;
                    }
                }
                break;
        }
    }
    *dest = *source;
    return start;
}

#pragma thumb on

// compare 0 only asks whether the code is a condition
BOOL MessageArgs::TestMessageCondition(s32 code, s32 value, s32 operand, s32 compare) {
    BOOL result = TRUE;
    switch (code) {
        case 0:
        case MESSAGE_IF_END:
        case MESSAGE_IF_VARIABLE:
            if (compare != 0) {
                result = FALSE;
            }
            break;
        case MESSAGE_IF_EQUAL:
            if (compare != 0 && value != operand) {
                result = FALSE;
            }
            break;
        case MESSAGE_IF_LESS:
            if (compare != 0 && value >= operand) {
                result = FALSE;
            }
            break;
        case MESSAGE_IF_LESS_OR_EQUAL:
            if (compare != 0 && value > operand) {
                result = FALSE;
            }
            break;
        case MESSAGE_IF_GREATER:
            if (compare != 0 && value <= operand) {
                result = FALSE;
            }
            break;
        case MESSAGE_IF_GREATER_OR_EQUAL:
            if (compare != 0 && value < operand) {
                result = FALSE;
            }
            break;
        case MESSAGE_IF_NOT_EQUAL:
            if (compare != 0 && value == operand) {
                result = FALSE;
            }
            break;
        default:
            result = FALSE;
            break;
    }
    return result;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void MessageArgs::CopyMessageBranch(u16 **dest, u16 **source) {
    s32 zero = 0;
    while (!TestMessageCondition(**source, zero, zero, zero)) {
        s32 i;
        s32 length;
        length = GetMessageCodeLength(**source);
        for (i = zero; i < length; i++) {
            **dest = **source;
            *dest += 1;
            *source += 1;
        }
    }
}

// Passes the branch's condition codes, then skips text up to the next condition code.
void MessageArgs::SkipMessageBranch(u16 **source) {
    s32 done = 0;
    s32 zero = done;
    while (done == 0) {
        if (TestMessageCondition(**source, zero, zero, zero)) {
            u16 code = **source;
            switch (code) {
                case MESSAGE_IF_VARIABLE:
                    *source += 4;
                    break;
                case MSG_CODE_END:
                case MESSAGE_IF_END:
                    done = 1;
                    break;
                default:
                    *source += 2;
                    break;
            }
        } else {
            done = 1;
        }
    }
    done = 0;
    while (!TestMessageCondition(**source, done, done, done)) {
        *source += 1;
    }
}

#pragma thumb on

MessageTextMgr::MessageTextMgr() {
    ResetMessageArgs(this);
    if (gMessageTextMgr == NULL) {
        gMessageTextMgr = this;
    }
    mTextBuffer = (u16 *) AllocBlock(0x800);
}

MessageTextMgr::~MessageTextMgr() {
    if (gMessageTextMgr == this) {
        gMessageTextMgr = NULL;
    }
    FreeBlock(mTextBuffer);
}

u16 *GetPokemonName(MessageTextMgr *mgr, u32 speciesNo, u8 variant) {
    u32 variants[4] = {
        0x01f700d5,
        0x01f700d6,
        0x01f700d7,
        0x01f700d8,
    };
    if (speciesNo == SPECIES_NO_DEOXYS_N) {
        speciesNo = variants[variant];
    }
    ReadMessageText(mgr, speciesNo | TEXT_ID_POKEMON_NAME, mgr->mTextBuffer);
    return mgr->mTextBuffer;
}

// bunrui: the category text of a pokemon
u16 *GetPokemonBunrui(MessageTextMgr *mgr, u32 speciesNo, u8 variant) {
    u32 variants[4] = {
        0x01f800d5,
        0x01f800d6,
        0x01f800d7,
        0x01f800d8,
    };
    if (speciesNo == SPECIES_NO_DEOXYS_N) {
        speciesNo = variants[variant];
    }
    ReadMessageText(mgr, speciesNo | TEXT_ID_POKEMON_BUNRUI, mgr->mTextBuffer);
    return mgr->mTextBuffer;
}

u16 *GetKindText(MessageTextMgr *mgr, s32 kind, u32 index) {
    if (gTextKindTable[kind].mHasTags == FALSE) {
        ReadMessageText(mgr, index | (gTextKindTable[kind].mFileId << gTextKindTable[kind].mShift), mgr->mTextBuffer);
    } else {
        LoadMessageText(mgr, index | (gTextKindTable[kind].mFileId << gTextKindTable[kind].mShift), mgr->mTextBuffer);
    }
    return mgr->mTextBuffer;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void CopyMessageArgs(MessageArgs *source, MessageArgs *dest) {
    dest->mSpeciesNo1 = source->mSpeciesNo1;
    dest->mSpeciesNo2 = source->mSpeciesNo2;
    dest->mSpeciesNo3 = source->mSpeciesNo3;
    dest->mYakumonoId1 = source->mYakumonoId1;
    dest->mYakumonoId2 = source->mYakumonoId2;
    dest->mNumber1 = source->mNumber1;
    dest->mNumber2 = source->mNumber2;
    dest->mText1 = source->mText1;
    dest->mText2 = source->mText2;
}

#pragma thumb off
#pragma thumb on
