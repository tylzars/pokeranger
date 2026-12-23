#include "main/code_020a9b4c.h"
#include "main/code_020aea9c.h"
#include "main/code_020ac32c.h"
#include "main/code_020d93b4.h"
#include "main/code_020aef18.h"
#include "main/code_02096248.h"

#pragma thumb on

inline ComArc::ComArc(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g)
    : Com(a), mPenState(b), mCenterX(c), mCenterY(d), mInnerRadius(e), mInnerSweep(f), mOuterSweep(g) {}

void AddDoctor48Demo(void *pen, Unk020a9b4cA *list) {
    Com *coms[64];
    coms[0] = new ComLinear(60, DEMO_PEN_HIDDEN, 64, 180);
    AddComInline(list, &coms[0]);
    coms[1] = new ComDebug(0, "DOCTOR_48");
    AddComInline(list, &coms[1]);
    coms[2] = new ComWait(10, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms[2]);
    coms[3] = new ComWait(50, DEMO_PEN_UP);
    AddComInline(list, &coms[3]);
    coms[4] = new ComLinear(60, DEMO_PEN_UP, 245, 180);
    AddComInline(list, &coms[4]);
    coms[5] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[5]);
    coms[6] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms[6]);
    coms[7] = new ComWait(30, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms[7]);
    coms[8] = new ComDebug(0, "DOCTOR_49");
    AddComInline(list, &coms[8]);
    coms[9] = new ComLinear(30, DEMO_PEN_HIDDEN, 128, 96);
    AddComInline(list, &coms[9]);
    coms[10] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[10]);
    coms[11] = new ComLinear(60, DEMO_PEN_UP, 160, 88);
    AddComInline(list, &coms[11]);
    coms[12] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[12]);
    coms[13] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms[13]);
    coms[14] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[14]);
    coms[15] = new ComLinear(40, DEMO_PEN_UP, 128, 32);
    AddComInline(list, &coms[15]);
    coms[16] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[16]);
    coms[17] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms[17]);
    coms[18] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[18]);
    coms[19] = new ComWait(30, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms[19]);
    coms[20] = new ComDebug(0, "DOCTOR_50");
    AddComInline(list, &coms[20]);
    coms[21] = new ComLinear(30, DEMO_PEN_HIDDEN, 64, 96);
    AddComInline(list, &coms[21]);
    coms[22] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[22]);
    coms[23] = new ComWait(10, DEMO_PEN_DOWN);
    AddComInline(list, &coms[23]);
    coms[24] = new ComDebug(0, "DOCTOR_51");
    AddComInline(list, &coms[24]);
    coms[25] = new ComWait(50, DEMO_PEN_DOWN);
    AddComInline(list, &coms[25]);
    coms[26] = new ComDebug(0, "DOCTOR_52");
    AddComInline(list, &coms[26]);
    coms[27] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[27]);
    coms[28] = new ComWait(90, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms[28]);
    coms[29] = new ComDebug(0, "DOCTOR_53");
    AddComInline(list, &coms[29]);
    coms[30] = new ComLinear(30, DEMO_PEN_UP, 32, 96);
    AddComInline(list, &coms[30]);
    coms[31] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[31]);
    coms[32] = new ComArc(100, DEMO_PEN_DOWN, 96, 96, 20, -200, 10000);
    AddComInline(list, &coms[32]);
    coms[33] = new ComDebug(0, "DOCTOR_54");
    AddComInline(list, &coms[33]);
    coms[34] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[34]);
    coms[35] = new ComWait(120, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms[35]);
    coms[36] = new ComDebug(0, "DOCTOR_55");
    AddComInline(list, &coms[36]);
    coms[37] = new ComLinear(30, DEMO_PEN_HIDDEN, 28, 96);
    AddComInline(list, &coms[37]);
    coms[38] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[38]);
    coms[39] = new ComWait(60, DEMO_PEN_DOWN);
    AddComInline(list, &coms[39]);
    coms[40] = new ComDebug(0, "DOCTOR_56");
    AddComInline(list, &coms[40]);
    coms[41] = new ComLinear(90, DEMO_PEN_DOWN, 60, 96);
    AddComInline(list, &coms[41]);
    coms[42] = new ComWait(30, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms[42]);
    coms[43] = new ComDebug(0, "DOCTOR_57");
    AddComInline(list, &coms[43]);
    coms[44] = new ComLinear(30, DEMO_PEN_HIDDEN, 192, 96);
    AddComInline(list, &coms[44]);
    coms[45] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[45]);
    coms[46] = new ComWait(60, DEMO_PEN_DOWN);
    AddComInline(list, &coms[46]);
    coms[47] = new ComDebug(0, "DOCTOR_58");
    AddComInline(list, &coms[47]);
    coms[48] = new ComWait(180, DEMO_PEN_DOWN);
    AddComInline(list, &coms[48]);
    coms[49] = new ComDebug(0, "DOCTOR_59");
    AddComInline(list, &coms[49]);
    coms[50] = new ComWait(40, DEMO_PEN_DOWN);
    AddComInline(list, &coms[50]);
    coms[51] = new ComLinear(2, DEMO_PEN_DOWN, 172, 76);
    AddComInline(list, &coms[51]);
    coms[52] = new ComLinear(2, DEMO_PEN_UP, 172, 76);
    AddComInline(list, &coms[52]);
    coms[53] = new ComWait(20, DEMO_PEN_UP);
    AddComInline(list, &coms[53]);
    coms[54] = new ComLinear(30, DEMO_PEN_UP, 192, 96);
    AddComInline(list, &coms[54]);
    coms[55] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[55]);
    coms[56] = new ComWait(60, DEMO_PEN_DOWN);
    AddComInline(list, &coms[56]);
    coms[57] = new ComLinear(2, DEMO_PEN_DOWN, 172, 96);
    AddComInline(list, &coms[57]);
    coms[58] = new ComLinear(2, DEMO_PEN_UP, 172, 96);
    AddComInline(list, &coms[58]);
    coms[59] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[59]);
    coms[60] = new ComWait(240, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms[60]);
    coms[61] = new ComDebug(0, "DOCTOR_61");
    AddComInline(list, &coms[61]);
    coms[62] = new ComWait(60, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms[62]);
    coms[63] = new ComDebug(0, "DOCTOR_62");
    AddComInline(list, &coms[63]);
}
