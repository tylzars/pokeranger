#include "ov013/code_020faf54.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02102fd0.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "main/code_020b20b0.h"
#include "main/code_020201f0.h"

void ModeCommu::func_ov013_020fafb4(u8 a) {
    mUnk_bd6d = mUnk_bd6c;
    mUnk_bd6c = a;
    mUnk_bd6e = 0;
    mUnk_bd5c = -1;
    mUnk_bd60 = 0;
    mUnk_bd62 = 0;
}

void ModeCommu::func_ov013_020faf98(u8 a) {
    func_ov013_020fafb4(9);
    mUnk_bd74 = a;
}

void ModeCommu::func_ov013_020faf54() {
    if (mUnk_bd98 != 0) {
        ::operator delete(mUnk_bd98);
        mUnk_bd98 = 0;
    }
    func_02020214(this, 60);
    func_020201f0(this, 60);
    func_v85(60);
    func_ov013_020fafb4(10);
}
