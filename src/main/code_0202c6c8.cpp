#include "main/code_0202c6c8.h"
#include "main/code_0202c42c.h"
#include "main/code_02045564.h"
#include "main/code_02003260.h"
#include "main/code_02008c90.h"
#include "fixed_vector_math_4.h"
#include "registers.h"
#include "main/code_02044bd4.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02002398.h"
#include "main/code_02001afc.h"
#include "itcm/code_01ffa148.h"
#include "main/code_0202df28.h"
#include "main/code_020452a0.h"
#include "main/code_02045384.h"

#pragma thumb off

void Pokemon::func_0200465c() {
    UnkStruct_020346f0 *pokemon = (UnkStruct_020346f0 *) this;
    Vec3 *pos;
    if ((pokemon->mUnk_2bf & 1) == 0) {
        Character::func_0200465c();
        pokemon->mUnk_627 = 0;
        return;
    }
    if (pokemon->mUnk_623 != 0 || pokemon->mUsesFlyingCollision != 0) {
        pokemon->mUnk_2fc.mCollisionMask.mCollision = 0x20000002;
    } else {
        pokemon->mUnk_2fc.mCollisionMask.mCollision = 0x20000096;
    }
    pos = pokemon->vfunc_76();
    pokemon->mUnk_390.x = pos->x;
    pokemon->mUnk_390.y = pos->y;
    pokemon->mUnk_390.z = pos->z;
    Vec3 current = *pokemon->vfunc_76();
    Vec3 next;
    VEC_Add(&current, &pokemon->mUnk_3b4, &next);
    VEC_Add(&next, &pokemon->mUnk_370, &next);
    pokemon->mUnk_370.x = pokemon->mUnk_370.y = pokemon->mUnk_370.z = 0;
    pokemon->mUnk_627 = MoveAndSlideAlongWalls(&pokemon->mUnk_2fc, &current, &next, &next);
    pokemon->vfunc_74(next);
}

void UpdatePokemonList(PokemonList *list) {
    UnkStruct_020346f0 *object;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        object->vfunc_43();
        if (object->mSegmentChain != NULL) {
            AdvanceSegmentChain(object->mSegmentChain);
        }
    }
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        CollidePokemonWithHitAreas(object);
    }
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        object->vfunc_66();
    }
    ResetFollowersOnPartyChange(list);
    UpdateDiscLatch(list);
    list->mUpdateCount++;
}

void AnimatePokemonList(PokemonList *list) {
    UnkStruct_020346f0 *object;
    s32 partArg = 0;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        object->vfunc_69();
        if (object->mSegmentChain != NULL) {
            AnimateSegmentChain((SegmentChainView *) object->mSegmentChain, partArg);
        }
    }
}

void UpdatePokemonMovement(PokemonList *list) {
    UnkStruct_020346f0 *object;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        object->vfunc_67();
    }
}

void PlacePokemonSprites(PokemonList *list) {
    UnkStruct_020346f0 *object;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        object->vfunc_68();
    }
}

void DrawPokemonList(PokemonList *list) {
    UnkStruct_020346f0 *object;
    reg_G3_LIGHT_VECTOR = 0x200;
    reg_G3_LIGHT_COLOR = 0x7fff;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        object->vfunc_70();
        if (object->mSegmentChain != NULL) {
            DrawSegmentChain(object->mSegmentChain);
        }
    }
}

void DrawFlaggedPokemon(PokemonList *list) {
    UnkStruct_020346f0 *object;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        if (object->mUnk_418 & 0x100000) {
            object->vfunc_70();
            if (object->mSegmentChain != NULL) {
                DrawSegmentChain(object->mSegmentChain);
            }
        }
    }
}

void DrawPokemonDiscs(PokemonList *list) {
    UnkStruct_020346f0 *object;
    reg_G3_LIGHT_VECTOR = 0x200;
    reg_G3_LIGHT_COLOR = 0x7fff;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        func_01ffb280(object);
    }
}

void DrawPokemonShadows(PokemonList *list) {
    UnkStruct_020346f0 *object;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        func_01ffb1d4(object);
    }
}

BOOL IsOnlyKind3Active(PokemonList *list) {
    UnkStruct_020346f0 *object;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        if (object->mKind != 3 && (object->mUnk_418 & 0x10)) {
            return FALSE;
        }
    }
    return TRUE;
}

// Holds the latch for 30 calls, counting the last one where a kind 2 object shows its disc.
void UpdateDiscLatch(PokemonList *list) {
    BOOL discShown = FALSE;
    UnkStruct_020346f0 *object;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        if ((object->mUnk_418 & 0x10) && object->mKind == 2 && object->mUnk_637 != 0) {
            discShown = TRUE;
        }
    }
    if (discShown) {
        list->mDiscHoldTimer = 30;
    }
    if (list->mDiscHoldTimer > 0) {
        list->mDiscHoldTimer--;
        list->mDiscLatch = 1;
    } else {
        list->mDiscLatch = 0;
    }
}

void ResetFollowersOnPartyChange(PokemonList *list) {
    UnkStruct_020346f0 *object;
    u32 memberCount = gGameData->mParties[0].mMemberCount;
    if (list->mPrevMemberCount == memberCount) {
        return;
    }
    list->mPrevMemberCount = memberCount;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        if (object->mUnk_418 & 0x10) {
            if (object->mKind == 1) {
                object->mUnk_664 = 0;
                object->mUnk_663 = 0;
            }
        }
    }
}
