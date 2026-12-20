#include "ov013/code_02106050.h"
#include "main/code_020b6480.h"
#include "main/code_020b20b0.h"

inline Unk02007048::~Unk02007048() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}

UnkStruct_0210600c::~UnkStruct_0210600c() {
    if (mUnk_2b0 != 0) {
        func_020b20b0(mUnk_2b0);
    }
}
