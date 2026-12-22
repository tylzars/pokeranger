#include "main/code_0201ca90.h"
#include "main/code_020b51f8.h"

#pragma thumb on

void SetRegionRanges(Unk0201c9c4 *a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i) {
    func_0201ca90(a, b, c, d, e, f, g, h, i, 0, 0, 0, 0, 0, 0, 0, 0);
}

void func_0201ca90(Unk0201c9c4 *allocator, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k, u32 l,
                   u32 m, u32 n, u32 o, u32 p, u32 q) {
    allocator->mRegionStarts[0] = b;
    allocator->mRegionStarts[1] = d;
    allocator->mRegionStarts[2] = f;
    allocator->mRegionStarts[3] = h;
    allocator->mRegionStarts[4] = j;
    allocator->mRegionStarts[5] = l;
    allocator->mRegionStarts[6] = n;
    allocator->mRegionStarts[7] = p;
    u32 v1[8];
    u32 v2[8];
    u32 v3[8];
    u32 v4[8];
    u8 v5[8];
    v1[0] = b;
    v2[0] = c;
    v1[1] = d;
    v2[1] = e;
    v1[2] = f;
    v2[2] = g;
    v1[3] = h;
    v2[3] = i;
    v1[4] = j;
    v2[4] = k;
    v1[5] = l;
    v2[5] = m;
    v1[6] = n;
    v2[6] = o;
    v1[7] = p;
    v2[7] = q;
    s32 r = 0;
    for (s32 x = 0; x < 8; x++) {
        allocator->mRegionRanges[x] = -1;
        if (v1[x] != v2[x]) {
            for (s32 s = 0; s < x; s++) {
                if (allocator->mRegionRanges[s] == -1) {
                    continue;
                }
                s32 y = x < 4 ? 1 : 0;
                s32 z = s < 4 ? 1 : 0;
                if (y == z) {
                    if ((v1[x] <= v1[s] && v1[s] < v2[x]) || (v1[s] <= v1[x] && v1[x] < v2[s])) {
                        allocator->mRegionRanges[x] = allocator->mRegionRanges[s];
                        s32 w = allocator->mRegionRanges[x];
                        if (v3[w] > v1[x]) {
                            v3[w] = v1[x];
                        }
                        if (v4[w] < v2[x]) {
                            v4[w] = v2[x];
                        }
                        break;
                    }
                }
            }
            if (allocator->mRegionRanges[x] == -1) {
                allocator->mRegionRanges[x] = r;
                s32 y = allocator->mRegionRanges[x];
                v3[y] = v1[x];
                v4[y] = v2[x];
                v5[y] = 1;
                r++;
            }
        }
    }
    for (s32 x = 0; x < r - 1; x++) {
        if (v5[x] != 0) {
            for (s32 s = x + 1; s < r; s++) {
                if (v5[s] == 0) {
                    continue;
                }
                s32 y = x < 4 ? 1 : 0;
                s32 z = s < 4 ? 1 : 0;
                if (y == z) {
                    if ((v3[x] <= v3[s] && v3[s] < v4[x]) || (v3[s] <= v3[x] && v3[x] < v4[s])) {
                        v3[x] = v3[x] < v3[s] ? v3[x] : v3[s];
                        v4[x] = v4[x] > v4[s] ? v4[x] : v4[s];
                        for (s32 w = 0; w < 8; w++) {
                            if (s == allocator->mRegionRanges[w]) {
                                allocator->mRegionRanges[w] = x;
                            }
                        }
                        v5[s] = 0;
                    }
                }
            }
        }
    }
    for (s32 t = 0; t < r; t++) {
        if (v5[t] != 0) {
            s32 z = 0;
            s32 w = 0;
            s32 v = 0;
            for (s32 y = 0; y < 8; y++) {
                if (t == allocator->mRegionRanges[y]) {
                    s32 g1 = v1[y] == v3[t] ? 1 : 0;
                    s32 g2 = v2[y] == v4[t] ? 1 : 0;
                    if (g1 != 0 && g2 != 0) {
                        v++;
                    } else if (g1 != 0) {
                        allocator->mRegionFromStart[y] = 1;
                        z++;
                    } else if (g2 != 0) {
                        allocator->mRegionFromStart[y] = 0;
                        w++;
                    }
                }
            }
            if (v > 0) {
                for (s32 y = 0; y < 8; y++) {
                    if (t == allocator->mRegionRanges[y]) {
                        s32 g1 = v1[y] == v3[t] ? 1 : 0;
                        s32 g2 = v2[y] == v4[t] ? 1 : 0;
                        if (y >= 4) {
                            if (y == 4) {
                                allocator->mRegionFromStart[y] = 0;
                                w++;
                            } else {
                                allocator->mRegionFromStart[y] = 1;
                                z++;
                            }
                        } else if (g1 != 0 && g2 != 0) {
                            if (w > 0 || (z == 0 && w == 0)) {
                                allocator->mRegionFromStart[y] = 1;
                                z++;
                            } else {
                                allocator->mRegionFromStart[y] = 0;
                                w++;
                            }
                        }
                    }
                }
            }
        }
    }
    for (s32 x = 0; x < r; x++) {
        if (v5[x] != 0) {
            u32 y;
            u32 z;
            z = v4[x];
            y = v3[x];
            if (allocator->mRanges[x].mUnk_08 != 0) {
                func_020b51f8((Unk020b51f8 *) &allocator->mRanges[x]);
            }
            allocator->mRanges[x].mUnk_00 = y;
            allocator->mRanges[x].mUnk_04 = z;
        }
    }
}
