#include "ov012/code_020fa484.h"
#include "main/code_020147d4.h"
#include "main/code_0201950c.h"
#include "main/code_02001afc.h"
#include "main/code_020202dc.h"
#include "main/code_020201cc.h"
#include "main/code_02074ad4.h"
#include "main/code_0209abc0.h"
#include "main/code_0209ade8.h"
#include "main/code_02098a3c.h"
#include "main/code_02098ad4.h"
#include "main/code_020346f0.h"
#include "ov015/code_02108000.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_0209a708.h"
#include "main/code_02001418.h"
#include "main/code_02085d20.h"

#pragma thumb on

UnkStruct_0201e8d0B *UnkStruct_020faa78::func_v118() {
    func_02098b48(&mUnk_579c);
    switch (mUnk_6044) {
        case 1:
            mUnk_5714 = func_02001f94(data_020f187c, mUnk_0034, 0x260c, 0);
            switch (mUnk_5714) {
                case 0:
                case 6:
                    mUnk_6044 = 2;
                    break;
                case 3:
                case 4:
                case 5:
                    mUnk_6044 = 3;
                    func_020202dc(this, 30);
                    break;
                default:
                    func_02019fcc((Unk020f18ac *) mUnk_0034);
                    func_02019e10(&mUnk_2640);
                    func_02015730(data_020f18ac, (Unk020f18ac *) mUnk_0034);
                    func_02019d14(data_020f18ac, &mUnk_2640);
                    mUnk_6044 = 15;
                    break;
            }
            break;
        case 2:
            mUnk_5714 = func_02001d0c(data_020f187c);
            switch (mUnk_5714) {
                case 0:
                    func_02015730(data_020f18ac, (Unk020f18ac *) mUnk_0034);
                    mUnk_6044 = 7;
                    break;
                case 3:
                case 4:
                case 5:
                    mUnk_6044 = 3;
                    func_020202dc(this, 30);
                    break;
            }
            break;
        case 3:
            if (func_02020278(this) != 0) {
                switch (mUnk_5714) {
                    case 3:
                    case 5:
                        mUnk_5808 = func_0209ac38(6, 0x12e0064, 0, 0, 0, 0);
                        mUnk_6044 = 4;
                        break;
                    case 4:
                        data_020f18c8->mUnk_14604 = 0;
                        mUnk_5808 = func_0209ac38(6, 0x12e0066, 0, 0, 0, 0);
                        mUnk_6044 = 0;
                        break;
                }
            }
            break;
        case 4:
            if (func_0209ac08(6) == 0) {
                func_0209abe0(6);
                mUnk_6044 = 5;
                mUnk_6046 = 2;
            }
            break;
        case 5:
            if (mUnk_6046 != 0) {
                mUnk_6046 = mUnk_6046 - 1;
                if (mUnk_6046 == 0) {
                    if (func_02098a3c(data_020f4754, mUnk_5808) != 0) {
                        delete mUnk_5808;
                    }
                    mUnk_5808 = func_0209ac38(6, 0x12e0067, 0, 0, 0, 0);
                }
            } else {
                s32 r;
                func_02019fcc((Unk020f18ac *) mUnk_0034);
                func_02015730(data_020f18ac, (Unk020f18ac *) mUnk_0034);
                r = func_02001dd8(data_020f187c, mUnk_0034, 0x260c, 0, 0);
                switch (r) {
                    case 3:
                    case 4:
                    case 5:
                        mUnk_6044 = 13;
                        break;
                    default:
                        mUnk_6044 = 6;
                        break;
                }
            }
            break;
        case 6: {
            s32 r = func_02001d0c(data_020f187c);
            if (r == 0) {
                func_02019e10(&mUnk_2640);
                func_02019d14(data_020f18ac, &mUnk_2640);
                r = func_02001dd8(data_020f187c, &mUnk_2640, 0x30d4, 1, 0);
                mUnk_6044 = 12;
            }
            switch (r) {
                case 3:
                case 4:
                case 5:
                    mUnk_6044 = 13;
                    break;
            }
            break;
        }
        case 7:
            data_020f18ac->mUnk_7440 = 0;
            mUnk_5714 = func_02001f94(data_020f187c, &mUnk_2640, 0x30d4, 1);
            switch (mUnk_5714) {
                case 0:
                case 6:
                    mUnk_6044 = 8;
                    break;
                case 3:
                case 4:
                case 5:
                    mUnk_6044 = 9;
                    func_020202dc(this, 30);
                    break;
                default:
                    func_02019e10(&mUnk_2640);
                    func_02019d14(data_020f18ac, &mUnk_2640);
                    mUnk_6044 = 15;
                    break;
            }
            break;
        case 8:
            mUnk_5714 = func_02001d0c(data_020f187c);
            switch (mUnk_5714) {
                case 0:
                    func_02019d14(data_020f18ac, &mUnk_2640);
                    data_020f18ac->mUnk_7440 = 1;
                    mUnk_6044 = 15;
                    break;
                case 3:
                case 4:
                case 5:
                    mUnk_6044 = 9;
                    func_020202dc(this, 30);
                    break;
            }
            break;
        case 9:
            if (func_02020278(this) != 0) {
                switch (mUnk_5714) {
                    case 3:
                    case 5:
                        mUnk_5808 = func_0209ac38(6, 0x12e0064, 0, 0, 0, 0);
                        mUnk_6044 = 10;
                        break;
                    case 4:
                        data_020f18c8->mUnk_14604 = 0;
                        mUnk_5808 = func_0209ac38(6, 0x12e0066, 0, 0, 0, 0);
                        mUnk_6044 = 0;
                        break;
                }
            }
            break;
        case 10:
            if (func_0209ac08(6) == 0) {
                func_0209abe0(6);
                mUnk_6044 = 11;
                mUnk_6046 = 2;
            }
            break;
        case 11:
            if (mUnk_6046 != 0) {
                mUnk_6046 = mUnk_6046 - 1;
                if (mUnk_6046 == 0) {
                    if (func_02098a3c(data_020f4754, mUnk_5808) != 0) {
                        delete mUnk_5808;
                    }
                    mUnk_5808 = func_0209ac38(6, 0x12e0067, 0, 0, 0, 0);
                }
            } else {
                s32 r;
                func_02019e10(&mUnk_2640);
                func_02019d14(data_020f18ac, &mUnk_2640);
                r = func_02001dd8(data_020f187c, &mUnk_2640, 0x30d4, 1, 0);
                switch (r) {
                    case 3:
                    case 4:
                    case 5:
                        mUnk_6044 = 13;
                        break;
                    default:
                        mUnk_6044 = 6;
                        break;
                }
                mUnk_6044 = 12;
            }
            break;
        case 12:
            if (func_0209ac08(6) == 0) {
                switch (func_02001d0c(data_020f187c)) {
                    case 0:
                        func_020201cc(this, 30);
                        mUnk_6044 = 15;
                        break;
                    case 3:
                    case 4:
                    case 5:
                        mUnk_6044 = 13;
                        break;
                }
            }
            break;
        case 13:
            if (func_02098a3c(data_020f4754, mUnk_5808) != 0) {
                delete mUnk_5808;
            }
            mUnk_5808 = func_0209ac38(6, 0x12e0069, 0, 0, 0, 0);
            mUnk_6044 = 0;
            break;
        case 15:
            if (func_02020278(this) != 0) {
                if (func_0209ae50() != 0) {
                    return (UnkStruct_0201e8d0B *) data_020f18d0;
                }
                return data_020f18e4;
            }
            break;
        case 16:
            if (mUnk_6046 != 0) {
                if (mUnk_6038 == 2) {
                    data_020f18ac->mUnk_56e0 = 1;
                    func_ov015_02108784();
                    mUnk_6044 = 17;
                }
                mUnk_6046 = mUnk_6046 - 1;
            } else {
                func_ov015_02108784();
                mUnk_6044 = 17;
            }
            break;
        case 17:
            if ((u32) (mUnk_6038 - 4) <= 2) {
                data_020f18c8->mUnk_14605 = 1;
                data_020f18c8->mUnk_14604 = 1;
                return data_020f18e4;
            }
            break;
    }
    return 0;
}

#pragma thumb off
