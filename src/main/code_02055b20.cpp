#include "main/code_02055b20.h"
#include "main/code_020b6508.h"
#include "main/code_0206fd84.h"
#include "main/code_02053f70.h"
#include "cpu_copy_fill_2.h"
#include "code_020c833c.h"

#pragma thumb off

// Advances the script by one call; returns which kind of change its last color, map or tile command made.
s32 AdvanceBgAnim(BgAnim *anim, s32 background, s32 vramOffset) {
    s32 changed = 0;
    s32 i;
    s32 j;
    if (anim->mScript == 0) {
        return 0;
    }
    anim->mRunFrames++;
    anim->mWaitTimer--;
    if (anim->mWaitTimer < 0) {
        for (i = 0; i < 100 && anim->mWaitTimer < 0; i++) {
            switch (anim->mCommand->mOpcode) {
                case BG_ANIM_WAIT:
                    anim->mWaitTimer = anim->mCommand->mAmount - 1;
                    anim->mCommand++;
                    break;

                case BG_ANIM_HOLD:
                    anim->mWaitTimer = 1;
                    break;

                case BG_ANIM_JUMP:
                    anim->mCommand += anim->mCommand->mAmount;
                    break;

                case BG_ANIM_ROTATE_UP: {
                    BgAnimCommand *q = anim->mCommand;
                    u16 *p = anim->mPalette + q->mPaletteRow * 16 + q->mFirstColor;
                    s32 n = q->mLastColor - q->mFirstColor;
                    u16 *e = p + n;
                    u16 t = *e;
                    while (e > p) {
                        *e = e[-1];
                        e--;
                    }

                    *p = t;
                    anim->mCommand++;
                    changed = BG_ANIM_PALETTE_CHANGED;
                    break;
                }

                case BG_ANIM_ROTATE_DOWN: {
                    BgAnimCommand *q = anim->mCommand;
                    u16 *p = anim->mPalette + q->mPaletteRow * 16 + q->mFirstColor;
                    s32 n = q->mLastColor - q->mFirstColor;
                    u16 *e = p + n;
                    u16 t = *p;
                    while (p < e) {
                        *p = p[1];
                        p++;
                    }

                    *e = t;
                    anim->mCommand++;
                    changed = BG_ANIM_PALETTE_CHANGED;
                    break;
                }

                case BG_ANIM_COPY_TILES:
                    if (background != -1) {
                        BgAnimCommand *q = anim->mCommand;
                        u16 v1 = q->mRectStart;
                        u16 v2 = q->mRectEnd;
                        u16 v3 = q->mDestPosition;
                        s32 e = v1 & 15;
                        s32 g = v2 & 15;
                        s32 h = v2 >> 4;
                        s32 k = v3 & 15;
                        s32 l = v3 >> 4;
                        s32 m = e;
                        s32 f = v1 >> 4;
                        s32 n;
                        u32 o;
                        s32 v;
                        s32 w;
                        s32 x;
                        s32 u;
                        u8 *y;
                        if (e > g) {
                            m = g;
                            g = e;
                        }
                        if (f > h) {
                            s32 z = f;
                            f = h;
                            h = z;
                        }
                        n = anim->mOriginX;
                        f -= anim->mOriginY;
                        g -= n;
                        m -= n;
                        x = anim->mTileBytes * (g - m + 1);
                        h -= anim->mOriginY;
                        o = h - f + 1;
                        v = anim->mSourceMaxX - n + 1;
                        for (u = 0; u < o; u++) {
                            w = anim->mTileBytes * (k + (l + u << 4));
                            y = anim->mChars + w;
                            MI_CpuCopy8(anim->mSourceChars + anim->mTileBytes * (v * (f + u) + m), y, x);
                            DC_FlushRange(y, x);
                            if (background == 2) {
                                QueueCallThreeArgs(gCallQueue, 64, (s32) y, vramOffset + w, x);
                            } else if (background == 3) {
                                QueueCallThreeArgs(gCallQueue, 65, (s32) y, vramOffset + w, x);
                            }
                        }
                    }
                    anim->mCommand++;
                    changed = BG_ANIM_CHARS_CHANGED;
                    break;

                case BG_ANIM_WRITE_MAP:
                    if (background != -1) {
                        BgAnimCommand *q;
                        u16 v1;
                        u16 v2;
                        u32 k;
                        u32 w;
                        u16 v3;
                        u16 v4;
                        s32 e;
                        s32 m;
                        s32 f;
                        s32 g;
                        s32 h;
                        u32 v;
                        u32 u;
                        u32 o;
                        u16 *y;
                        u16 *z;
                        q = anim->mCommand;
                        v3 = q->mDestPosition;
                        v1 = q->mRectStart;
                        e = v1 & 15;
                        m = e;
                        v2 = q->mRectEnd;
                        g = v2 & 15;
                        f = v1 >> 4;
                        v4 = q[1].mOpcode;
                        h = v2 >> 4;
                        if (e > g) {
                            m = g;
                            g = e;
                        }
                        if (f > h) {
                            s32 t = f;
                            f = h;
                            h = t;
                        }
                        v = g - m + 1;
                        o = h - f + 1;
                        for (u = 0; u < o; u++) {
                            k = f + u;
                            k = m + (k << 4);
                            j = anim->mMapWidth * (v4 + u);
                            y = anim->mScreenMap + j;
                            y += v3;
                            z = y;
                            for (w = 0; w < v; w++, z++) {
                                *z = k + w;
                            }

                            DC_FlushRange(y, v);
                        }
                    }
                    anim->mCommand += 2;
                    changed = BG_ANIM_MAP_CHANGED;
                    break;
            }
        }

        return changed;
    }
    return 0;
}

