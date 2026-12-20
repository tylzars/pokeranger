#include "ov013/code_0210685c.h"
#include "main/code_020020d4.h"
#include "main/code_02007048.h"
#include "ov013/code_02106a00.h"
#include "ov013/code_02106be8.h"
#include "ov013/code_020fa3a0_ov013.h"

void UnkStruct_02106a30::func_ov013_02106878(s32 a, s32 b) {
    s32 i;
    s32 c = 0;
    UnkStruct_02106cf0 *p;
    for (i = 0; i < 2; i++) {
        switch (mUnk_0c[i]) {
            case 2:
                if (mUnk_04[i]->func_ov013_02106a84(a, b) != 0) {
                    func_ov013_02106340(3, i);
                    break;
                }
            case 1:
                if (mUnk_04[i]->mUnk_2e9 == 0) {
                    if ((s8) mUnk_04[i]->mUnk_2e8 != 3 ||
                        func_020020d4(&mUnk_04[i]->mUnk_2a0, mUnk_04[i]->mUnk_30) != 0) {
                        func_ov013_02106340(2, i);
                    }
                }
                break;
            case 3:
                if (func_020020d4(&mUnk_04[i]->mUnk_2a0, mUnk_04[i]->mUnk_30) != 0) {
                    func_ov013_02106340(mUnk_0e[i], i);
                }
                break;
            case 4:
                if (mUnk_04[i]->func_ov013_02106a84(a, b) != 0) {
                    func_ov013_02106340(3, i);
                    break;
                }
                p = mUnk_04[i];
                if (p->mUnk_2e9 == 0) {
                    if ((s8) p->mUnk_2e8 == 3) {
                        if (func_020020d4(&p->mUnk_2a0, p->mUnk_30) == 0) {
                            break;
                        }
                    }
                    func_ov013_02106340(4, i);
                }
                break;
            case 5:
                if (func_020020d4(&mUnk_04[i]->mUnk_2a0, mUnk_04[i]->mUnk_30) != 0) {
                    func_ov013_02106340(6, i);
                }
                break;
            case 6:
                if (mUnk_04[i]->mUnk_2e9 == 0) {
                    if ((s8) mUnk_04[i]->mUnk_2e8 != 5) {
                        func_ov013_02106340(6, i);
                    }
                }
                break;
            case 7:
                if (mUnk_04[i]->mUnk_2e9 == 0) {
                    if ((s8) mUnk_04[i]->mUnk_2e8 != 6) {
                        func_ov013_02106340(7, i);
                    }
                }
                break;
            case 10:
                if (mUnk_04[i]->mUnk_2e9 == 0) {
                    func_ov013_02106340(c, i);
                }
                break;
        }
        mUnk_04[i]->func_ov013_02106c2c();
    }
}

void UnkStruct_02106a30::func_ov013_0210685c() {
    s32 i;
    for (i = 0; i < 2; i++) {
        mUnk_04[i]->func_ov013_02106be8();
    }
}
