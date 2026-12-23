#include "main/code_02069c98.h"
#include "types.h"
#include "main/code_020b1218.h"
#include "main/code_020b12cc.h"
#include "main/code_020b1478.h"
#include "main/code_02066e28.h"
#include "main/code_02067a20.h"
#include "main/code_02007010.h"
#include "main/code_0206bfb4.h"
#include "main/code_0206e838.h"
#include "main/code_0206e29c.h"
#include "main/code_0206f9cc.h"
#include "main/code_020b2bb8.h"
#include "code_020c1b28.h"
#include "fixed_vector_math.h"
#include "fixed_vector_math_4.h"
#include "main/code_02047210.h"

#pragma thumb off

void AdvanceEffectEmitters(void *b) {
    Unk0206a944 *a = (Unk0206a944 *) b;
    s32 i;
    s32 z0 = 0;
    s32 z1 = 0;
    s32 z2 = 0;
    s32 z3 = 0;
    s32 z4 = 0;
    s32 z5 = 0;
    s32 f;
    Unk0206a318B *p;
    PolygonEffect *o;

    for (i = 0; i < a->mEmitterCount; i++) {
        p = &a->mEmitters[i];
        if (p->mUnk_00 == 0) {
            continue;
        }
        p->mUnk_02++;
        if (IsSequenceEffectId(p->mUnk_00)) {
            if (p->mUnk_04.x != 0) {
                f = *(s32 *) p->mUnk_04.x != 0 ? 1 : z0;
                if (f == 0) {
                    p->mUnk_04.x = z5;
                    p->mUnk_00 = z5;
                }
            } else {
                p->mUnk_00 = z2;
            }
        } else if (IsPolygonEffectId(p->mUnk_00)) {
            o = func_02066ea4(data_020f46b0->mUnk_0000, p->mUnk_10.x);
            if (o == NULL) {
                p->mUnk_00 = z1;
                if (p->mUnk_48 != 0) {
                    StopEffectSound(gEffectSoundQueue, p->mUnk_48, z1);
                }
            } else if (o->mKind == 5) {
                o->mUnk_3c = p->mUnk_04.x;
                o->mUnk_40 = p->mUnk_04.y;
                o->mUnk_44 = p->mUnk_04.z;
            }
        } else {
            if (p->mUnk_3b != 0) {
                p->mUnk_3b--;
            } else {
                EmitEffects(a, p);
                p->mUnk_3b = p->mUnk_3c;
                if (p->mUnk_3b == 0) {
                    p->mUnk_00 = z3;
                }
            }
            if (p->mUnk_28 != 0) {
                p->mUnk_28--;
                if (p->mUnk_28 == 0) {
                    p->mUnk_00 = z4;
                }
            }
        }
    }
}

// Three objects: one straight ahead and one turned to each side
void EmitEffectFan(Unk0206a944 *manager, Unk0206a318B *emitter, s32 angle) {
    Vec3 velocity;
    Unk020655e0B *effect;

    SpawnEmitterEffect(manager, emitter);
    velocity.x = emitter->mUnk_1c.x;
    velocity.y = emitter->mUnk_1c.y;
    velocity.z = emitter->mUnk_1c.z;
    RotateVecY(&velocity, angle);
    effect = SpawnEmitterEffect(manager, emitter);
    if (effect != NULL) {
        effect->mUnk_2c0.x = velocity.x;
        effect->mUnk_2c0.y = velocity.y;
        effect->mUnk_2c0.z = velocity.z;
    }
    velocity.x = emitter->mUnk_1c.x;
    velocity.y = emitter->mUnk_1c.y;
    velocity.z = emitter->mUnk_1c.z;
    RotateVecY(&velocity, -angle);
    effect = SpawnEmitterEffect(manager, emitter);
    if (effect != NULL) {
        effect->mUnk_2c0.x = velocity.x;
        effect->mUnk_2c0.y = velocity.y;
        effect->mUnk_2c0.z = velocity.z;
    }
}

void EmitEffectRing(Unk0206a944 *manager, Unk0206a318B *emitter) {
    s32 angleStep = FX_DivS32(0x6488, emitter->mUnk_2c);
    s32 angle = 0;
    s32 i = angle;
    Vec3 velocity;
    Unk020655e0B *effect;

    for (; i < emitter->mUnk_2c; i++) {
        velocity.x = emitter->mUnk_1c.x;
        velocity.y = emitter->mUnk_1c.y;
        velocity.z = emitter->mUnk_1c.z;
        RotateVecY(&velocity, angle);
        angle += angleStep;
        effect = SpawnEmitterEffect(manager, emitter);
        if (effect != NULL) {
            if (velocity.x != 0 || velocity.z != 0) {
                func_0206c440(effect, FX_Atan2(-velocity.x, -velocity.z));
            }
            effect->mUnk_2c0.x = velocity.x;
            effect->mUnk_2c0.y = velocity.y;
            effect->mUnk_2c0.z = velocity.z;
        }
    }
}

