#include "main/code_02041724.h"
#include "main/code_020053c8.h"
#include "main/code_02003260.h"

#pragma thumb on

void UnkStruct_020346f0::func_02041724(int b) {
    int c = mUnk_3f8;
    int d;
    if (b != c) {
        if (mUnk_4cc != 0) {
            d = mUnk_3f4;
            if (c == 3) {
                if (d == 0) {
                    d = 0;
                } else {
                    d = 3;
                }
            } else if (c == 4) {
                if (d == 0) {
                    d = 1;
                } else {
                    d = 2;
                }
            }
            if (b == 3) {
                switch (d) {
                    case 0:
                        func_02003d04((Unk02003260A *) this, 0, 1);
                        func_020053c8((UnkStruct_020053c8 *) this, 3);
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
                        func_02003d04((Unk02003260A *) this, 1, 1);
                        func_020053c8((UnkStruct_020053c8 *) this, 3);
                        break;
                }
            } else {
                func_020053c8((UnkStruct_020053c8 *) this, b);
                func_02003d04((Unk02003260A *) this, d, 1);
            }
        } else {
            func_020053c8((UnkStruct_020053c8 *) this, b);
        }
    }
}
