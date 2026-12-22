#pragma once

#include "types.h"
#include "file_archive_access_2.h"
#include "linked_list_ops.h"

typedef struct LoadCommand {
    /* 00 */ u8 mLink[8];
    /* 08 */ struct NNSSndStrmPlayer *mPlayer;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ void *mUnk_14[6];
    /* 2c */ s32 mUnk_2c;
} LoadCommand;

#ifdef __cplusplus
extern "C" {
#endif

void FreeCommandBuffer(LoadCommand *command);

#ifdef __cplusplus
}
#endif

#include "sound_archive_load.h"
#include "sound_fader.h"
#include "code_020bd43c.h"

typedef struct Unk020c07bcB {
    /* 00 */ s16 mUnk_00;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 mUnk_03;
} Unk020c07bcB;

// A stream player: its stream, file, fader and the active, play, start and fade out flags.
typedef struct NNSSndStrmPlayer {
    /* 00 */ NNSSndStrm mStream;
    /* 5c */ FSFile mFile;
    /* a4 */ u8 mUnk_a4[0x18];
    /* bc */ u8 mUnk_bc;
    /* bd */ u8 mUnk_bd;
    /* be */ u8 mUnk_be;
    /* bf */ u8 mUnk_bf;
    /* c0 */ u16 mUnk_c0;
    /* c2 */ u16 mUnk_c2;
    /* c4 */ u32 mUnk_c4;
    /* c8 */ u8 mUnk_c8[4];
    /* cc */ u32 mUnk_cc;
    /* d0 */ u32 mUnk_d0;
    /* d4 */ u32 mUnk_d4;
    /* d8 */ u32 mUnk_d8;
    /* dc */ u32 mUnk_dc;
    /* e0 */ u32 mUnk_e0;
    /* e4 */ NNSSndFader mFader;
    /* f4 */ Unk020c07bcB mUnk_f4[4];
    /* 104 */ u8 mUnk_104[8];
    /* 10c */ s32 mActiveFlag : 1;
    /* 10c */ s32 mPlayFlag : 1;
    /* 10c */ s32 mStartFlag : 1;
    /* 10c */ s32 mFadeOutFlag : 1;
    /* 10c */ s32 mUnk_10c_4 : 1;
    /* 10c */ s32 mUnk_10c_5 : 1;
    /* 10c */ s32 mUnk_10c_6 : 1;
    /* 10c */ s32 mUnk_10c_7 : 25;
    /* 110 */ s32 mFinishCounter;
    /* 114 */ s32 mPrepareFlag;
    /* 118 */ s32 mCommandCount;
    /* 11c */ s32 mAllocChannelCount;
    /* 120 */ u8 mUnk_120;
    /* 121 */ u8 mUnk_121;
    /* 122 */ u8 mUnk_122[6];
    /* 128 */ void *mUnk_128;
    /* 12c */ u32 mUnk_12c;
    /* 130 */ void (*mUnk_130)(s32 a, s32 b, void *c[], s32 d, s32 e, s32 f);
    /* 134 */ s32 mUnk_134;
    /* 138 */ BOOL (*mUnk_138)(s32 a, u32 *b, u32 *c, void *d);
    /* 13c */ void *mUnk_13c;
    /* 140 */ s32 mUnk_140;
    /* 144 */ s32 mUnk_144;
    /* 148 */ struct NNSSndStrmPlayer **mHandle;
    /* 14c */ s32 mPrio;
    /* 150 */ s32 mInitVolume;
    /* 154 */ s32 mVolume;
    /* 158 */ u32 mUnk_158;
    /* 15c */ BOOL (*mUnk_15c)(struct NNSSndStrmPlayer *a, u32 b);
    /* 160 */ u32 (*mUnk_160)(struct NNSSndStrmPlayer *a);
    /* 164 */ u32 (*mUnk_164)(struct NNSSndStrmPlayer *a, void *b, u32 c, u32 d);
    /* 168 */ void (*mUnk_168)(struct NNSSndStrmPlayer *a);
} NNSSndStrmPlayer;

