#include "main/code_020446f0.h"
#include "main/code_020b132c.h"
#include "code_020c1504.h"
#include "main/code_020346f0.h"

Vec3 func_020447c0(s32 a) {
    Vec3 c;
    s32 d;
    s32 e;

    e = data_020df688[((((((a < 0) ? -a : a) << 16) / 0x6488) & 0xffff) >> 4 << 1) + 1];
    if (a >= 0) {
        d = data_020df688[(((a << 16) / 0x6488) & 0xffff) >> 4 << 1];
    } else {
        d = -data_020df688[(((-a << 16) / 0x6488) & 0xffff) >> 4 << 1];
    }
    func_020b1468(&c, -d, 0, -e);
    return c;
}

int func_02044728(int a, int b, int c) {
    s32 d;

    if (((a < 0) ? -a : a) >= 0x6488) {
        a = a % 0x6488;
    }
    if (((b < 0) ? -b : b) >= 0x6488) {
        b = b % 0x6488;
    }
    if (a < 0) {
        a += 0x6488;
    }
    if (b < 0) {
        b += 0x6488;
    }
    d = b - a;
    if (d >= 0) {
        if (d < 0x3244) {
            if (c > d) {
                c = d;
            }
        } else {
            d = 0x6488 - d;
            if (c > d) {
                c = d;
            }
            c = -c;
        }
    } else if (d > -0x3244) {
        c = -c;
        if (c < d) {
            c = d;
        }
    } else {
        d = -0x6488 - d;
        if (-c < d) {
            c = -d;
        }
    }
    return c;
}

int func_020446f0(int a, int b) {
    s64 c;
    s64 d;

    c = a;
    d = b;
    return FX_Sqrt((s32) ((c * c) >> 12) + (s32) ((d * d) >> 12));
}
