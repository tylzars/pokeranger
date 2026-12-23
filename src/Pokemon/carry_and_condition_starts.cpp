#include "Pokemon/carry_and_condition_starts.h"
#include "Character/spawns_from_character.h"
#include "Sound/sound_mgr.h"
#include "Pokemon/pokemon.h"

void Pokemon::SetCarryAwayState(Character *object) {
    Vec3 *position;
    if (mState != POKEMON_STATE_CARRY_AWAY) {
        SetCharacterHandle(&mOtherObject, object);
        Vec3 copy;
        position = GetCharacterHandlePosition(&mOtherObject);
        copy = *position;
        mTargetHeight = copy.y;
        mTarget.x = copy.x;
        mTarget.y = copy.y;
        mTarget.z = copy.z;
        SetState(POKEMON_STATE_CARRY_AWAY);
    }
}

void Pokemon::SetDeliverState(Character *object, Vec3 *position) {
    if (mState != POKEMON_STATE_DELIVER) {
        SetCharacterHandle(&mOtherObject, object);
        mTarget.x = position->x;
        mTarget.y = position->y;
        mTarget.z = position->z;
        SetState(POKEMON_STATE_DELIVER);
    }
}

void Pokemon::SetShrinkRingState() {
    if (mState != POKEMON_STATE_SHRINK_RING) {
        SetCollisionEnabled(FALSE);
        StopRecordEffect();
        StopEffects();
        SetState(POKEMON_STATE_SHRINK_RING);
    }
}

void Pokemon::SetIgnoresHomeArea(u8 ignores) {
    mIgnoresHomeArea = ignores;
}

void Pokemon::ApplyCondition8() {
    s32 frames;
    if ((mPokemonFlags & POKEMON_FLAG_CONDITION8) == 0) {
        PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_POISON_PEN01));
    }
    SetAnimation(POKEMON_ANIM_STAND);
    mPokemonFlags |= POKEMON_FLAG_CONDITION8;
    SetCondition8Effect(this, TRUE);
    frames = (mRecord->mHitRates->mHitType2Rate * 240) / 100;
    if (mConditionTimer < frames) {
        mConditionTimer = frames;
    }
    SetState(POKEMON_STATE_GROUND_REST);
}

void Pokemon::ApplyCondition4() {
    s32 frames;
    SetAnimation(POKEMON_ANIM_STAND);
    mPokemonFlags |= POKEMON_FLAG_CONDITION4;
    SetCondition4Effect(this, TRUE);
    frames = (mRecord->mHitRates->mCondition4TimeRate * 300) / 100;
    if (mConditionTimer < frames) {
        mConditionTimer = frames;
    }
    SetState(POKEMON_STATE_GROUND_REST);
}

void Pokemon::ApplyCondition2() {
    s32 frames;
    SetAnimation(POKEMON_ANIM_STAND);
    mPokemonFlags |= POKEMON_FLAG_CONDITION2;
    frames = (mRecord->mHitRates->mCondition2TimeRate * 180) / 100;
    if (mConditionTimer < frames) {
        mConditionTimer = frames;
    }
    SpawnCondition2Effect();
    SetState(POKEMON_STATE_CONDITION_WAIT);
}

void Pokemon::StartHopHitState(s32 hitValue) {
    SpawnSizedEffectfb();
    if (hitValue > 10) {
        SetState(POKEMON_STATE_HOP_THEN_RUN);
    } else {
        SetState(POKEMON_STATE_HOP_BACK);
    }
}
