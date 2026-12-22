#include "ov013/code_02106fa0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "hash_digest_and_scan_match.h"
#include "cpu_copy_fill_2.h"

static u8 data_ov013_021083c0[][20] = {
    {0x01, 0x8e, 0xba, 0x1f, 0x6c, 0x71, 0x73, 0x3c, 0x99, 0x10,
     0x39, 0x10, 0x35, 0x47, 0xe3, 0x82, 0x08, 0xad, 0xf2, 0x91},
};

s32 func_ov013_02106fa0(u16 *a, u32 b) {
    u32 i;
    u32 j;
    u32 k;
    s32 r;
    u8 *p;
    u8 *q;
    p = (u8 *) func_020b20e8(20);
    MI_CpuFill8(p, 0xff, 20);
    for (i = 0; i < b; i++) {
        p[i] = a[i];
    }
    q = (u8 *) func_020b20e8(20);
    ComputeHashDigest(q, p, 20);
    r = 0;
    for (j = 0; j < 1; j++) {
        r = 1;
        for (k = 0; k < 20; k++) {
            if (q[k] != data_ov013_021083c0[j][k]) {
                r = 0;
                break;
            }
        }
        if (r != 0) {
            break;
        }
    }
    func_020b20b0(q);
    func_020b20b0(p);
    return r;
}
