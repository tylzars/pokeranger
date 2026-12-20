#include "ov013/code_02105664.h"
#include "main/code_0200568c.h"
#include "main/code_020020d4.h"
#include "main/code_020b6480.h"
#include "main/code_020b20b0.h"
#include "main/code_020b7ac8.h"
#include "main/code_02007048.h"
#include "ov013/code_02105b1c.h"
#include "ov013/code_0210574c.h"

inline Unk02007048::~Unk02007048() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}

UnkStruct_0210570c::~UnkStruct_0210570c() {}

void UnkStruct_02105784::func_ov013_02105680() {
    s32 i;
    s32 a = 0;
    s32 b = 0;
    s32 c = -1;
    for (i = 0; i < 2; i++) {
        mUnk_0c[i]->func_ov013_02105b1c();
        switch (mUnk_14[i]) {
            case 1:
                if (mUnk_0c[i]->mUnk_305 == 0) {
                    func_ov013_02105500(9, i);
                }
                break;
            case 7: {
                UnkStruct_0210570c *q = mUnk_0c[i];
                if (func_020020d4(&q->mUnk_2a0, q->mUnk_30) != 0) {
                    func_ov013_02105500(a, i);
                }
                break;
            }
            case 8:
                if (mUnk_0c[i]->mUnk_305 == 0) {
                    func_ov013_02105500(b, i);
                    func_ov013_021054e4(c);
                }
                break;
        }
    }
}

void UnkStruct_02105784::func_ov013_02105664() {
    s32 i;
    for (i = 0; i < 2; i++) {
        mUnk_0c[i]->func_ov013_02105adc();
    }
}
