#include "main/code_02005214.h"
#include "main/code_02005290.h"

// Anim index for a heading under the direction mode given.
s32 GetDirectionAnimIndex(u32 prevIndex, s32 heading, u32 directionMode) {
    s32 index = 0;
    switch (directionMode) {
        case 1:
            index = GetEightWayAnimIndex(heading);
            break;
        case 2:
            index = GetSixWayAnimIndex(heading);
            break;
        case 3:
            index = GetFourWayAnimIndex(heading);
            break;
        case 4:
            index = GetFourWayAnimIndexFromPrev(prevIndex, heading);
            break;
        case 5:
            if (heading == 0 || heading == 0x3244 || heading == -0x3244) {
                if (prevIndex == 1) {
                    index = 1;
                } else {
                    index = 0;
                }
            } else if (heading <= 0) {
                index = 1;
            }
            break;
        case 6:
            break;
    }
    return index;
}
