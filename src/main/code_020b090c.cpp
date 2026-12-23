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
#include "main/code_020071b0.h"
#include "main/code_020058f0.h"
#include "main/code_020567c4.h"
#include "main/code_02045bc0.h"
#include "main/code_020053c8.h"
#include "main/code_02004058.h"
#include "main/code_0200405c.h"
#include "main/code_02004768.h"
#include "main/code_02020478.h"
#include "main/code_020148d4.h"
#include "main/code_0206fd84.h"
#include "main/code_020b132c.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_0201a654.h"
#include "main/code_020b090c.h"
#include "main/code_02097f4c.h"
#include "main/code_02003e88.h"

#pragma thumb on

static inline BOOL IsReaderFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static MessageTextReader *gMessageTextReader;

MessageTextReader::MessageTextReader(s32 bufferSize) {
    gMessageTextReader = this;
    mUnk_058 = mUnk_05c = mUnk_060 = 0;
    mUnk_064 = mUnk_068 = 0;
    mUnk_06c = mUnk_070 = 0;
    mUnk_044 = -1;
    mTextBuffer = (u8 *) AllocBlock(bufferSize);
}

MessageTextReader::~MessageTextReader() {
    gMessageTextReader = NULL;
    FreeBlock(mTextBuffer);
}

static char gReaderMessageFreenpcnorthDatName[] = "mission/message_freenpcnorth.dat";
static char gReaderMessageFreenpcsouthDatName[] = "mission/message_freenpcsouth.dat";
static char gReaderMessageFreenpccityDatName[] = "mission/message_freenpccity.dat";
static char gReaderMessageFreenpcwestDatName[] = "mission/message_freenpcwest.dat";
static char gReaderMessageMissionex1aDatName[] = "mission/message_missionex1a.dat";
static char gReaderMessageMissionex1bDatName[] = "mission/message_missionex1b.dat";
static char gReaderMessageDictionaryDatName[] = "mission/message_dictionary.dat";
static char gReaderMessageMcharapperDatName[] = "mission/message_mcharapper.dat";
static char gReaderMessageMission100DatName[] = "mission/message_mission100.dat";
static char gReaderMessageRangertestDatName[] = "mission/message_rangertest.dat";
static char gReaderMessageNameselectDatName[] = "mission/message_nameselect.dat";
static char gReaderMessagePowerlineDatName[] = "mission/message_powerline.dat";
static char gReaderMessageShoptrialDatName[] = "mission/message_shoptrial.dat";
static char gReaderMessageM004m005DatName[] = "mission/message_m004m005.dat";
static char gReaderMessageM006m007DatName[] = "mission/message_m006m007.dat";
static char gReaderMessageWslot384DatName[] = "mission/message_wslot384.dat";
static char gReaderMessagePokewazaDatName[] = "mission/message_pokewaza.dat";
static char gReaderMessageYakumonoDatName[] = "mission/message_yakumono.dat";
static char gReaderMessageM009m010DatName[] = "mission/message_m009m010.dat";
static char gReaderMessageM003m004DatName[] = "mission/message_m003m004.dat";
static char gReaderMessageM010m011DatName[] = "mission/message_m010m011.dat";
static char gReaderMessageMcfisherDatName[] = "mission/message_mcfisher.dat";
static char gReaderMessageM012m013DatName[] = "mission/message_m012m013.dat";
static char gReaderMessageM013m014DatName[] = "mission/message_m013m014.dat";
static char gReaderMessageM014m016DatName[] = "mission/message_m014m016.dat";
static char gReaderMessageM016m018DatName[] = "mission/message_m016m018.dat";
static char gReaderMessageM011m012DatName[] = "mission/message_m011m012.dat";
static char gReaderMessageM018m020DatName[] = "mission/message_m018m020.dat";
static char gReaderMessageM008mex1DatName[] = "mission/message_m008mex1.dat";
static char gReaderMessageM008m009DatName[] = "mission/message_m008m009.dat";
static char gReaderMessageM007m008DatName[] = "mission/message_m007m008.dat";
static char gReaderMessageMex1m009DatName[] = "mission/message_mex1m009.dat";
static char gReaderMessageM005m006DatName[] = "mission/message_m005m006.dat";
static char gReaderMessageWslot151DatName[] = "mission/message_wslot151.dat";
static char gReaderMessageWslot382DatName[] = "mission/message_wslot382.dat";
static char gReaderMessageTutorialDatName[] = "mission/message_tutorial.dat";
static char gReaderMessageWslot383DatName[] = "mission/message_wslot383.dat";
static char gReaderMessageM000m001DatName[] = "mission/message_m000m001.dat";
static char gReaderMessageM001m002DatName[] = "mission/message_m001m002.dat";
static char gReaderMessageM002m003DatName[] = "mission/message_m002m003.dat";
static char gReaderMessageContestDatName[] = "mission/message_contest.dat";
static char gReaderMessageOpeningDatName[] = "mission/message_opening.dat";
static char gReaderMessageBrowserDatName[] = "mission/message_browser.dat";
static char gReaderMessageMcarenaDatName[] = "mission/message_mcarena.dat";
static char gReaderMessageOperateDatName[] = "mission/message_operate.dat";
static char gReaderMessageEndingDatName[] = "mission/message_ending.dat";
static char gReaderMessageSystemDatName[] = "mission/message_system.dat";
static char gReaderMessageRecordDatName[] = "mission/message_record.dat";
static char gReaderMessageArenaDatName[] = "mission/message_arena.dat";
static char gReaderMessageTitleDatName[] = "mission/message_title.dat";
static char gReaderMessageAstroDatName[] = "mission/message_astro.dat";
static char gReaderMessageDebugDatName[] = "mission/message_debug.dat";
static char gReaderMessageFieldDatName[] = "mission/message_field.dat";
static char gReaderMessageCommuDatName[] = "mission/message_commu.dat";
static char gReaderMessageMenuDatName[] = "mission/message_menu.dat";
static char gReaderPokemonBunruiDatName[] = "text/pokemon_bunrui.dat";
static char gReaderMessageTapDatName[] = "mission/message_tap.dat";
static char gReaderTrialTypenameDatName[] = "text/trial_typename.dat";
static char gReaderTrialRanknameDatName[] = "text/trial_rankname.dat";
static char gReaderScenarioNameDatName[] = "text/scenario_name.dat";
static char gReaderYakumonoNameDatName[] = "text/yakumono_name.dat";
static char gReaderMessageRbDatName[] = "mission/message_rb.dat";
static char gReaderScenarioTextDatName[] = "text/scenario_text.dat";
static char gReaderYakumonoTextDatName[] = "text/yakumono_text.dat";
static char gReaderPokemonNameDatName[] = "text/pokemon_name.dat";
static char gReaderTrialTextDatName[] = "text/trial_text.dat";
static char gReaderTrialNameDatName[] = "text/trial_name.dat";
static char gReaderItemNameDatName[] = "text/item_name.dat";
static char gReaderItemTextDatName[] = "text/item_text.dat";
static char gReaderMapNameDatName[] = "text/map_name.dat";
static char gReaderMapTextDatName[] = "text/map_text.dat";
static char gReaderNpcNameDatName[] = "text/npc_name.dat";

