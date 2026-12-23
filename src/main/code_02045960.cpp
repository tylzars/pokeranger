#include "main/code_02045960.h"

s32 GetSegmentAnimSet(s32 kind) {
    switch (kind) {
        case 0:
            return 0;
        case 5:
            return 1;
    }
    return 0;
}
