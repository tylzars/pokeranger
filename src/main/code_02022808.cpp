#include "main/code_02022808.h"
#include "itcm/code_01ff9ddc.h"
#include "main/code_02023760.h"
#include "main/code_02021460.h"
#include "main/code_02020478.h"
#include "main/code_02023168.h"
#include "fixed_vector_math.h"
#include "code_020c1504.h"
#include "main/code_02026570.h"
#include "itcm/code_01ffa148.h"

#pragma thumb off

void func_02022808(CaptureLine *a) {
    s32 n = a->mUnk_1000;
    if (n >= 2) {
        s32 x = a->mUnk_0400[n].mUnk_00_s;
        s32 y = a->mUnk_0400[n].mUnk_02_s;
        s32 p = a->mUnk_0400[n - 1].mUnk_00_s;
        s32 q = a->mUnk_0400[n - 1].mUnk_02_s;
        s32 v2 = x - p;
        s32 v1 = y - q;
        s32 d = FX_Sqrt((v2 * v2 + v1 * v1) << 12) >> 12;
        s32 i;
        if (d != 0) {
            s32 u = FX_DivS32(v2 << 12, d);
            s32 v = FX_DivS32(v1 << 12, d);
            x += (u << 2) >> 12;
            y += (v << 2) >> 12;
        }
        for (i = 0; i < a->mUnk_1000 - 2; i++) {
            s32 b0 = a->mUnk_0400[i].mUnk_00_s;
            s32 b1 = a->mUnk_0400[i].mUnk_02_s;
            s32 b2 = a->mUnk_0400[i + 1].mUnk_00_s;
            s32 b3 = a->mUnk_0400[i + 1].mUnk_02_s;
            if (func_01ffa668(b0, b1, b2, b3, x, y, p, q)) {
                s32 k = a->mUnk_1000 - i;
                a->mUnk_4c14[a->mUnk_4c78].mUnk_00 = k;
                a->mUnk_4c14[a->mUnk_4c78].mUnk_04 = 0;
                a->mUnk_4c14[a->mUnk_4c78].mUnk_08 = 0x4000;
                a->mUnk_4c14[a->mUnk_4c78].mUnk_0c = 0x1f0000;
                func_02026570(a);
                s32 s1 = 0;
                s32 s2 = 0;
                s32 c = 0;
                s32 j = i;
                while (j <= a->mUnk_1000) {
                    a->mUnk_1014[a->mUnk_4c78][c] = a->mUnk_0400[j];
                    s1 += a->mUnk_0400[j].mUnk_00_s;
                    s2 += a->mUnk_0400[j].mUnk_02_s;
                    j++;
                    c++;
                }
                if (c > 0) {
                    s1 = FX_DivS32(s1, c);
                    s2 = FX_DivS32(s2, c);
                }
                s32 o1;
                s32 o2;
                s32 m;
                func_01ffa4f4(b0, b1, b2, b3, x, y, p, q, &o1, &o2);
                a->mUnk_1014[a->mUnk_4c78][k].mUnk_00 = o1;
                a->mUnk_1014[a->mUnk_4c78][0].mUnk_00_s = a->mUnk_1014[a->mUnk_4c78][k].mUnk_00_s;
                a->mUnk_1014[a->mUnk_4c78][k].mUnk_02 = o2;
                a->mUnk_1014[a->mUnk_4c78][0].mUnk_02_s = a->mUnk_1014[a->mUnk_4c78][k].mUnk_02_s;
                for (m = 0; m <= k; m++) {
                    SetLineEdgePoints(a, a->mUnk_1014[a->mUnk_4c78], m, 0x4000);
                }
                a->mUnk_1014[a->mUnk_4c78][k] = a->mUnk_1014[a->mUnk_4c78][0];
                s32 t = 0;
                a->mUnk_1014[a->mUnk_4c78][0].mUnk_14 = 0;
                for (m = 1; m <= k; m++) {
                    s32 v3 = a->mUnk_1014[a->mUnk_4c78][m - 1].mUnk_00_s - a->mUnk_1014[a->mUnk_4c78][m].mUnk_00_s;
                    s32 v4 = a->mUnk_1014[a->mUnk_4c78][m - 1].mUnk_02_s - a->mUnk_1014[a->mUnk_4c78][m].mUnk_02_s;
                    s32 r = FX_Sqrt((v3 * v3 + v4 * v4) << 12);
                    a->mUnk_1014[a->mUnk_4c78][m].mUnk_14 = r;
                    t += r;
                }
                if (c > 0) {
                    func_020232e0(a, s1, s2, t);
                }
                if (!AddLoopAroundCharacters(a, a->mUnk_1014[a->mUnk_4c78], k + 1)) {
                    func_02020788(a);
                }
                a->mUnk_4c78++;
                if (a->mUnk_4c78 >= a->mUnk_4c7c) {
                    a->mUnk_4c78 = 0;
                }
                {
                    s32 v7 = a->mUnk_0400[a->mUnk_1000].mUnk_00_s;
                    s32 v8 = a->mUnk_0400[a->mUnk_1000].mUnk_02_s;
                    s32 v9 = a->mUnk_0400[i].mUnk_00_s;
                    s32 v10 = a->mUnk_0400[i].mUnk_02_s;
                    s32 v = (s16) o1;
                    s32 v11 = FX_Sqrt(((v9 - v7) * (v9 - v7) + (v10 - v8) * (v10 - v8)) << 12);
                    s32 v12 = FX_Sqrt(((v - v7) * (v - v7) + (v - v8) * (v - v8)) << 12);
                    s32 v13 = FX_Sqrt(((v9 - v) * (v9 - v) + (v10 - v) * (v10 - v)) << 12);
                    if (v11 < 0x4000) {
                        a->mUnk_0400[i].mUnk_00_s = a->mUnk_0400[a->mUnk_1000].mUnk_00_s;
                        a->mUnk_0400[i].mUnk_02_s = a->mUnk_0400[a->mUnk_1000].mUnk_02_s;
                        SetLineEdgePoints(a, a->mUnk_0400, i, 0x4000);
                        a->mUnk_1000 = i;
                    } else if (v12 < 0x4000 || v13 < 0x4000) {
                        a->mUnk_0400[i + 1].mUnk_00_s = a->mUnk_0400[a->mUnk_1000].mUnk_00_s;
                        a->mUnk_0400[i + 1].mUnk_02_s = a->mUnk_0400[a->mUnk_1000].mUnk_02_s;
                        SetLineEdgePoints(a, a->mUnk_0400, i + 1, 0x4000);
                        a->mUnk_1000 = i + 1;
                    } else {
                        a->mUnk_0400[i + 2].mUnk_00_s = a->mUnk_0400[a->mUnk_1000].mUnk_00_s;
                        a->mUnk_0400[i + 2].mUnk_02_s = a->mUnk_0400[a->mUnk_1000].mUnk_02_s;
                        a->mUnk_0400[i + 1].mUnk_00 = o1;
                        a->mUnk_0400[i + 1].mUnk_02 = o2;
                        SetLineEdgePoints(a, a->mUnk_0400, i + 1, 0x4000);
                        SetLineEdgePoints(a, a->mUnk_0400, i + 2, 0x4000);
                        a->mUnk_1000 = i + 2;
                    }
                }
                a->mUnk_1008 = 0;
                a->mUnk_0400[0].mUnk_14 = 0;
                for (m = 1; m <= a->mUnk_1000; m++) {
                    s32 v3 = a->mUnk_0400[m - 1].mUnk_00_s - a->mUnk_0400[m].mUnk_00_s;
                    s32 v4 = a->mUnk_0400[m - 1].mUnk_02_s - a->mUnk_0400[m].mUnk_02_s;
                    a->mUnk_0400[m].mUnk_14 = FX_Sqrt((v3 * v3 + v4 * v4) << 12);
                    a->mUnk_1008 += a->mUnk_0400[m].mUnk_14;
                }
                break;
            }
        }
    }
}
