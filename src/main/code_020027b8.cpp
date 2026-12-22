#include "main/code_020027b8.h"
#include "main/code_02002970.h"
#include "main/code_02003260.h"
#include "main/code_02005c60.h"
#include "main/code_02006e80.h"
#include "main/code_02007818.h"
#include "main/code_020588cc.h"
#include "main/code_0200298c.h"
#include "main/code_020a410c.h"
#include "main/code_020a5584.h"

#pragma thumb on

inline MapFgmHandle::~MapFgmHandle() {
    func_020588cc((Unk02058848B *) this);
}

inline MapFgmHandle::MapFgmHandle() {
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0x7f;
}

inline void *ScriptControlRandomWalk::operator new(unsigned long a) {
    return func_02003878(data_020f1884);
}

inline ScriptControlRandomWalk::ScriptControlRandomWalk(Unk020067acB *a) : ControlWalk(a, 0x100) {
    *((u8 *) this + 0x5c) = 1;
    mUnk_50 = 1;
}

inline ControlWalk::ControlWalk(Unk020067acB *a, s32 b) : ControlMove(a, b) {}

Control *func_020027b8(void *a, s32 b) {
    ScriptControlRandomWalk *q;
    Unk0200298c c;
    if (b == 0x8000) {
        return new (data_020f1884) ScriptControlWait;
    } else if (b == 0x8001) {
        return new (data_020f1884) ScriptControlRandomDir;
    } else if (b == 0x8002) {
        return new (data_020f1884) ScriptControlLookPlayer;
    } else if (b == 0x8003) {
        q = new ScriptControlRandomWalk((func_0200298c(&c), (Unk020067acB *) &c));
        return q;
    }
    return 0;
}
