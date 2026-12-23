#include "main/code_020921a4.h"
#include "main/code_02091280.h"
#include "main/code_020346f0.h"
#include "main/code_02007010.h"
#include "main/code_02006fc8.h"
#include "main/code_020071b0.h"
#include "main/code_02044b28.h"
#include "main/code_02045384.h"
#include "main/code_02045564.h"
#include "main/code_020b11c4.h"
#include "fixed_vector_math.h"
#include "main/code_01ff8000.h"
#include "main/code_020020d4.h"
#include "main/code_02064a28.h"
#include "main/code_020654c4.h"
#include "main/code_02065610.h"
#include "main/code_02048acc.h"
#include "main/code_02003260.h"
#include "main/code_020935ec.h"
#include "main/code_020651f8.h"
#include "main/code_02002398.h"
#include "main/code_0200568c.h"
#include "itcm/code_01ffe930.h"
#include "main/code_020951d8.h"
#include "main/code_020043d8.h"
#include "main/code_020043f4.h"
#include "main/code_02006fc0.h"
#include "main/code_02090a0c.h"
#include "main/code_02044bd4.h"
#include "main/code_0206fd84.h"

#pragma thumb off

static inline BOOL IsOneShotYakumonoAction(s32 actionId) {
    if (actionId == 3 || actionId == 4 || actionId == 5 || actionId == 6 || actionId == 7 || actionId == 19 ||
        actionId == 21 || actionId == 27 || actionId == 25 || actionId == 24 || actionId == 30 || actionId == 28) {
        return TRUE;
    }
    return FALSE;
}

void CheckYakumonoHits(Yakumono *yakumono) {
    HitAreaList *list;
    HitArea *area;
    Character *none;
    if ((yakumono->mCharacterFlags & (CHARACTER_FLAG_NEAR_VIEW | CHARACTER_FLAG_ALWAYS_UPDATE)) == 0) {
        return;
    }
    if (yakumono->mHitEnabled == FALSE) {
        return;
    }
    list = &gMapMgr->mCurrentMap->mHitAreas.mActiveList;
    if (list == NULL) {
        return;
    }
    none = NULL;
    for (area = list->mHead; area != NULL; area = GetNextHitArea(area)) {
        if ((area->mFlags & HIT_AREA_FLAG_ENABLED) != 0) {
            if ((area->mTargetMask & 8) != 0) {
                if (area->mOwner.GetCharacter() != yakumono) {
                    CollCommon &coll = *yakumono;
                    RefreshCollisionShape(coll);
                    if (DoShapesOverlap(area, &yakumono->CollCommon::mShape) != FALSE) {
                        CallOwnerOnHit(area, yakumono);
                        yakumono->ApplyHitArea(area);
                    }
                }
            }
        }
    }
}

// Advances the pictures of a map object and moves a finished one-time action on to what follows it.
void Yakumono::UpdateAnim() {
    // Some objects hold still while they rest out of view.
    if (mListEntry != NULL && mListEntry->mAnimInViewOnly != 0 && mState == YAKUMONO_STATE_REST &&
        IsInView() == FALSE) {
        return;
    }
    if (mObjDescs[mAnimation] == NULL) {
        return;
    }
    Character::UpdateAnim();
    if (mSecondBillboard != NULL && (mCharacterFlags & CHARACTER_FLAG_ANIM_ADVANCES) != 0) {
        AdvanceBillboardAnim(mSecondBillboard);
    }
    if (mSegmentChain != NULL) {
        AnimateSegmentChain(mSegmentChain, 0);
    }
    AdvanceYakumonoExtras(this);
    if (IsOneShotYakumonoAction(mActionId) != FALSE) {
        if (IsAnimEnding(&mAnim, Billboard::mData) != FALSE) {
            mAnim.mFlags |= ANIM_FLAG_PAUSED;
        }
        if (IsYakumonoSecondAnimDone(this) == FALSE) {
            return;
        }
        if (mActionId == 27) {
            SetYakumonoAction(this, 23);
        } else if (mActionId == 24) {
            SetYakumonoAction(this, 26);
        } else if (mActionId == 30) {
            SetYakumonoAction(this, 23);
        } else if (mActionId == 28) {
            SetYakumonoAction(this, 29);
        } else {
            SetYakumonoSecondAnimPaused(this, TRUE);
        }
    } else {
        if ((u32) (mActionId - 8) > 1) {
            return;
        }
        mAnim.mFlags |= ANIM_FLAG_PAUSED;
        SetYakumonoSecondAnimPaused(this, TRUE);
    }
}

