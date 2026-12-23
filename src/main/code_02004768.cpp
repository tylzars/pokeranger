#include "main/code_02004768.h"
#include "main/code_020051a8.h"
#include "main/code_020054e0.h"
#include "main/code_0209b2f0.h"
#include "fixed_vector_math_4.h"
#include "fixed_vector_math.h"
#include "main/code_02004238.h"
#include "main/code_02004f54.h"
#include "main/code_020050cc.h"
#include "main/code_020075cc.h"
#include "main/code_01ff8000.h"
#include "main/code_0206a390.h"
#include "main/code_0206efd8.h"
#include "main/code_0206eb40.h"
#include "main/code_0205611c.h"
#include "main/code_020b11c4.h"
#include "main/code_02002e6c.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_0209b0fc.h"
#include "main/code_02002398.h"

#pragma thumb on

void UnkStruct_02007bc4::SetDamageFlash(s32 isOn) {
    if (isOn) {
        if ((mUnk_41c & 0x1000) == 0) {
            mUnk_41c |= 0x1000;
            mUnk_44a = 0;
        }
    } else {
        mUnk_41c &= ~0x1000;
    }
}

enum Unk02004a24A { Unk02004a24A_0 };

static inline u16 MultiplyColors(s32 first, s32 second) {
    StartDivide((first & 31) * (second & 31), 31);
    Unk02004a24A greenProduct = (Unk02004a24A) (((first & 0x3e0) >> 5) * ((second & 0x3e0) >> 5));
    s32 red = GetDivideQuotient();
    StartDivide(greenProduct, 31);
    Unk02004a24A blueProduct = (Unk02004a24A) (((first & 0x7c00) >> 10) * ((second & 0x7c00) >> 10));
    s32 green = GetDivideQuotient();
    s32 blue = FX_DivS32(blueProduct, 31);
    return (blue << 10) | (red | green << 5);
}

void UpdateCharacterTintAndEffects(UnkStruct_02007bc4 *character) {
    u16 frame;
    u16 elapsed;
    Vec3 offset;
    Vec3 pos;
    Vec3 emitOffset;
    Vec3 emitPos;
    Unk0206a318C handle;
    Unk0206a318C handle2;
    s32 p;
    s32 color;
    s32 m;
    u8 alpha;
    u8 isHidden;
    UpdateCharacterInView((Character *) character);
    character->mUnk_40c = 0;
    character->mUnk_40e = 0x7fff;
    if ((character->mCharacterFlags & 0x10000) == 0) {
        color = GetMapTintColor0(&character->mMap);
        character->mUnk_40e = MultiplyColors(character->mUnk_40e, color);
    }
    if ((character->mCharacterFlags & 0x20000) == 0) {
        color = GetMapTintColor3(&character->mMap);
        character->mUnk_40e = MultiplyColors(character->mUnk_40e, color);
    }
    character->mUnk_410 = 0;
    character->mUnk_412 = 0;
    alpha = 0;
    m = character->mUnk_41c;
    if ((m & 8) != 0) {
        character->mUnk_448++;
        character->mUnk_410 = 0x5014;
        frame = data_020f1880;
        if (frame > 30) {
            elapsed = frame - 30;
            if (elapsed <= 60) {
                alpha = (elapsed * 30) / 60;
            } else {
                elapsed = frame - 90;
                if (elapsed <= 5) {
                    alpha = 30;
                } else {
                    elapsed = frame - 95;
                    if (elapsed <= 60) {
                        alpha = 30 - (elapsed * 30) / 60;
                    }
                }
            }
        }
        character->mUnk_412 = alpha;
    } else if ((m & 4) != 0) {
        if (character->mUnk_448 == 120) {
            SetCondition8EffectHold(character, 1);
        } else {
            p = character->mUnk_448 % 120;
            if (p == 0) {
                StartColorFade(&character->mUnk_420, 0x5014, 31, 60);
            } else if (p == 60) {
                StartColorFade(&character->mUnk_420, 0x5014, 0, 60);
            }
            AdvanceColorFade(&character->mUnk_420);
            character->mUnk_448++;
            character->mUnk_410 = character->mUnk_420.mEndColor;
            character->mUnk_412 = character->mUnk_420.mAlpha;
        }
    }
    if ((character->mUnk_41c & 0xc) > 0 && (character->mUnk_448 & 31) == 0 && character->mUnk_44b == 0) {
        offset = character->vfunc_124();
        pos = *character->vfunc_130();
        AddToVec(&pos, &offset);
        SetEffectHandle(&handle, SpawnEffect(&character->mMap->mEffectMgr, 0x7d, (Pokemon *) character, &pos, NULL,
                                             NULL, 0xffff, 0, 0, 6));
        character->mUnk_44c.mUnk_00 = handle.mUnk_00;
        character->mUnk_44c.mUnk_04 = handle.mUnk_04;
    }
    m = character->mUnk_41c;
    if ((m & 0x200) != 0) {
        character->mUnk_449++;
    } else if ((m & 0x100) != 0) {
        character->mUnk_449++;
        if (character->mUnk_449 == 120) {
            SetCondition4EffectHold(character, 1);
        }
    }
    if ((character->mUnk_41c & 0x300) > 0) {
        if (IsEffectAlive(&character->mUnk_454) == 0) {
            if (character->mUnk_44b == 0) {
                emitOffset = character->vfunc_124();
                emitPos = *character->vfunc_130();
                SetEffectHandle(&handle2, SpawnEffect(&character->mMap->mEffectMgr, 0x7e, (Pokemon *) character,
                                                      &emitPos, NULL, &emitOffset, 0xffff, 0, 0, 6));
                character->mUnk_454.mUnk_00 = handle2.mUnk_00;
                character->mUnk_454.mUnk_04 = handle2.mUnk_04;
            }
        } else {
            SetEffectOffset(&character->mUnk_454, &(const Vec3 &) character->vfunc_124());
        }
    }
    if ((character->mUnk_41c & 0x1000) != 0) {
        if (character->mUnk_44a == 0x20) {
            character->SetDamageFlash(FALSE);
        } else {
            p = character->mUnk_44a % 16;
            if (p == 0) {
                StartColorFade(&character->mUnk_434, 31, 31, 8);
            } else if (p == 8) {
                StartColorFade(&character->mUnk_434, 31, 0, 8);
            }
            AdvanceColorFade(&character->mUnk_434);
            character->mUnk_44a++;
            character->mUnk_410 = character->mUnk_434.mEndColor;
            character->mUnk_412 = character->mUnk_434.mAlpha;
        }
    }
    if (character->mUnk_44b != ((character->mCharacterFlags & 0xe000) != 0)) {
        character->mUnk_44b = (character->mCharacterFlags & 0xe000) != 0;
        isHidden = character->mUnk_44b;
        SetEffectHidden(&character->mUnk_44c, isHidden);
        SetEffectHidden(&character->mUnk_454, isHidden);
    }
}