#ifdef __cplusplus
extern "C" {
#endif

void RemoveCommandByPlayer(NNSFndList *commandList, NNSSndStrmPlayer *player);

#ifdef __cplusplus
}
#endif

extern u8 *data_020f5ab4;
extern OSMutex data_020f5ac4;

typedef enum Unk020bfaf0A {
    Unk020bfaf0A_0,
    Unk020bfaf0A_1,
} Unk020bfaf0A;

#ifdef __cplusplus
extern "C" {
#endif

void func_020bfaf0(LoadCommand *a);

#ifdef __cplusplus
}
#endif

#include "code_020bf8c4.h"

#ifdef __cplusplus
extern "C" {
#endif

void func_020c0380(NNSSndStrmPlayer *a);
void func_020c04e4(s32 a, s32 b, void **c, s32 d, s32 g1, NNSSndStrmPlayer *e);
void func_020c0638(s32 a, s32 b, NNSSndStrmPlayer *c);

#ifdef __cplusplus
}
#endif
extern Unk020f5ab0 *data_020f5ab0;

#ifdef __cplusplus
extern "C" {
#endif

LoadCommand *func_020c0768(NNSFndList *list);
LoadCommand *func_020c071c(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void func_020c0830(Unk020f5ab0 *a, u32 b);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void func_020c08a8(NNSSndStrmPlayer *a);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

BOOL func_020c08f0(NNSSndStrmPlayer *a, s32 b, u8 *c);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void func_020c0930(NNSSndStrmPlayer *player);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void func_020c09a4(NNSSndStrmPlayer *a);
void func_020c0a48(NNSSndStrmPlayer *a, s32 b);

#ifdef __cplusplus
}
#endif

typedef struct Unk020c0aac {
    /* 0 */ u32 mUnk_00;
    /* 4 */ u8 mUnk_04;
    /* 5 */ u8 mUnk_05;
    /* 6 */ u8 mUnk_06;
    /* 7 */ u8 mUnk_07;
} Unk020c0aac;

#ifdef __cplusplus
extern "C" {
#endif

BOOL func_020c0aac(NNSSndStrmPlayer **a, Unk020c0aac *b, s32 c, s32 d, s32 e, u32 f,
                   void (*g)(s32 a, s32 b, void *c[], s32 d, s32 e, s32 f), s32 h,
                   BOOL (*i)(s32 a, u32 *b, u32 *c, void *d), void *j);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void func_020c0d4c(NNSSndStrmPlayer *a);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

NNSSndStrmPlayer *func_020c0d88(NNSSndStrmPlayer **a, s32 b, s32 c);
void func_020c0e30(void);
s32 func_020c0f48(NNSSndStrmPlayer **a);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void func_020c0f94(NNSSndStrmPlayer **a);
void func_020c0fac(NNSSndStrmPlayer **a);
void func_020c0fb8(NNSSndStrmPlayer **a, s32 b, s32 c);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

BOOL func_020c104c(NNSSndStrmPlayer **a, s32 b, s32 c, s32 d, s32 e);
void func_020c1004(s32 a);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void func_020c1090(NNSSndStrmPlayer **a);

#ifdef __cplusplus
}
#endif

#include "code_020be510.h"

extern NNSFndList sFreeCommandList;
extern Unk020f5ab0 data_020f5e60;
extern NNSSndStrmPlayer data_020f6318[4];

#ifdef __cplusplus
extern "C" {
#endif

void func_020c1204(s32 a, NNSSndHeap *b);
BOOL func_020c1128(NNSSndHeap *a);
BOOL func_020c10a8(NNSSndStrmPlayer **a, s32 b, s32 c, s32 d, s32 e);

#ifdef __cplusplus
}
#endif