static const TextFileRow gReaderTextFileTable[] = {
    {500, gReaderNpcNameDatName},
    {501, gReaderYakumonoNameDatName},
    {502, gReaderScenarioNameDatName},
    {503, gReaderPokemonNameDatName},
    {504, gReaderPokemonBunruiDatName},
    {505, gReaderMapNameDatName},
    {506, gReaderItemNameDatName},
    {507, gReaderTrialNameDatName},
    {508, gReaderTrialRanknameDatName},
    {509, gReaderTrialTypenameDatName},
    {22, gReaderMessageMissionex1aDatName},
    {23, gReaderMessageMissionex1bDatName},
    {50, gReaderMessageM000m001DatName},
    {51, gReaderMessageM001m002DatName},
    {52, gReaderMessageM002m003DatName},
    {53, gReaderMessageM003m004DatName},
    {54, gReaderMessageM004m005DatName},
    {55, gReaderMessageM005m006DatName},
    {56, gReaderMessageM006m007DatName},
    {57, gReaderMessageM007m008DatName},
    {58, gReaderMessageM008m009DatName},
    {59, gReaderMessageM009m010DatName},
    {60, gReaderMessageM010m011DatName},
    {61, gReaderMessageM011m012DatName},
    {62, gReaderMessageM012m013DatName},
    {63, gReaderMessageM013m014DatName},
    {64, gReaderMessageM014m016DatName},
    {65, gReaderMessageM016m018DatName},
    {66, gReaderMessageM018m020DatName},
    {67, gReaderMessageM008mex1DatName},
    {68, gReaderMessageMex1m009DatName},
    {100, gReaderMessageMission100DatName},
    {200, gReaderMessageRangertestDatName},
    {201, gReaderMessageArenaDatName},
    {202, gReaderMessageArenaDatName},
    {203, gReaderMessageOperateDatName},
    {204, gReaderMessageContestDatName},
    {205, gReaderMessageAstroDatName},
    {998, gReaderMessageDebugDatName},
    {206, gReaderMessageNameselectDatName},
    {207, gReaderMessageTutorialDatName},
    {208, gReaderMessageOpeningDatName},
    {224, gReaderMessageEndingDatName},
    {209, gReaderMessageRbDatName},
    {210, gReaderMessageTapDatName},
    {211, gReaderMessageTitleDatName},
    {212, gReaderMessageMenuDatName},
    {213, gReaderMessageCommuDatName},
    {214, gReaderMessagePowerlineDatName},
    {215, gReaderMessagePokewazaDatName},
    {216, gReaderMessageDictionaryDatName},
    {217, gReaderMessageMcfisherDatName},
    {218, gReaderMessageMcarenaDatName},
    {217, gReaderMessageMcfisherDatName},
    {219, gReaderMessageMcharapperDatName},
    {220, gReaderMessageFreenpccityDatName},
    {221, gReaderMessageFreenpcnorthDatName},
    {222, gReaderMessageFreenpcsouthDatName},
    {223, gReaderMessageFreenpcwestDatName},
    {225, gReaderMessageWslot151DatName},
    {226, gReaderMessageWslot382DatName},
    {227, gReaderMessageWslot383DatName},
    {228, gReaderMessageWslot384DatName},
    {232, gReaderMessageShoptrialDatName},
    {231, gReaderMessageBrowserDatName},
    {300, gReaderMessageFieldDatName},
    {301, gReaderMessageYakumonoDatName},
    {302, gReaderMessageSystemDatName},
    {303, gReaderMessageRecordDatName},
    {400, gReaderYakumonoTextDatName},
    {401, gReaderScenarioTextDatName},
    {403, gReaderMapTextDatName},
    {404, gReaderItemTextDatName},
    {405, gReaderTrialTextDatName},
    {0, ""},
};

