#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Math/vector_arithmetic.h"
#include "fixed_divide_and_square_root.h"
#include "types.h"
#include "Math/sin_cos.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Character/character_mgr.h"
#include "Pokemon/pokemon.h"
#include "Save/game_data.h"
#include "Pokemon/ground_effect_set.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/state_set.h"
#include "Effect/plain_effect_spawn.h"
#include "Player/player_position.h"
#include "Effect/effect_handle.h"
#include "Sound/stream_and_waza_sound.h"
#include "Capture/capture_line_class.h"
#include "Player/player_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Pokemon/pre_state_update.h"
#include "Pokemon/pokemon_hit.h"
#include "Pokemon/fgm_kind_and_species_test.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Math/map_random.h"
#include "Effect/effect_emitter.h"
#include "Character/character_handle.h"
#include "Pokemon/pokemon_touchable.h"
#include "Pokemon/facing_set.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/ground_and_fade_effects.h"
#include "Pokemon/record_effect_stop.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Party/party_and_map_shake_calls.h"
#include "Pokemon/facing_get.h"
#include "Map/terrain_params_and_gene_lists.h"
#include "Player/player_states_and_movement.h"
#include "Math/wrap_radians.h"
#include "Character/character.h"
#include "Pokemon/condition2_effect.h"
#include "Pokemon/target_distance.h"
#include "Pokemon/pokemon_data.h"
#include "Yakumono/yakumono.h"
#include "Map/map.h"
#include "Sound/sound_mgr.h"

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