// Color range of the rotate commands and tile rectangle of the copy commands, over scripts 1 onward.
Unk02096248D ComputeBgAnimBounds(s32 scripts, s32 width, u32 tileBytes) {
    Unk02096248D bounds = gEmptyBgAnimBounds;
    BgAnimCommand **list = (BgAnimCommand **) scripts;
    s32 i;
    BgAnimCommand *command;
    if (list != NULL) {
        for (i = 1; (command = list[i]) != NULL; i++) {
            while (command != NULL) {
                switch (command->mOpcode) {
                    case BG_ANIM_WAIT:
                        command++;
                        break;
                    case BG_ANIM_HOLD:
                        command = NULL;
                        break;
                    case BG_ANIM_JUMP:
                        command = NULL;
                        break;
                    case BG_ANIM_ROTATE_UP: {
                        u16 x = command->mFirstColor + (command->mPaletteRow << 4);
                        u16 y = command->mLastColor - command->mFirstColor + x;
                        if (bounds.mUnk_00 == -1) {
                            bounds.mUnk_00 = x;
                            bounds.mUnk_02 = y;
                        } else {
                            if (bounds.mUnk_00 > x) {
                                bounds.mUnk_00 = x;
                            }
                            if (bounds.mUnk_02 < y) {
                                bounds.mUnk_02 = y;
                            }
                        }
                        command++;
                        break;
                    }
                    case BG_ANIM_ROTATE_DOWN: {
                        u16 x = command->mFirstColor + (command->mPaletteRow << 4);
                        u16 y = command->mLastColor - command->mFirstColor + x;
                        if (bounds.mUnk_00 == -1) {
                            bounds.mUnk_00 = x;
                            bounds.mUnk_02 = y;
                        } else {
                            if (bounds.mUnk_00 > x) {
                                bounds.mUnk_00 = x;
                            }
                            if (bounds.mUnk_02 < y) {
                                bounds.mUnk_02 = y;
                            }
                        }
                        command++;
                        break;
                    }
                    case BG_ANIM_COPY_TILES: {
                        u16 x = command->mRectStart;
                        u16 y = command->mRectEnd;
                        s32 e = x & 15;
                        s32 f = x >> 4;
                        s32 g = y & 15;
                        s32 h = y >> 4;
                        if (bounds.mUnk_0c[0] == -1) {
                            bounds.mUnk_0c[0] = e;
                            bounds.mUnk_0c[1] = f;
                            bounds.mUnk_0c[2] = g;
                            bounds.mUnk_0c[3] = h;
                        } else {
                            if (bounds.mUnk_0c[0] > e) {
                                bounds.mUnk_0c[0] = e;
                            }
                            if (bounds.mUnk_0c[1] > f) {
                                bounds.mUnk_0c[1] = f;
                            }
                            if (bounds.mUnk_0c[2] < g) {
                                bounds.mUnk_0c[2] = g;
                            }
                            if (bounds.mUnk_0c[3] < h) {
                                bounds.mUnk_0c[3] = h;
                            }
                        }
                        command++;
                        break;
                    }
                    case BG_ANIM_WRITE_MAP:
                        command += 2;
                        break;
                }
            }
        }
    }
    return bounds;
}

const Unk02096248D gEmptyBgAnimBounds = {{{-1, -1}}, {{-1, -1, -1, -1}}, {{-1, -1, -1, -1}}};
