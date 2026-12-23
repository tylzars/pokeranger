#include "main/code_02029c5c.h"

#pragma thumb off

// The sprite attribute shape and size bits for a part's width and height codes.
u32 GetObjSizeBits(u32 firstCode, u32 secondCode) {
    switch (firstCode) {
        case 0:
            switch (secondCode) {
                case 0:
                    return 0;
                case 1:
                    return 0x8000;
                case 2:
                    return 0x40008000;
            }
            break;
        case 1:
            switch (secondCode) {
                case 0:
                    return 0x4000;
                case 1:
                    return 0x40000000;
                case 2:
                    return 0x80008000;
            }
            break;
        case 2:
            switch (secondCode) {
                case 0:
                    return 0x40004000;
                case 1:
                    return 0x80004000;
                case 2:
                    return 0x80000000;
                case 3:
                    return 0xc0008000;
            }
            break;
        case 3:
            switch (secondCode) {
                case 2:
                    return 0xc0004000;
                case 3:
                    return 0xc0000000;
            }
            break;
    }
    return 0;
}
