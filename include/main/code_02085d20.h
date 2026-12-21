#pragma once

#include "types.h"
#include "main/code_02086e50.h"

struct Unk020f4754;
struct Unk020f4fbc;
class MessageWindow;

extern void *data_020e9e34[];
extern void *data_020e9eb4[];
extern void *data_020e9f34[];
extern s32 data_020eac10[];
extern u8 data_020eb4dc[];
extern u8 data_020eb4f4[];
extern u8 data_020eb50c[];
extern u8 data_020eb520[];
extern u8 data_020eb53c[];

typedef struct Unk020eab90 {
    /* 00 */ u8 pad_00[0x58];
    /* 58 */ void *mUnk_58;
    /* 5c */ u8 pad_5c[0x14];
    /* 70 */ s32 mUnk_70;
} Unk020eab90;

extern Unk020eab90 data_020eab90;
extern Unk020f4754 *data_020f4754;
extern Unk020f4fbc *data_020f4fbc;

class MenuMission : public MenuMissionQuestBase {
public:
    MenuMission(s32 *a);
    virtual ~MenuMission();
    virtual s32 func_v6();
    virtual s32 func_v26();
    virtual void func_v27(s32 a);
    virtual s32 func_v28();

    /* 54f5 */ u8 pad_54f5[0x3];
    /* 54f8 */ MessageWindow *mUnk_54f8;
    /* 54fc */ u8 mUnk_54fc;
};
