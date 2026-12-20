#include "ov015/code_0210a4a8.h"
#include "ov015/code_0210a638.h"

struct Unk0210a4a8 {
    u32 mUnk_00 : 8;
    u32 mUnk_08 : 4;
};

u8 func_ov015_0210a4bc() {
    return *(func_ov015_0210a638() + 0x40);
}

u32 func_ov015_0210a4a8() {
    return ((Unk0210a4a8 *) (func_ov015_0210a638() + 0x40))->mUnk_08;
}