// Reads one message of a text file into the buffer of the reader and returns the buffer
u8 *ReadBufferedMessageText(MessageTextReader *reader, s32 textId, s32 fileId) {
    MissionData *missionData;
    char path[64];
    CompressibleFile file;
    TextFileBuffer header;
    u8 *text;
    s32 scenarioIndex;
    s32 indexOrSize;
    s32 isOpened;
    if (fileId == -1) {
        fileId = textId >> 16;
        if (fileId == 0) {
            MissionData *const gameMissionData = gMissionData;
            missionData = gameMissionData;
            fileId = missionData->mMissionId;
            if (fileId >= 0x1000) {
                scenarioIndex = fileId - 0x1000;
                if (scenarioIndex < 0) {
                    scenarioIndex = 0;
                }
                fileId = missionData->mScenarioList[scenarioIndex].mMapMissionId;
            }
        }
    }
    __clear(path, 0x40);
    if (fileId >= 1 && fileId <= 20) {
        sprintf(path, "mission/message_mission%03d.dat", fileId);
    } else if (fileId >= 0x385 && fileId < 0x3d3) {
        sprintf(path, "mission/message_quest%03d.dat", fileId - 0x384);
    } else {
        for (indexOrSize = 0; gReaderTextFileTable[indexOrSize].mFileId != 0; indexOrSize++) {
            if (fileId == gReaderTextFileTable[indexOrSize].mFileId) {
                func_020d59ac(path, gReaderTextFileTable[indexOrSize].mPath);
                break;
            }
        }
    }
    reader->mTextBuffer[1] = 0;
    reader->mTextBuffer[0] = reader->mTextBuffer[1];
    InitFile(&file);
    header.mTableSize = 0;
    if (OpenCompressibleFile(&file, path) != 0) {
        ReadFileData(&file, &header.mTableSize, 4);
        ReadFileData(&file, header.mOffsets, header.mTableSize);
        isOpened = 1;
    } else {
        isOpened = 0;
    }
    if (isOpened != 0) {
        text = reader->mTextBuffer;
        textId &= 0xffff;
        indexOrSize = (header.mOffsets[textId + 1] - header.mOffsets[textId]) << 2;
        SeekFileFromStart(&file, header.mTableSize + (header.mOffsets[textId] << 2) + 4);
        ReadFileData(&file, text, indexOrSize);
    }
    text = reader->mTextBuffer;
    header.mTableSize = 0;
    if (IsReaderFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
    return text;
}
