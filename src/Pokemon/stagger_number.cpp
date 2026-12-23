#include "Pokemon/stagger_number.h"
#include "Pokemon/waza_icon_count.h"
#include "Pokemon/segment_chain.h"
#include "Character/character_mgr.h"
#include "Player/player.h"
#include "fixed_vector_operations.h"
#include "registers.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Character/character.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Sprite/capture_and_obj_draw.h"
#include "Pokemon/pokemon_hit_and_talk.h"
#include "Pokemon/pokemon.h"

#pragma thumb off

void Pokemon::UpdateMovement() {
    Pokemon *pokemon = this;
    Vec3 *pos;
    if ((pokemon->mFlags & COLLISION_FLAG_ENABLED) == 0) {
        Character::UpdateMovement();
        pokemon->mHitWall = 0;
        return;
    }
    if (pokemon->mFlying != 0 || pokemon->mUsesFlyingCollision != 0) {
        pokemon->mCollisionMask.mCollision = 0x20000002;
    } else {
        pokemon->mCollisionMask.mCollision = 0x20000096;
    }
    pos = pokemon->GetPosition();
    pokemon->mPrevPos.x = pos->x;
    pokemon->mPrevPos.y = pos->y;
    pokemon->mPrevPos.z = pos->z;
    Vec3 current = *pokemon->GetPosition();
    Vec3 next;
    VEC_Add(&current, &pokemon->mCharacterVelocity, &next);
    VEC_Add(&next, &pokemon->mCollisionPush, &next);
    pokemon->mCollisionPush.x = pokemon->mCollisionPush.y = pokemon->mCollisionPush.z = 0;
    pokemon->mHitWall = MoveAndSlideAlongWalls(*pokemon, &current, &next, &next);
    pokemon->SetPosition(&next);
}

void UpdatePokemonList(PokemonList *list) {
    Pokemon *object;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        object->UpdateCurrentState();
        if (object->mSegmentChain != NULL) {
            AdvanceSegmentChain(object->mSegmentChain);
        }
    }
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        CollidePokemonWithHitAreas(object);
    }
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        object->UpdateCollisionPosition();
    }
    ResetFollowersOnPartyChange(list);
    UpdateDiscLatch(list);
    list->mUpdateCount++;
}

void AnimatePokemonList(PokemonList *list) {
    Pokemon *object;
    s32 partArg = 0;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        object->UpdateAnim();
        if (object->mSegmentChain != NULL) {
            AnimateSegmentChain(object->mSegmentChain, partArg);
        }
    }
}

void UpdatePokemonMovement(PokemonList *list) {
    Pokemon *object;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        object->UpdateMovement();
    }
}

void PlacePokemonSprites(PokemonList *list) {
    Pokemon *object;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        object->UpdateBillboardPosition();
    }
}

void DrawPokemonList(PokemonList *list) {
    Pokemon *object;
    reg_G3_LIGHT_VECTOR = 0x200;
    reg_G3_LIGHT_COLOR = 0x7fff;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        object->DrawCharacter();
        if (object->mSegmentChain != NULL) {
            DrawSegmentChain(object->mSegmentChain);
        }
    }
}

void DrawFlaggedPokemon(PokemonList *list) {
    Pokemon *object;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        if (object->mCharacterFlags & CHARACTER_FLAG_DRAW_OVER_COVER) {
            object->DrawCharacter();
            if (object->mSegmentChain != NULL) {
                DrawSegmentChain(object->mSegmentChain);
            }
        }
    }
}

void DrawPokemonDiscs(PokemonList *list) {
    Pokemon *object;
    reg_G3_LIGHT_VECTOR = 0x200;
    reg_G3_LIGHT_COLOR = 0x7fff;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        DrawPokemonDisc(object);
    }
}

void DrawPokemonShadows(PokemonList *list) {
    Pokemon *object;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        DrawPokemonShadow(object);
    }
}

BOOL IsOnlyAssistActive(PokemonList *list) {
    Pokemon *object;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        if (object->mKind != POKEMON_KIND_ASSIST && (object->mCharacterFlags & CHARACTER_FLAG_IN_PLAY)) {
            return FALSE;
        }
    }
    return TRUE;
}

// Holds the latch for 30 calls, counting the last one where a kind 2 object shows its disc.
void UpdateDiscLatch(PokemonList *list) {
    BOOL discShown = FALSE;
    Pokemon *object;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        if ((object->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) && object->mKind == POKEMON_KIND_CAPTURE &&
            object->mCaptureRingVisible != 0) {
            discShown = TRUE;
        }
    }
    if (discShown) {
        list->mDiscHoldTimer = 30;
    }
    if (list->mDiscHoldTimer > 0) {
        list->mDiscHoldTimer--;
        list->mDiscLatch = TRUE;
    } else {
        list->mDiscLatch = FALSE;
    }
}

void ResetFollowersOnPartyChange(PokemonList *list) {
    Pokemon *object;
    u32 memberCount = gGameData->mParties[0].mMemberCount;
    if (list->mPrevMemberCount == memberCount) {
        return;
    }
    list->mPrevMemberCount = memberCount;
    for (object = list->mFirst; object != NULL; object = object->mNext) {
        if (object->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) {
            if (object->mKind == POKEMON_KIND_FOLLOWER) {
                object->mUnk_664 = 0;
                object->mFollowPointPicked = 0;
            }
        }
    }
}

// Hands out numbers so that odd and even holders stay balanced.
s32 AllocStaggerNumber(PokemonList *list) {
    s32 *numberPtr = &list->mLastStaggerNumber;
    list->mLastStaggerNumber++;
    if (list->mOddStaggerCount > list->mEvenStaggerCount) {
        if (list->mLastStaggerNumber & 1) {
            (*numberPtr)++;
        }
    } else {
        if ((list->mLastStaggerNumber & 1) == 0) {
            (*numberPtr)++;
        }
    }
    if (list->mLastStaggerNumber & 1) {
        list->mOddStaggerCount++;
    } else {
        list->mEvenStaggerCount++;
    }
    return list->mLastStaggerNumber;
}

void FreeStaggerNumber(PokemonList *list, u32 number) {
    if (number & 1) {
        list->mOddStaggerCount--;
    } else {
        list->mEvenStaggerCount--;
    }
}

#pragma thumb on
