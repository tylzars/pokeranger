#include "main/code_020951d8.h"
#include "main/code_0206efd8.h"
#include "main/code_0206e888.h"
#include "main/code_0206e858.h"
#include "main/code_0206eb08.h"
#include "main/code_0206a390.h"
#include "main/code_02095940.h"
#include "main/code_01ff8000.h"
#include "main/code_0209442c.h"
#include "main/code_02091280.h"
#include "main/code_020935ec.h"
#include "main/code_020b2bd4.h"
#include "main/code_02048acc.h"
#include "main/code_02003260.h"
#include "main/code_020075cc.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_02007bc4.h"

#pragma thumb on

void func_0209587c(YakumonoCommandRunner *a) {
    a->mHidden = 0;
    a->mOffsetZ = 0;
    a->mOffsetY = a->mOffsetZ;
    a->mOffsetX = a->mOffsetY;
    StartColorFade(&a->mMultiplyColorFade, 0x7fff, 31, 0);
    StartColorFade(&a->mAddColorFade, 0, 31, 0);
    a->mAlphaLevel = 30;
    a->mEffectScale = 0x1000;
    a->mClipHeight = 0;
    for (s32 i = 0; i < 3; i++) {
        YakumonoEffect *p = &a->mEffects[i];
        if (IsEffectAlive(p)) {
            StopEffect(p);
        }
        a->mEffects[i].mEffectId = 0;
    }
    a->mCarriedCommands = 0;
    a->mAlphaFrames = -1;
    a->mShrinkFrames = -1;
    a->mClipFrames = -1;
    a->mEffectOffsetY = 0;
    a->mEffectOffsetX = a->mEffectOffsetY;
    a->mEffectIndex = -1;
    for (s32 i = 0; i < 2; i++) {
        ResetAnimChannel(a->mChannels, i);
    }
}

void func_02095758(YakumonoCommandRunner *a, Yakumono *b, u32 c) {
    Vec3 v = *b->vfunc_08();
    Vec3 u = GetYakumonoReactionOffset(b);
    Unk0206a318C e;
    v.z -= 0x200;
    v.y -= 0x200;
    v.x += a->mEffectOffsetX << 9;
    v.y += a->mEffectOffsetY << 9;
    u.x += a->mEffectOffsetX << 9;
    u.y += a->mEffectOffsetY << 9;
    if (b->MapAccess::mUnk_00 != 0) {
        SetEffectHandle(&e,
                        SpawnEffect(&b->MapAccess::mUnk_00->mUnk_19b0, c, (Pokemon *) b, &v, 0, &u, 0xffff, 16, 0, 6));
        if (IsEffectAlive(&e)) {
            a->mEffectIndex = a->mEffectIndex + 1;
            if (a->mEffectIndex == 3) {
                a->mEffectIndex = 0;
            }
            if (IsEffectAlive(&a->mEffects[a->mEffectIndex])) {
                StopEffect(&a->mEffects[a->mEffectIndex]);
            }
            YakumonoEffect *q = &a->mEffects[a->mEffectIndex];
            q->mUnk_00 = e.mUnk_00;
            q->mUnk_04 = e.mUnk_04;
            a->mEffects[a->mEffectIndex].mEffectId = c;
        }
    }
}

void func_02095738(YakumonoCommandRunner *a, YakumonoEffect *b) {
    if (IsEffectAlive(b)) {
        SetEffectUniformScale(b, a->mEffectScale);
    }
}

void func_020956f8(YakumonoCommandRunner *a, s32 b) {
    s32 z = 0;
    for (s32 i = 0; i < 3; i++) {
        if (b == a->mEffects[i].mEffectId) {
            if (IsEffectAlive(&a->mEffects[i])) {
                StopEffect(&a->mEffects[i]);
            }
            a->mEffects[i].mEffectId = z;
        }
    }
}