void EmitEffectsAllAround(Unk0206a944 *manager, Unk0206a318B *emitter) {
    s32 i;
    Vec3 velocity;
    Unk020655e0B *effect;

    for (i = 0; i < emitter->mUnk_2c; i++) {
        velocity.x = emitter->mUnk_1c.x;
        velocity.y = emitter->mUnk_1c.y;
        velocity.z = emitter->mUnk_1c.z;
        RotateVecY(&velocity, RandomSigned(manager->mRandom, 0x6488));
        effect = SpawnEmitterEffect(manager, emitter);
        if (effect != NULL) {
            effect->mUnk_2c0.x = velocity.x;
            effect->mUnk_2c0.y = velocity.y;
            effect->mUnk_2c0.z = velocity.z;
        }
    }
}

void EmitEffectsUpward(Unk0206a944 *manager, Unk0206a318B *emitter) {
    s32 speed = VEC_Mag(&emitter->mUnk_1c);
    s32 i = 0;
    s32 zero = i;
    Vec3 velocity;
    Unk020655e0B *effect;

    for (; i < emitter->mUnk_2c; i++) {
        velocity.x = zero;
        velocity.y = speed;
        velocity.z = zero;
        RotateVecZ(&velocity, RandomSigned(manager->mRandom, 0x2ca));
        effect = SpawnEmitterEffect(manager, emitter);
        if (effect != NULL) {
            effect->mUnk_2c0.x = velocity.x;
            effect->mUnk_2c0.y = velocity.y;
            effect->mUnk_2c0.z = velocity.z;
        }
    }
}

void EmitEffectsJittered(Unk0206a944 *manager, Unk0206a318B *emitter) {
    s32 i;
    Vec3 velocity;
    Unk020655e0B *effect;

    for (i = 0; i < emitter->mUnk_2c; i++) {
        velocity.x = emitter->mUnk_1c.x;
        velocity.y = emitter->mUnk_1c.y;
        velocity.z = emitter->mUnk_1c.z;
        RotateVecY(&velocity, RandomSigned(manager->mRandom, 0x2ca));
        effect = SpawnEmitterEffect(manager, emitter);
        if (effect != NULL) {
            effect->mUnk_2c0.x = velocity.x;
            effect->mUnk_2c0.y = velocity.y;
            effect->mUnk_2c0.z = velocity.z;
        }
    }
}

void EmitFallingEffects(Unk0206a944 *manager, Unk0206a318B *emitter) {
    u32 i;
    s32 zero = 0;
    s32 velocityY = emitter->mUnk_1c.x;
    s32 negated;
    Vec3 *source = &emitter->mUnk_04;
    if (velocityY < 0) {
        velocityY = -velocityY;
    }
    negated = -velocityY;
    velocityY = negated;
    velocityY = velocityY;
    for (i = 0; i < 4; i++) {
        Unk020655e0B *effect;
        Vec3 center = emitter->mUnk_04;
        Vec3 position = center;
        effect = SpawnEmitterEffect(manager, emitter);
        position.x += RandomSigned(manager->mRandom, 0x1000) << 4;
        position.y += RandomSigned(manager->mRandom, 0x1000) << 2;
        position.z += RandomSigned(manager->mRandom, 0x1000) << 4;
        position.y += 0x18000;
        if (effect != NULL) {
            SetBillboardPosition(effect, &position);
            effect->mUnk_2c0.x = zero;
            effect->mUnk_2c0.y = velocityY;
            effect->mUnk_2c0.z = zero;
        }
    }
}

void EmitEffects(Unk0206a944 *manager, Unk0206a318B *emitter) {
    switch (emitter->mUnk_3d_0) {
        case EFFECT_EMIT_NONE:
            break;
        case EFFECT_EMIT_SINGLE:
            SpawnEmitterEffect(manager, emitter);
            break;
        case EFFECT_EMIT_RING:
            EmitEffectRing(manager, emitter);
            break;
        case EFFECT_EMIT_ALL_AROUND:
            EmitEffectsAllAround(manager, emitter);
            break;
        case EFFECT_EMIT_SINGLE_4:
            SpawnEmitterEffect(manager, emitter);
            break;
        case EFFECT_EMIT_UPWARD:
            EmitEffectsUpward(manager, emitter);
            break;
        case EFFECT_EMIT_JITTERED:
            EmitEffectsJittered(manager, emitter);
            break;
        case EFFECT_EMIT_FAN_NARROW:
            EmitEffectFan(manager, emitter, 0x648);
            break;
        case EFFECT_EMIT_FAN_MEDIUM:
            EmitEffectFan(manager, emitter, 0xa0d);
            break;
        case EFFECT_EMIT_FAN_WIDE:
            EmitEffectFan(manager, emitter, 0xc91);
            break;
        case EFFECT_EMIT_SINGLE_10:
            SpawnEmitterEffect(manager, emitter);
            break;
        case EFFECT_EMIT_FALLING:
            EmitFallingEffects(manager, emitter);
            break;
    }
}
