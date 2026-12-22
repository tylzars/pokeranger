#include "code_020c1b28.h"
#include "code_020c1734.h"

static const s16 gAtanTable[130] = {
    0,    32,   64,   96,   128,  160,  192,  224,  256,  288,  319,  351,  383,  415,  446,  478,  509,  541,  572,
    604,  635,  666,  697,  728,  759,  790,  821,  852,  882,  913,  943,  973,  1003, 1033, 1063, 1093, 1123, 1153,
    1182, 1211, 1241, 1270, 1299, 1327, 1356, 1385, 1413, 1441, 1470, 1498, 1525, 1553, 1581, 1608, 1635, 1662, 1689,
    1716, 1743, 1769, 1795, 1822, 1848, 1873, 1899, 1925, 1950, 1975, 2000, 2025, 2050, 2074, 2099, 2123, 2147, 2171,
    2195, 2218, 2242, 2265, 2288, 2311, 2334, 2356, 2379, 2401, 2423, 2445, 2467, 2489, 2510, 2531, 2553, 2574, 2595,
    2615, 2636, 2656, 2676, 2697, 2716, 2736, 2756, 2775, 2795, 2814, 2833, 2852, 2871, 2889, 2908, 2926, 2944, 2962,
    2980, 2998, 3016, 3033, 3051, 3068, 3085, 3102, 3119, 3135, 3152, 3168, 3185, 3201, 3217, 0};

s16 FX_Atan2(s32 y, s32 x) {
    s32 num;
    s32 off;
    s32 flag;

    if (y > 0) {
        if (x > 0) {
            if (x > y) {
                num = y;
                off = 0;
                flag = 1;
            } else if (x < y) {
                num = x;
                x = y;
                off = 0x1922;
                flag = 0;
            } else {
                return 0xc91;
            }
        } else if (x < 0) {
            x = -x;
            if (x < y) {
                num = x;
                x = y;
                off = 0x1922;
                flag = 1;
            } else if (x > y) {
                num = y;
                off = 0x3244;
                flag = 0;
            } else {
                return 0x25b3;
            }
        } else {
            return 0x1922;
        }
    } else if (y < 0) {
        y = -y;
        if (x < 0) {
            x = -x;
            if (x > y) {
                num = y;
                off = -0x3244;
                flag = 1;
            } else if (x < y) {
                num = x;
                x = y;
                off = -0x1922;
                flag = 0;
            } else {
                return -0x25b3;
            }
        } else if (x > 0) {
            if (x < y) {
                num = x;
                x = y;
                off = -0x1922;
                flag = 1;
            } else if (x > y) {
                off = 0;
                num = y;
                flag = off;
            } else {
                return -0xc91;
            }
        } else {
            return -0x1922;
        }
    } else {
        if (x >= 0) {
            return 0;
        }
        return 0x3244;
    }
    if (x == 0) {
        return 0;
    }
    if (flag != 0) {
        return off + gAtanTable[DivideFixed(num, x) >> 5];
    }
    return off - gAtanTable[DivideFixed(num, x) >> 5];
}
