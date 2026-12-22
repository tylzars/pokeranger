#include "main/code_02041624.h"
#include "main/code_020053c8.h"
#include "main/code_02003260.h"

#pragma thumb on

void UnkStruct_020346f0::func_02041624(int b) {
    int c = mUnk_3f4;
    if (mUnk_4cc != 0) {
        if (mUnk_3f8 == 3) {
            switch (b) {
                case 0:
                    if (c != 0) {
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
                    if (c != 1) {
                        func_02003d04((Unk02003260A *) this, 1, 1);
                    }
                    break;
            }
        } else if (mUnk_3f8 == 4) {
            switch (b) {
                case 0:
                    func_02003d04((Unk02003260A *) this, 0, 1);
                    func_020053c8((UnkStruct_020053c8 *) this, 3);
                    break;
                case 1:
                    if (c != 0) {
                        func_02003d04((Unk02003260A *) this, 0, 1);
                    }
                    break;
                case 2:
                    if (c != 1) {
                        func_02003d04((Unk02003260A *) this, 1, 1);
                    }
                    break;
                case 3:
                    func_02003d04((Unk02003260A *) this, 1, 1);
                    func_020053c8((UnkStruct_020053c8 *) this, 3);
                    break;
            }
        } else if (b != c) {
            func_02003d04((Unk02003260A *) this, b, 1);
        }
    } else if (b != c) {
        func_02003d04((Unk02003260A *) this, b, 1);
    }
}