void UpdateCharacterVelocity(UnkStruct_02007bc4 *character) {
    s32 speed;
    s32 value;
    s32 heading;
    character->mUnk_3b4.x = character->mUnk_3b4.y = character->mUnk_3b4.z = 0;
    if (*(s32 *) &character->mControl != 0) {
        character->mControl->func_v2(character);
        character->mUnk_3fc = character->mControl->func_v3();
        character->mUnk_400 = character->mControl->func_v4();
    } else if (character->vfunc_18c() == 0xff && (*(s32 *) &character->mUnk_474 != 0 || character->mUnk_468 != 0)) {
        if (character->mUnk_474 != NULL) {
            SetThreadOwnerAndExec(character->mUnk_474, character);
            character->mUnk_3fc = character->mUnk_474->mUnk_168;
            character->mUnk_400 = character->mUnk_474->mUnk_16c;
        } else if (character->mUnk_468 != NULL) {
            character->mUnk_468->func_v2(character);
            character->mUnk_3fc = character->mUnk_468->func_v3();
            character->mUnk_400 = character->mUnk_468->func_v4();
        } else {
            character->mUnk_3fc = character->mUnk_400 = 0;
        }
    } else {
        character->vfunc_100();
    }
    if (character->mUnk_3fc != 0 || character->mUnk_400 != 0) {
        if ((character->mCharacterFlags & 0x1000) != 0) {
            TurnCharacterTowardHeading(character, character->func_020051a8());
        }
        speed = (s32) (((s64) character->mUnk_3d0 * character->mUnk_3e0 + 0x800) >> 12);
        heading = character->mCharacterHeading;
        if (heading >= 0) {
            value = gSinCosTable[(((heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            value = -gSinCosTable[(((-heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        character->mUnk_3b4.x = -(value * speed) >> 12;
        character->mUnk_3b4.y = 0;
        speed = (s32) (((s64) character->mUnk_3d0 * character->mUnk_3e0 + 0x800) >> 12);
        heading = character->mCharacterHeading;
        if (heading < 0) {
            heading = -heading;
        }
        value = gSinCosTable[(((heading << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
        character->mUnk_3b4.z = -(value * speed) >> 12;
    }
    value = VEC_Mag(&character->mUnk_3b4);
    if (value > character->mUnk_3d4) {
        VEC_Normalize(&character->mUnk_3b4, &character->mUnk_3b4);
        character->mUnk_3b4.x = (s32) (((s64) character->mUnk_3b4.x * character->mUnk_3d4 + 0x800) >> 12);
        character->mUnk_3b4.y = (s32) (((s64) character->mUnk_3b4.y * character->mUnk_3d4 + 0x800) >> 12);
        character->mUnk_3b4.z = (s32) (((s64) character->mUnk_3b4.z * character->mUnk_3d4 + 0x800) >> 12);
    } else if (value < character->mUnk_3d8) {
        character->mUnk_3b4.x = character->mUnk_3b4.y = character->mUnk_3b4.z = 0;
    }
    character->mUnk_3f0 = 0;
}