static inline u16 MultiplyYakumonoColors(s32 color, s32 color2) {
    StartDivide((color & 31) * (color2 & 31), 31);
    EnumInt green = (EnumInt) (((color & 0x3e0) >> 5) * ((color2 & 0x3e0) >> 5));
    s32 red = GetDivideQuotient();
    StartDivide(green, 31);
    EnumInt blue = (EnumInt) (((color & 0x7c00) >> 10) * ((color2 & 0x7c00) >> 10));
    s32 greenOut = GetDivideQuotient();
    s32 blueOut = FX_DivS32(blue, 31);
    return (blueOut << 10) | (red | greenOut << 5);
}

static inline void SetBillboardWhiteWeights(Billboard *billboard, u16 color) {
    billboard->mPaletteBlend.mWhiteWeights = color;
    billboard->mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
}

static inline void SetBillboardTint(Billboard *billboard, u16 value, u8 value2) {
    billboard->mPaletteBlend.mTintColor = value;
    billboard->mPaletteBlend.mTintWeight = value2;
    billboard->mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
}

static inline u16 AddColors(s32 color, s32 color2) {
    s32 red = color & 31;
    s32 green = (color & 0x3e0) >> 5;
    s32 blue = (color & 0x7c00) >> 10;
    s32 red2 = color2 & 31;
    s32 green2 = (color2 & 0x3e0) >> 5;
    s32 blue2 = (color2 & 0x7c00) >> 10;
    red += red2;
    if (red > 31) {
        red = 31;
    }
    green += green2;
    if (green > 31) {
        green = 31;
    }
    blue += blue2;
    if (blue > 31) {
        blue = 31;
    }
    return red | (green << 5) | (blue << 10);
}

