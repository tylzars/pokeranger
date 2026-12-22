#include "main/code_02020388.h"
#include "main/code_0201f8d4.h"

#pragma thumb on

// A duration of -1 takes the default of the screen's current fade mode. State 1 fades the screen in, 2 fades it out.
void func_02020388(s32 fade, s32 screen, s32 state, s32 frames, s32 delay) {
    if (frames == -1) {
        frames = data_020dd300[data_020f194c[screen].mUnk_00];
    }
    screen = screen * 24;
    *(s32 *) ((u8 *) &data_020f1950 + screen) = state;
    *(s32 *) ((u8 *) &data_020f1954 + screen) = *(s32 *) ((u8 *) &data_020f1958 + screen);
    *(s16 *) ((u8 *) &data_020f195c + screen) = 0;
    *(s16 *) ((u8 *) &data_020f195e + screen) = frames;
    *(s16 *) ((u8 *) &data_020f1960 + screen) += delay;
    if (frames == 0 && delay == 0) {
        ((void (*)(s32)) func_0202004c)(fade);
    }
}