void func_020953ec(YakumonoCommandRunner *a, AnimChannel *b, Yakumono *c) {
    if (b->mCommand == 0) {
        return;
    }
    s32 n = b->mWaitTimer;
    if (n <= 0) {
        return;
    }
    if (n == -1) {
        return;
    }
    b->mWaitTimer = n - 1;
    while (b->mWaitTimer == 0) {
        switch (b->mCommand->mOp) {
            case 0:
                break;
            case 1:
                b->mWaitTimer = b->mCommand->mArg1;
                break;
            case 2:
                b->mWaitTimer = -1;
                b->mCommand--;
                break;
            case 24:
                a->mCarriedCommands = b->mCommand + 1;
                b->mWaitTimer = -1;
                b->mCommand--;
                break;
            case 3:
                b->mLoopCount = 0;
                b->mLoopLimit = b->mCommand->mArg1;
                break;
            case 4:
                if (b->mLoopLimit != -1) {
                    b->mLoopCount = b->mLoopCount + 1;
                    if (b->mLoopCount >= b->mLoopLimit) {
                        break;
                    }
                }
                while (b->mCommand->mOp != 3) {
                    b->mCommand--;
                }
                break;
            case 5:
                a->mOffsetX = b->mCommand->mArg1;
                a->mOffsetY = b->mCommand->mArg2;
                break;
            case 6:
                a->mOffsetX = b->mCommand->mArg1 +
                              RandomBelow(&data_020f44bc->mUnk_04, b->mCommand->mArg2 - b->mCommand->mArg1 + 1);
                break;
            case 7:
                a->mOffsetY = b->mCommand->mArg1 +
                              RandomBelow(&data_020f44bc->mUnk_04, b->mCommand->mArg2 - b->mCommand->mArg1 + 1);
                break;
            case 8:
                a->mOffsetX = a->mOffsetX + b->mCommand->mArg1;
                a->mOffsetY = a->mOffsetY + b->mCommand->mArg2;
                break;
            case 25: {
                Vec3 v = *func_02094474(c);
                v.z += b->mCommand->mArg1 << 9;
                func_0209442c(c, &v);
                break;
            }
            case 9:
                c->mUnk_80 = c->mUnk_80 - (b->mCommand->mArg1 << 16) / 360;
                break;
            case 10:
                a->mClipStart = a->mClipHeight;
                a->mClipEnd = b->mCommand->mArg2;
                a->mClipFrames = 0;
                a->mClipFrameCount = b->mCommand->mArg1;
                break;
            case 11:
                StartColorFade(&a->mAddColorFade, 0x7fff, 31, b->mCommand->mArg1);
                break;
            case 12:
                StartColorFade(&a->mMultiplyColorFade, 0, 31, b->mCommand->mArg1);
                break;
            case 13:
                StartColorFade(&a->mMultiplyColorFade, 0x7fff, 31, b->mCommand->mArg1);
                StartColorFade(&a->mAddColorFade, 0, 31, b->mCommand->mArg1);
                break;
            case 14:
                a->mAlphaStart = a->mAlphaLevel;
                a->mAlphaEnd = b->mCommand->mArg2;
                a->mAlphaFrames = 0;
                a->mAlphaFrameCount = b->mCommand->mArg1;
                break;
            case 23:
                a->mEffectOffsetX = b->mCommand->mArg1;
                a->mEffectOffsetY = b->mCommand->mArg2;
                break;
            case 15:
                a->mEffectOffsetX = b->mCommand->mArg1 +
                                    RandomBelow(&data_020f44bc->mUnk_04, b->mCommand->mArg2 - b->mCommand->mArg1 + 1);
                break;
            case 16:
                a->mEffectOffsetY = b->mCommand->mArg1 +
                                    RandomBelow(&data_020f44bc->mUnk_04, b->mCommand->mArg2 - b->mCommand->mArg1 + 1);
                break;
            case 17:
                func_02095758(a, c, b->mCommand->mArg1);
                break;
            case 18:
                a->mShrinkFrames = 0;
                a->mShrinkFrameCount = b->mCommand->mArg1;
                break;
            case 19:
                func_020956f8(a, b->mCommand->mArg1);
                break;
            case 20:
                SetYakumonoAction(c, b->mCommand->mArg1);
                break;
            case 21:
                func_02003d4c((Unk02003260A *) c, 1);
                break;
            case 22:
                func_02003d4c((Unk02003260A *) c, 0);
                break;
            case 26:
                if (b->mCommand->mArg1 == 0) {
                    func_02093698(c, b->mCommand->mArg2);
                } else {
                    func_020936cc(c, b->mCommand->mArg1);
                }
                break;
            case 27:
                break;
        }
        b->mCommand++;
    }
}