// Draws a field object with its colour, fade and offset effects, depth order and segments.
void Yakumono::DrawCharacter() {
    s32 alpha;
    u32 i;
    if (IsInView() == FALSE) {
        SetBillboardPosition(*this, *GetPosition());
        return;
    }
    if ((mCharacterFlags & CHARACTER_FLAGS_HIDDEN) == 0) {
        if (mDrawDesc != NULL) {
            u16 color;
            u16 vertexColor;
            u8 value;
            s16 clipHeight;
            s32 baseColor = mColorOffset;
            s32 tint = mCommandRunner.mAddColorFade.mColor;
            color = AddColors(baseColor, tint);
            Billboard::mPaletteBlend.mWhiteWeights = color;
            mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
            if (mSecondBillboard != NULL) {
                SetBillboardWhiteWeights(mSecondBillboard, color);
            }
            s32 vertexBase = mVertexColor;
            s32 vertexTint = mCommandRunner.mMultiplyColorFade.mColor;
            vertexColor = MultiplyYakumonoColors(vertexBase, vertexTint);
            SetBillboardColor(*this, vertexColor);
            if (mSecondBillboard != NULL) {
                SetBillboardColor(*mSecondBillboard, vertexColor);
            }
            color = mTintColor;
            value = mTintAlpha;
            Billboard::mPaletteBlend.mTintColor = color;
            Billboard::mPaletteBlend.mTintWeight = value;
            mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
            if (mSecondBillboard != NULL) {
                SetBillboardTint(mSecondBillboard, color, value);
            }
            // Opacity is the script's level out of 30, scaled by the object's own.
            mAlpha = (((mCommandRunner.mAlphaLevel << 8) / 30) * mDrawDesc->mAlpha) >> 8;
            clipHeight = mCommandRunner.mClipHeight;
            if (clipHeight == 0) {
                mDrawFlags &= ~BILLBOARD_FLAG_CLIPPED;
            } else {
                mDrawFlags |= BILLBOARD_FLAG_CLIPPED;
                mClipHeight = clipHeight;
            }
            Vec3 pos = *GetPosition();
            pos.x += mDrawDesc->mOffsetX << 9;
            pos.z -= mDrawDesc->mOffsetZ << 9;
            pos.x += mShakeX;
            pos.z += mShakeZ;
            pos.x += mCommandRunner.mOffsetX << 9;
            pos.y += (mCommandRunner.mOffsetY - clipHeight) << 9;
            SetBillboardPosition(*this, pos);
            if (mSecondBillboard != NULL) {
                SetBillboardPosition(*mSecondBillboard, pos);
            }
            alpha = mAlpha;
            if (mSegmentChain != NULL) {
                if (IsYakumonoPointHidden(this, GetPosition()) != FALSE) {
                    alpha = 0;
                }
            }
            if (alpha > 0) {
                SetZSortPolygonAttr(*this, 0, 0, 3, 1, alpha, 0);
                if (mSecondBillboard != NULL) {
                    SetZSortPolygonAttr(*mSecondBillboard, 0, 0, 3, 1, alpha, 0);
                }
                // Some objects sort as if far behind or far in front of where they stand.
                if (mDrawDesc->mSortMode == YAKUMONO_SORT_BY_Z) {
                    DrawOrAddZSort(*this, pos.z, 3);
                    if (mSecondBillboard != NULL) {
                        DrawOrAddZSort(*mSecondBillboard, pos.z, 3);
                    }
                } else if (mDrawDesc->mSortMode == YAKUMONO_SORT_Z_MINUS) {
                    DrawOrAddZSort(*this, pos.z - 0x1f4000, 3);
                    if (mSecondBillboard != NULL) {
                        DrawOrAddZSort(*mSecondBillboard, pos.z - 0x1f4000, 3);
                    }
                } else if (mDrawDesc->mSortMode == YAKUMONO_SORT_Z_PLUS) {
                    DrawOrAddZSort(*this, pos.z + 0x1f4000, 3);
                    if (mSecondBillboard != NULL) {
                        DrawOrAddZSort(*mSecondBillboard, pos.z + 0x1f4000, 3);
                    }
                }
            }
            if (mSegmentChain != NULL) {
                for (i = 0; i < mSegmentChain->mData->mSegmentCount; i++) {
                    Vec3 *segmentPos = GetSegmentPosition(mSegmentChain, i);
                    if (segmentPos != NULL) {
                        BOOL hidden = IsYakumonoPointHidden(this, segmentPos);
                        if (mSegmentChain->mData != NULL && i <= mSegmentChain->mData->mSegmentCount) {
                            Billboard *billboard = mSegmentChain->mSegments[i].mBillboard;
                            if (hidden != FALSE) {
                                billboard->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
                            } else {
                                billboard->mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
                            }
                        }
                    }
                }
                DrawSegmentChain(mSegmentChain);
            }
        }
        SetYakumonoEffectsHidden(&mCommandRunner, FALSE);
    } else {
        SetYakumonoEffectsHidden(&mCommandRunner, TRUE);
    }
}
#pragma thumb on

#pragma thumb off

// draws the billboard four times around its place with the given palette
void DrawBillboardOutline(Billboard *billboard, s32 outlinePalette, s32 offset) {
    u16 oldColor;
    billboard->mPaletteOverride = outlinePalette;
    Vec3 center = billboard->mBillboardPos;
    Vec3 shifted = center;
    oldColor = GetBillboardColor(*billboard);
    SetBillboardColor(*billboard, COLOR15_WHITE);
    shifted.x += offset;
    SetBillboardPosition(*billboard, shifted);
    billboard->Billboard::Draw();
    shifted.x = center.x;
    shifted.y = center.y;
    shifted.z = center.z;
    shifted.y += offset;
    SetBillboardPosition(*billboard, shifted);
    billboard->Billboard::Draw();
    shifted.x = center.x;
    shifted.y = center.y;
    shifted.z = center.z;
    shifted.x -= offset;
    SetBillboardPosition(*billboard, shifted);
    billboard->Billboard::Draw();
    shifted.x = center.x;
    shifted.y = center.y;
    shifted.z = center.z;
    shifted.y -= offset;
    SetBillboardPosition(*billboard, shifted);
    billboard->Billboard::Draw();
    SetBillboardColor(*billboard, oldColor);
    billboard->mPaletteOverride = 0;
    SetBillboardPosition(*billboard, center);
}

