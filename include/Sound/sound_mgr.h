#pragma once

#include "types.h"
#include "sound_archive_open_and_lookup.h"

// Sound groups
#define GROUP_BGMOFF 1
#define GROUP_SYSTEM 2
#define GROUP_COMMON 3
#define GROUP_TITLE 4
#define GROUP_FIELD_BGM 5
#define GROUP_FIELD_FGM 6
#define GROUP_CAPTURE_BGM 9
#define GROUP_CAPTURE_FGM 10
#define GROUP_RANGER_TEST 14
#define GROUP_COLOSSEUM 29
#define GROUP_HARBOR 32
#define GROUP_CHARACTER 40
#define GROUP_TITLE_ARRANGE10 41
#define GROUP_CAP_BRIDGE 44
#define GROUP_MISSION_START 47
#define GROUP_MISSION_CLEAR 48
#define GROUP_JINGLE 49
#define GROUP_INTRODUCTION 51
#define GROUP_LEVELUP_FANFARE 52
#define GROUP_POWERUP_FANFARE 56
#define GROUP_STAFFROLL 68
#define GROUP_COMMU 70

// Music
#define SEQ_BGMOFF 0
#define SEQ_FANFARE01 1
#define SEQ_CAPTURE01 3
#define SEQ_ENCOUNT02 9
#define SEQ_RANGER_TEST 13
#define SEQ_COLOSSEUM 26
#define SEQ_CHARACTER 36
#define SEQ_EGG 40
#define SEQ_CAP_BRIDGE 44
#define SEQ_MISSION_START 47
#define SEQ_MISSION_CLEAR 48
#define SEQ_INTRODUCTION 50
#define SEQ_LEVELUP_FANFARE 51
#define SEQ_POWERUP_FANFARE 61
#define SEQ_STAFFROLL 73
#define SEQ_SAVE_BRIDGE 79

// Sound effects
#define SE_LINE_WRITE 1
#define SE_LINE_STOP 3
#define SE_LINE_SUCCESS 5
#define SE_DAMAGE01 6
#define SE_CANCEL01 9
#define SE_PLAYER_FOOT 11
#define SE_TIMEUP 13
#define SE_DRUMROLL_ACCENT 16
#define SE_POKE_FOOT02 17
#define SE_RESULT_STAR 18
#define SE_FLYINGBALL 19
#define SE_FLYINGBALL_HEAVY 20
#define SE_FLYINGBALL_LIGHT 21
#define SE_COUNTDOWN_B 22
#define SE_PLAYER_FOOT_C 24
#define SE_PLAYER_FOOT_E 26
#define SE_COUNTDOWN_C 28
#define SE_OPEN_A 29
#define SE_CLOSE_A 30
#define SE_OPEN_B 31
#define SE_CLOSE_B 32
#define SE_ENTER_A 33
#define SE_ENTER_B 34
#define SE_ENTER_D 35
#define SE_TAP_A 36
#define SE_TAPCANCEL 37
#define SE_PEN_TEST_B 45
#define SE_FALL 46
#define SE_JUMP 47
#define SE_KAKOMI01 48
#define SE_KAKOMI06 53
#define SE_CAP_SUCCESS 54
#define SE_HEAL02 56
#define SE_HEAL03 57
#define SE_ICON_HEAL 58
#define SE_RUNAWAY 59
#define SE_CAP_MISS 60
#define SE_DAMAGE05 61
#define SE_DAMAGE06 62
#define SE_HAKU02 63
#define SE_GLASS04 64
#define SE_EAT03 65
#define SE_KAIDAN 68
#define SE_ELEVATOR 69
#define SE_SUBMARINE 71
#define SE_SONAR 72
#define SE_DOOR02 73
#define SE_DOOR01 74
#define SE_FLAP 78
#define SE_OP_EFFECT 79
#define SE_TITLE_SE01 80
#define SE_DOHDOH_STEP 81
#define SE_ROCK_PEN02 84
#define SE_LINECUT02 88
#define SE_ALEART01 89
#define SE_ALEART02 90
#define SE_POKE_DIVE 93
#define SE_POKE_BUSH 94
#define SE_DAMAGE_HIGH 96
#define SE_SKATE 97
#define SE_EVILL_PEN02 98
#define SE_SLIPTURN 99
#define SE_STAMP 107
#define SE_TITLE_STAR 108
#define SE_GRAP_PEN02 109
#define SE_CON_SEARCH 133
#define SE_CON_FIND 134
#define SE_CON_DOWNLOAD 135
#define SE_CON_COMPLETE 136
#define SE_ARN_TIMEUP 137
#define SE_ARN_COUNT 138
#define SE_ARN_START 139
#define SE_FLD_WARP_ON 144
#define SE_FLD_WARP_OFF 145
#define SE_EGG 146
#define SE_CAP_POKE_FOOT02 147

