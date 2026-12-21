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

// non-matching: size, frame: sub sp, #92 vs #100; the 16-byte member copy in the j loop is four ldr/str pairs vs
// ldm/stm; no store of the loaded halfword to [sp, #88] at +0x40 vs one; size 0x7d0 vs 0x790; 251 words differ (first
// +0x4)
void func_02022808(Unk02022808 *a) {
    s32 n = a->mUnk_1000;
    if (n >= 2) {
        s32 x = (s16) a->mUnk_0400[n].mUnk_00;
        s32 y = (s16) a->mUnk_0400[n].mUnk_02;
        s32 p = (s16) a->mUnk_0400[n - 1].mUnk_00;
        s32 q = (s16) a->mUnk_0400[n - 1].mUnk_02;
        s32 v1 = y - q;
        s32 v2 = x - p;
        s32 d = FX_Sqrt((v2 * v2 + v1 * v1) << 12) >> 12;
        s32 i;
        if (d != 0) {
            s32 u = FX_DivS32(v2 << 12, d);
            s32 v = FX_DivS32(v1 << 12, d);
            x += (u << 2) >> 12;
            y += (v << 2) >> 12;
        }
        for (i = 0; i < a->mUnk_1000 - 2; i++) {
            s32 b0 = (s16) a->mUnk_0400[i].mUnk_00;
            s32 b1 = (s16) a->mUnk_0400[i].mUnk_02;
            s32 b2 = (s16) a->mUnk_0400[i + 1].mUnk_00;
            s32 b3 = (s16) a->mUnk_0400[i + 1].mUnk_02;
            if (func_01ffa668(b0, b1, b2, b3, x, y, p, q)) {
                s32 k = a->mUnk_1000 - i;
                s32 c = 0;
                s32 j = i;
                s32 s1 = 0;
                s32 s2 = 0;
                s32 o1;
                s32 o2;
                s32 m;
                s32 t;
                s32 r;
                s32 w;
                a->mUnk_4c14[a->mUnk_4c78].mUnk_00 = k;
                a->mUnk_4c14[a->mUnk_4c78].mUnk_04 = 0;
                a->mUnk_4c14[a->mUnk_4c78].mUnk_08 = 0x4000;
                a->mUnk_4c14[a->mUnk_4c78].mUnk_0c = 0x1f0000;
                func_02026570(a);
                while (j <= a->mUnk_1000) {
                    Unk02022808B *e = &a->mUnk_1014[a->mUnk_4c78][c];
                    e->mUnk_00 = a->mUnk_0400[j].mUnk_00;
                    e->mUnk_02 = a->mUnk_0400[j].mUnk_02;
                    e->mUnk_04 = a->mUnk_0400[j].mUnk_04;
                    e->mUnk_14 = a->mUnk_0400[j].mUnk_14;
                    j++;
                    c++;
                    s1 += (s16) a->mUnk_0400[j - 1].mUnk_00;
                    s2 += (s16) a->mUnk_0400[j - 1].mUnk_02;
                }
                if (c > 0) {
                    s1 = FX_DivS32(s1, c);
                    s2 = FX_DivS32(s2, c);
                }
                func_01ffa4f4(b0, b1, b2, b3, x, y, p, q, &o1, &o2);
                a->mUnk_1014[a->mUnk_4c78][k].mUnk_00 = o1;
                a->mUnk_1014[a->mUnk_4c78][0].mUnk_00 = a->mUnk_1014[a->mUnk_4c78][k].mUnk_00;
                a->mUnk_1014[a->mUnk_4c78][k].mUnk_02 = o2;
                a->mUnk_1014[a->mUnk_4c78][0].mUnk_02 = a->mUnk_1014[a->mUnk_4c78][k].mUnk_02;
                for (m = 0; m <= k; m++) {
                    func_01ff9f88(a, a->mUnk_1014[a->mUnk_4c78], m, 0x4000);
                }
                a->mUnk_1014[a->mUnk_4c78][k].mUnk_00 = a->mUnk_1014[a->mUnk_4c78][0].mUnk_00;
                a->mUnk_1014[a->mUnk_4c78][k].mUnk_02 = a->mUnk_1014[a->mUnk_4c78][0].mUnk_02;
                a->mUnk_1014[a->mUnk_4c78][k].mUnk_04 = a->mUnk_1014[a->mUnk_4c78][0].mUnk_04;
                a->mUnk_1014[a->mUnk_4c78][k].mUnk_14 = a->mUnk_1014[a->mUnk_4c78][0].mUnk_14;
                t = 0;
                a->mUnk_1014[a->mUnk_4c78][0].mUnk_14 = 0;
                for (m = 1; m <= k; m++) {
                    Unk02022808B *e = a->mUnk_1014[a->mUnk_4c78];
                    s32 v3 = (s16) e[m - 1].mUnk_00;
                    s32 v4 = (s16) e[m - 1].mUnk_02;
                    s32 v5 = (s16) e[m].mUnk_00;
                    s32 v6 = (s16) e[m].mUnk_02;
                    r = FX_Sqrt(((v3 - v5) * (v3 - v5) + (v4 - v6) * (v4 - v6)) << 12);
                    a->mUnk_1014[a->mUnk_4c78][m].mUnk_14 = r;
                    t += r;
                }
                if (c > 0) {
                    func_020232e0(a, s1, s2, t);
                }
                if (!func_02021460(a, a->mUnk_1014[a->mUnk_4c78], k + 1)) {
                    func_02020788(a);
                }
                a->mUnk_4c78++;
                if (a->mUnk_4c78 >= a->mUnk_4c7c) {
                    a->mUnk_4c78 = 0;
                }
                {
                    s32 v7 = (s16) a->mUnk_0400[a->mUnk_1000].mUnk_00;
                    s32 v8 = (s16) a->mUnk_0400[a->mUnk_1000].mUnk_02;
                    s32 v9 = (s16) a->mUnk_0400[i].mUnk_00;
                    s32 v10 = (s16) a->mUnk_0400[i].mUnk_02;
                    s32 v11 = FX_Sqrt(((v10 - v8) * (v10 - v8) + (v9 - v7) * (v9 - v7)) << 12);
                    s32 v = (s16) o1;
                    s32 v12 = FX_Sqrt(((v - v8) * (v - v8) + (v - v7) * (v - v7)) << 12);
                    s32 v13 = FX_Sqrt(((v10 - v) * (v10 - v) + (v9 - v) * (v9 - v)) << 12);
                    if (v11 < 0x4000) {
                        a->mUnk_0400[i].mUnk_00 = a->mUnk_0400[a->mUnk_1000].mUnk_00;
                        a->mUnk_0400[i].mUnk_02 = a->mUnk_0400[a->mUnk_1000].mUnk_02;
                        func_01ff9f88(a, a->mUnk_0400, i, 0x4000);
                        a->mUnk_1000 = i;
                    } else if (v12 < 0x4000 || v13 < 0x4000) {
                        a->mUnk_0400[i + 1].mUnk_00 = a->mUnk_0400[a->mUnk_1000].mUnk_00;
                        a->mUnk_0400[i + 1].mUnk_02 = a->mUnk_0400[a->mUnk_1000].mUnk_02;
                        func_01ff9f88(a, a->mUnk_0400, i + 1, 0x4000);
                        a->mUnk_1000 = i + 1;
                    } else {
                        a->mUnk_0400[i + 2].mUnk_00 = a->mUnk_0400[a->mUnk_1000].mUnk_00;
                        a->mUnk_0400[i + 2].mUnk_02 = a->mUnk_0400[a->mUnk_1000].mUnk_02;
                        a->mUnk_0400[i + 1].mUnk_00 = o1;
                        a->mUnk_0400[i + 1].mUnk_02 = o2;
                        func_01ff9f88(a, a->mUnk_0400, i + 1, 0x4000);
                        func_01ff9f88(a, a->mUnk_0400, i + 2, 0x4000);
                        a->mUnk_1000 = i + 2;
                    }
                }
                a->mUnk_1008 = 0;
                a->mUnk_0400[0].mUnk_14 = 0;
                for (w = 1; w <= a->mUnk_1000; w++) {
                    s32 v14 = (s16) a->mUnk_0400[w - 1].mUnk_00;
                    s32 v15 = (s16) a->mUnk_0400[w - 1].mUnk_02;
                    s32 v9 = (s16) a->mUnk_0400[w].mUnk_00;
                    s32 v10 = (s16) a->mUnk_0400[w].mUnk_02;
                    a->mUnk_0400[w].mUnk_14 = FX_Sqrt(((v15 - v10) * (v15 - v10) + (v14 - v9) * (v14 - v9)) << 12);
                    a->mUnk_1008 += a->mUnk_0400[w].mUnk_14;
                }
                break;
            }
        }
    }
}
