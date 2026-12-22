#include "main/code_02041624.h"
#include "main/code_020053c8.h"
#include "main/code_02003260.h"

#pragma thumb on

void UnkStruct_020346f0::SetFacing(int facing) {
    int oldFacing = mFacing;
    if (mUnk_4cc != 0) {
        if (mAnimation == 3) {
            switch (facing) {
                case 0:
                    if (oldFacing != 0) {
                        func_02003d04((Unk02003260A *) this, 0, 1);
                    }
                    break;
                case 1:
                    func_02003d04((Unk02003260A *) this, 0, 1);
                    func_020053c8((UnkStruct_020053c8 *) this, 4);
                    break;
                case 2:
                    func_02003d04((Unk02003260A *) this, 1, 1);
                    func_020053c8((UnkStruct_020053c8 *) this, 4);
                    break;
                case 3:
                    if (oldFacing != 1) {
                        func_02003d04((Unk02003260A *) this, 1, 1);
                    }
                    break;
            }
        } else if (mAnimation == 4) {
            switch (facing) {
                case 0:
                    func_02003d04((Unk02003260A *) this, 0, 1);
                    func_020053c8((UnkStruct_020053c8 *) this, 3);
                    break;
                case 1:
                    if (oldFacing != 0) {
                        func_02003d04((Unk02003260A *) this, 0, 1);
                    }
                    break;
                case 2:
                    if (oldFacing != 1) {
                        func_02003d04((Unk02003260A *) this, 1, 1);
                    }
                    break;
                case 3:
                    func_02003d04((Unk02003260A *) this, 1, 1);
                    func_020053c8((UnkStruct_020053c8 *) this, 3);
                    break;
            }
        } else if (facing != oldFacing) {
            func_02003d04((Unk02003260A *) this, facing, 1);
        }
    } else if (facing != oldFacing) {
        func_02003d04((Unk02003260A *) this, facing, 1);
    }
}