void func_02095264(YakumonoCommandRunner *a, Yakumono *b, int c) {
    func_020953ec(a, &a->mChannels[0], b);
    if (c == 0) {
        func_020953ec(a, &a->mChannels[1], b);
    }
    AdvanceColorFade(&a->mMultiplyColorFade);
    AdvanceColorFade(&a->mAddColorFade);
    s32 r4 = a->mAlphaFrames;
    if (r4 > -1) {
        if (r4 == a->mAlphaFrameCount) {
            a->mAlphaLevel = a->mAlphaEnd;
            a->mAlphaFrames = -1;
        } else {
            a->mAlphaFrames = r4 + 1;
            r4 = a->mAlphaStart;
            a->mAlphaLevel = r4 + ((a->mAlphaFrames * 10000 / a->mAlphaFrameCount) * (a->mAlphaEnd - r4)) / 10000;
        }
        if (a->mAlphaLevel > 30) {
            a->mAlphaLevel = 30;
        }
    }
    r4 = a->mClipFrames;
    if (r4 > -1) {
        if (r4 == a->mClipFrameCount) {
            a->mClipHeight = a->mClipEnd;
            a->mClipFrames = -1;
        } else {
            a->mClipFrames = r4 + 1;
            r4 = a->mClipStart;
            a->mClipHeight = r4 + ((a->mClipFrames * 10000 / a->mClipFrameCount) * (a->mClipEnd - r4)) / 10000;
        }
        if (a->mClipHeight < 0) {
            a->mClipHeight = 0;
        }
    }
    s32 r6 = a->mShrinkFrames;
    r4 = 0;
    if (r6 > -1) {
        if (r6 == a->mShrinkFrameCount) {
            a->mEffectScale = r4;
            a->mShrinkFrames = -1;
        } else {
            a->mShrinkFrames = r6 + 1;
            a->mEffectScale = 0x1000 - (a->mShrinkFrameCount << 12) / a->mShrinkFrames;
        }
        if (a->mEffectScale < 0) {
            a->mEffectScale = 0;
        } else if (a->mEffectScale > 0x1000) {
            a->mEffectScale = 0x1000;
        }
    }
    for (r4 = 0; r4 < 3; r4++) {
        func_02095738(a, &a->mEffects[r4]);
    }
}

void func_02095240(YakumonoCommandRunner *a, s32 b, AnimChannelCommand *c, Yakumono *d) {
    ResetAnimChannel(a->mChannels, b);
    a->mChannels[b].mCommand = c;
    func_020953ec(a, &a->mChannels[b], d);
}

void func_020951d8(YakumonoCommandRunner *a, s32 b) {
    if (a->mHidden != b) {
        a->mHidden = b;
        if (a->mHidden != 0) {
            for (s32 i = 0; i < 3; i++) {
                YakumonoEffect *p = &a->mEffects[i];
                if (IsEffectAlive(p)) {
                    SetEffectHidden(p, 1);
                }
            }
        } else {
            for (s32 i = 0; i < 3; i++) {
                YakumonoEffect *p = &a->mEffects[i];
                if (IsEffectAlive(p)) {
                    SetEffectHidden(p, 0);
                }
            }
        }
    }
}
