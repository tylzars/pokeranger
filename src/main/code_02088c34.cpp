#include "main/code_02088c34.h"
#include "main/code_02089a2c.h"
#include "main/code_020883b0.h"
#include "main/code_020899f4.h"
#include "main/code_02074ad4.h"
#include "main/code_02089174.h"
#include "main/code_02097b48.h"
#include "main/code_02098a3c.h"
#include "main/code_02085d20.h"
#include "main/code_02001af4.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208e910.h"
#include "main/code_0208e938.h"
#include "main/code_0208ea0c.h"
#include "main/code_0208ea70.h"
#include "main/code_0208eac8.h"
#include "main/code_0208eb20.h"
#include "main/code_0209abc0.h"

#pragma thumb on

s32 MenuPlayer::func_02088c34() {
    if (mUnk_4dbc == 0) {
        func_020899f4(this);
        func_0208cc78((MenuClearChecker *) this, 10);
        mUnk_4dbc = 3;
    } else {
        func_0208a04c(this);
        func_0208ea0c((UnkStruct_0208eebc *) &mUnk_4d4c);
        switch (mUnk_4dbc) {
            case 3:
                if (func_02020278(this) != 0) {
                    if (func_0202025c(this) != 0) {
                        if (func_0208e8bc((UnkStruct_0208eebc *) &mUnk_4d4c) != 0) {
                            mUnk_4dbc = 4;
                            mUnk_4dbd = 0;
                        }
                    }
                }
                break;
            case 4:
                if (mUnk_0014.mUnk_22 != 0) {
                    mUnk_4dbd = 6;
                    mUnk_0014.mUnk_22 = 0;
                } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
                    mUnk_4dbd = func_0208ea70((UnkStruct_0208eebc *) &mUnk_4d4c, data_020f1878->mUnk_1c.mUnk_02,
                                              data_020f1878->mUnk_1c.mUnk_04);
                } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0 ||
                           (func_02001af4(&data_020f1878->mUnk_1c) & 8) != 0) {
                    mUnk_4dbd = 6;
                }
                if (mUnk_4dbd != 0) {
                    func_0208eac8((UnkStruct_0208eebc *) &mUnk_4d4c, (signed char) mUnk_4dbd);
                    switch (mUnk_4dbd) {
                        case 5:
                            mUnk_0004.func_v2(31);
                            func_0208e938((UnkStruct_0208eebc *) &mUnk_4d4c, (signed char) mUnk_4dbd, 6, 6, 2, 10, 5);
                            mUnk_4dbc = 6;
                            break;
                        case 2:
                        case 4:
                        case 8:
                        case 9:
                        case 20:
                            mUnk_0004.func_v2(31);
                            func_02089a0c(this);
                            mUnk_0014.mUnk_08 = 24;
                            mUnk_0014.mUnk_0a = -32;
                            func_0208e938((UnkStruct_0208eebc *) &mUnk_4d4c, (signed char) mUnk_4dbd, 7, 6, 2, 10, 5);
                            mUnk_4dbc = 5;
                            break;
                        case 1:
                        case 7:
                            mUnk_0004.func_v2(31);
                            func_02089a0c(this);
                            mUnk_0014.mUnk_08 = 24;
                            mUnk_0014.mUnk_0a = -32;
                            func_0208e938((UnkStruct_0208eebc *) &mUnk_4d4c, (signed char) mUnk_4dbd, 6, 6, 2, 10, 5);
                            mUnk_4dbc = 5;
                            break;
                        case 6:
                            if ((data_020f18c8)->vfunc_35(0) != 0) {
                                mUnk_0004.func_v2(30);
                                func_0208cca4(this, 0, 1, 10, 0);
                                func_02089a0c(this);
                                func_0208e938((UnkStruct_0208eebc *) &mUnk_4d4c, (signed char) mUnk_4dbd, 6, 6, 2, 10,
                                              5);
                            }
                            mUnk_4dbc = 6;
                            break;
                    }
                }
                break;
            case 5:
                if (func_0208e910((UnkStruct_0208eebc *) &mUnk_4d4c) == 0) {
                    switch (mUnk_4dbd) {
                        case 1:
                        case 7:
                            func_0208cca4(this, 0, 1, 10, 0);
                            break;
                        case 20:
                        case 2:
                        case 8:
                            func_0208cca4(this, 1, 1, 10, 0);
                            break;
                        case 4:
                        case 9:
                            func_0208cca4(this, 1, 0, 10, 0);
                            break;
                    }
                    mUnk_4dbc = 6;
                }
                break;
            case 6:
                if (func_v5() != 0) {
                    switch (mUnk_4dbd) {
                        case 1:
                            return 5;
                        case 2:
                            return 10;
                        case 20:
                            return 13;
                        case 4:
                            return 21;
                        case 8:
                            return 29;
                        case 7:
                            return 7;
                        case 9:
                            return 27;
                        case 6:
                            return 2;
                        case 5:
                            mUnk_4dbc = 7;
                            mUnk_4d48 = func_0209ac38(6, 0x12e002c, 0, 0, 0, 0);
                            break;
                    }
                }
                break;
            case 7:
                if (func_0209ac08(6) == 0) {
                    mUnk_4dbc = 8;
                    func_0208ee58((UnkStruct_0208eebc *) &mUnk_4d4c, 15, mUnk_0014.mUnk_04, mUnk_0014.mUnk_06, 30, 0);
                }
                break;
            case 8: {
                s32 r5 = func_02088990(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                if (r5 == 0) {
                    if (func_0208e8bc((UnkStruct_0208eebc *) &mUnk_4d4c) != 0) {
                        if (mUnk_4d4c.mUnk_6c == 0) {
                            if ((func_02001af4(&data_020f1878->mUnk_1c) & 8) != 0) {
                                mUnk_0014.mUnk_22 = 1;
                                r5 = 15;
                            }
                        }
                    }
                }
                switch (r5) {
                    case 14:
                        mUnk_0004.func_v2(36);
                        func_0208e938((UnkStruct_0208eebc *) &mUnk_4d4c, (signed char) (u8) r5, 6, 6, 2, 10, 5);
                        mUnk_4dbc = 9;
                        func_0209abe0(6);
                        break;
                    case 15:
                        mUnk_0004.func_v2(37);
                        func_0208e938((UnkStruct_0208eebc *) &mUnk_4d4c, (signed char) (u8) r5, 6, 6, 2, 10, 5);
                        mUnk_4dbc = 11;
                        func_0209abe0(6);
                        break;
                }
                break;
            }
            case 9:
                if (func_02098a3c(data_020f4754, mUnk_4d48) != 0) {
                    delete mUnk_4d48;
                }
                if (func_0208e8e8((UnkStruct_0208eebc *) &mUnk_4d4c) == 0) {
                    mUnk_4d44 = new UnkStruct_02097b48(1);
                    mUnk_4dbc = 10;
                }
                break;
            case 10:
                if (func_02097b48(mUnk_4d44) == 1) {
                    if (mUnk_4d44 != 0) {
                        delete mUnk_4d44;
                        mUnk_4d44 = 0;
                    }
                    mUnk_4dbc = 12;
                }
                break;
            case 11:
                if (func_0208e8e8((UnkStruct_0208eebc *) &mUnk_4d4c) == 0) {
                    if (func_02098a3c(data_020f4754, mUnk_4d48) != 0) {
                        delete mUnk_4d48;
                    }
                    func_02088a1c(this);
                    mUnk_4dbc = 3;
                }
                break;
            case 12:
                break;
        }
    }
    return 3;
}