void Yakumono::Draw() {
    s32 outlinePalette;
    s32 i;
    BOOL outlineExtras;
    DrawYakumonoExtras(this);
    Character::Draw();
    if ((mCharacterFlags & CHARACTER_FLAGS_OUTLINES) == 0) {
        return;
    }
    outlinePalette = GetCharacterOutlinePalette(this);
    if (outlinePalette == 0) {
        return;
    }
    if (mSecondBillboard != NULL) {
        DrawBillboardOutline(mSecondBillboard, outlinePalette, mOutlineOffset);
    }
    outlineExtras = FALSE;
    if (mListEntry != NULL) {
        if (mListEntry->mExtraKind == 1) {
            outlineExtras = TRUE;
        }
    }
    if (outlineExtras == FALSE) {
        return;
    }
    for (i = 0; i < 3; i++) {
        if (mScatterBillboards[i] != 0) {
            DrawBillboardOutline(mScatterBillboards[i], outlinePalette, mOutlineOffset);
        }
    }
}

void DrawYakumonoShadow(Yakumono *yakumono) {
    s32 alpha;
    s32 shadowAlpha;
    if (yakumono->IsInView() != FALSE) {
        if ((yakumono->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) == 0) {
            Vec3 ground = *yakumono->GetPosition();
            ground.y = 0;
            if (yakumono->mDrawDesc != NULL) {
                ground.x += yakumono->mDrawDesc->mShadowOffsetX << 9;
                ground.z -= yakumono->mDrawDesc->mShadowOffsetZ << 9;
            }
            yakumono->mShadow.mPosition = ground;
            alpha = yakumono->mCommandRunner.mAlphaLevel;
            shadowAlpha = (alpha - 1) * ((GetShadowFullAlpha(&yakumono->mShadow) - 1) * 10000) / 29 / 10000 + 1;
            if (shadowAlpha > 30) {
                shadowAlpha = 30;
            } else if (shadowAlpha < 1) {
                shadowAlpha = 1;
            }
            yakumono->mShadow.mAlpha = shadowAlpha;
            DrawShadowQuad(&yakumono->mShadow);
            SetYakumonoEffectsHidden(&yakumono->mCommandRunner, FALSE);
        } else {
            SetYakumonoEffectsHidden(&yakumono->mCommandRunner, TRUE);
        }
    }
}

YakumonoReaction *FindYakumonoEntryById(Yakumono *yakumono, s32 entryId) {
    s32 i;
    YakumonoRequirement *requirement;
    s32 j;
    if (yakumono->mYakumonoData != NULL && yakumono->mListEntry != NULL) {
        for (i = 0; i < 4; i++) {
            requirement = &(*(YakumonoRow **) &yakumono->mYakumonoData)->mRequirements[i];
            for (j = 0; j < 4; j++) {
                if (entryId == requirement->mRequiredAmounts[j].mId) {
                    return &yakumono->mListEntry->mReactions[i];
                }
            }
        }
    }
    return NULL;
}

s32 Yakumono::CheckRequirement(s32 entryId, u32 amount, s32 includeSingle) {
    s32 result = -1;
    s32 i;
    if (mState != YAKUMONO_STATE_REST) {
        return -1;
    }
    if (entryId == 0) {
        return -1;
    }
    YakumonoRow *data = mYakumonoData;
    if (data != NULL && mListEntry != NULL) {
        for (i = 0; i < 4; i++) {
            YakumonoRequirement *group = &data->mRequirements[i];
            s32 j;
            for (j = 0; j < 4; j++) {
                if (entryId == group->mRequiredAmounts[j].mId) {
                    if (amount >= group->mRequiredAmounts[j].mAmount) {
                        if (group->mAccumulates != FALSE || includeSingle == TRUE) {
                            return 1;
                        }
                    }
                    result = 0;
                }
            }
        }
    }
    return result;
}
#pragma thumb on