// Sound effects of the waza sound archive (waza.sad)
#define SE_WAZA_WARP 18
#define SE_WAZA_VOICE 24
#define SE_WAZA_HEAL 26
#define SE_WAZA_POUDER 27
#define SE_WAZA_EARTHSHAKE 43
#define SE_WAZA_FLASH 46
#define SE_WAZA_POISON_PEN01 47
#define SE_WAZA_FIRE_PEN02 63
#define SE_WAZA_FREEZE_PEN03 73
#define SE_WAZA_ESP_PEN02 75
#define SE_WAZA_EVILL_PEN01 76
#define SE_WAZA_FLYING_PEN02 79
#define SE_WAZA_EVIL_PEN03 81
#define SE_WAZA_WARP_ON 83
#define SE_WAZA_WARP_OFF 84
#define SE_WAZA_PHANTOM 85
#define SE_WAZA_KIDNAPS 86
#define SE_WAZA_GST_WARP_ON 87
#define SE_WAZA_GST_WARP_OFF 88
#define SE_WAZA_TACKLE_CHARGE 90
#define SE_WAZA_POP01 92

// Streams
#define STRM_TITLE 226
#define STRM_TITLE10 227

// A sound of the waza archive with its kind bit; only the low byte picks the sound.
#define SOUND_WAZA_ID(se) (0x2000 | (se))

// A piece of music with its group, as the mode functions take it.
#define SOUND_SEQ_ID(group, seq) (((group) << 16) | 0x1000 | (seq))

struct SoundMgr;

void StopAllSoundSeqs(SoundMgr *sound, u32 fadeSteps, ...);
BOOL IsSoundSeqPlaying(SoundMgr *sound);
u32 StopSoundSeq(SoundMgr *sound, u32 fadeFrames, ...);
BOOL StartSoundSeq(SoundMgr *sound, s32 seqNo, s32 fadeFrames, ...);
void UpdateSound();
void LoadSoundHeapState(SoundMgr *sound, s32 level);
s32 SaveSoundHeapState(SoundMgr *sound);
BOOL LoadSoundGroup(SoundMgr *sound, s32 groupNo, ...);
void ReloadSoundArchive(SoundMgr *sound);
BOOL LoadSoundArchive(SoundMgr *sound, const u8 *path, ...);

typedef struct SoundMgr {
    SoundMgr(void *heapStart, u32 heapSize, ...);
    ~SoundMgr();

    /* 00 */ NNSSndArc mSoundArchive;
    /* 8c */ NNSSndHeap *mSoundHeap;
    /* 90 */ s32 mSeqHandleIndex;
    /* 94 */ NNSSndSeqPlayer *mSeqHandles[2];
    /* 9c */ void *mSoundHeapStart;
    /* a0 */ u32 mSoundHeapSize;
    /* a4 */ s32 mSeqVolume;
} SoundMgr;

extern SoundMgr *gSound;
