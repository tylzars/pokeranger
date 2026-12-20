#include "ov013/code_02106ed4.h"
#include "ov015/code_02108400.h"
#include "main/code_02074ad4.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_02002274.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_020b6494.h"
#include "main/code_020b6480.h"
#include "hash_digest_and_scan_match.h"
#include "cpu_copy_fill_2.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_02105b1c.h"
#include "ov013/code_020fa3a0_ov013.h"

inline Unk02007048::Unk02007048() {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

inline Unk02007048::~Unk02007048() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}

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

UnkStruct_0210570c::~UnkStruct_0210570c() {}

UnkStruct_02104588::~UnkStruct_02104588() {}

void func_ov013_02106f20(u32 a) {
    data_ov013_021083e0->func_ov013_020fa704(a);
}

void UnkStruct_ov013_020fa3a0::func_ov013_02106ed4() {
    s32 a = -1;
    if (mUnk_4d != 0) {
        switch (mUnk_4c) {
            case 0:
                a = func_ov015_0210842c();
                break;
            case 1:
                if (func_ov015_02108d04() != 0) {
                    a = func_ov015_02108ea4();
                }
                break;
        }
    }
    if (a < 0) {
        a = 0;
    }
    func_0202a148(this, a);
}
