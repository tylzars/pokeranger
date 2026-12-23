#include "main/code_020027b8.h"
#include "main/code_02003260.h"
#include "main/code_02005c60.h"
#include "main/code_02006e80.h"
#include "main/code_02007818.h"
#include "main/code_020588cc.h"
#include "main/code_0200298c.h"
#include "main/code_020a410c.h"
#include "main/code_020a5584.h"
#include "main/code_02002770.h"

#pragma thumb on

inline MapFgmHandle::~MapFgmHandle() {
    func_020588cc(this);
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

inline ScriptControlRandomWalk::ScriptControlRandomWalk(Unk020067acB *a)
    : ControlWalk(a, CONTROL_WALK_ARRIVE_DISTANCE) {
    *((u8 *) this + 0x5c) = 1;
    mUnk_50 = 1;
}

inline ControlWalk::ControlWalk(Unk020067acB *a, s32 b) : ControlMove(a, b) {}

Control *func_020027b8(void *a, s32 b) {
    ScriptControlRandomWalk *q;
    Unk0200298c c;
    if (b == CHARACTER_SCRIPT_WAIT) {
        return new (data_020f1884) ScriptControlWait;
    } else if (b == CHARACTER_SCRIPT_RANDOM_DIR) {
        return new (data_020f1884) ScriptControlRandomDir;
    } else if (b == CHARACTER_SCRIPT_LOOK_PLAYER) {
        return new (data_020f1884) ScriptControlLookPlayer;
    } else if (b == CHARACTER_SCRIPT_RANDOM_WALK) {
        q = new ScriptControlRandomWalk((ClearVec3Words(&c), (Unk020067acB *) &c));
        return q;
    }
    return 0;
}
