#include "main/code_02092d04.h"
#include "main/code_02006e80.h"
#include "main/code_02091280.h"
#include "main/code_0201a654.h"
#include "main/code_02004238.h"
#include "main/code_02004768.h"
#include "main/code_020346f0.h"
#include "main/code_0203041c.h"
#include "main/code_0202cb30.h"
#include "main/code_0202c42c.h"
#include "main/code_02058828.h"
#include "main/code_02090d04.h"
#include "main/code_020935ec.h"
#include "main/code_0209442c.h"
#include "main/code_020951d8.h"
#include "main/code_02007818.h"
#include "main/code_02002e6c.h"
#include "main/code_02005450.h"
#include "main/code_02006dbc.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02040018.h"
#include "main/code_02044bd4.h"
#include "main/code_02047210.h"
#include "main/code_02059db8.h"
#include "main/code_0206fd84.h"
#include "main/code_02003e88.h"
#include "main/code_0204307c.h"
#include "main/code_0201f150.h"

#pragma thumb off

static inline int IsSelfSpawning(Yakumono *yakumono) {
    int result = 0;
    YakumonoListEntry *info = yakumono->mListEntry;
    if (info != 0) {
        if (info->mAutoReacts != 0) {
            result = 1;
        }
    }
    return result;
}

static inline int IsSelfSpawningConst(const Yakumono *yakumono) {
    int result = 0;
    YakumonoListEntry *info = yakumono->mListEntry;
    if (info != 0) {
        if (info->mAutoReacts != 0) {
            result = 1;
        }
    }
    return result;
}

static inline int CanCountSelfSpawnTimer(const Yakumono *yakumono) {
    if (yakumono == 0) {
        return 0;
    }
    if (yakumono->mControl != 0) {
        return 0;
    }
    if (!IsSelfSpawningConst(yakumono)) {
        return 0;
    }
    if (gModeMgr->vfunc_66() != 0) {
        return 0;
    }
    return 1;
}

void Yakumono::func_020023b8() {
    int isControlled = mControl != 0;
    if (mSpawnsChosen == 0) {
        InitYakumonoSpawns(this);
    }
    SetYakumonoVolumeByDistance(this);
    if (mState == YAKUMONO_STATE_REST) {
        if ((mCharacterFlags & 3) == 0) {
            UpdateCharacterInView(this);
            return;
        }
    }
    UpdateCharacterTintAndEffects((UnkStruct_02007bc4 *) this);
    UpdateCharacterVelocity((UnkStruct_02007bc4 *) this);
    if ((mCharacterFlags & 0xe000) == 0) {
        AdvanceYakumonoCommands(&mCommandRunner, this, isControlled);
    }
    if (mSegmentChain != 0) {
        AdvanceSegmentChain(mSegmentChain);
    }
    AdvanceYakumonoExtraSpawn(this);
    if (isControlled != 0) {
        return;
    }
    switch (mState) {
        case 0:
        case YAKUMONO_STATE_DONE:
            break;
        case YAKUMONO_STATE_REST: {
            if (IsSelfSpawning(this)) {
                if (CanCountSelfSpawnTimer(this)) {
                    if (mAutoReactTimerDisabled == 0) {
                        if (IsMapSpawnYakumono(MapAccess::mUnk_00, mSpawnId) == 0) {
                            if (mAutoReactTimer != 0) {
                                mAutoReactTimer = mAutoReactTimer - 1;
                            } else {
                                StartYakumonoSpawnAction(this);
                            }
                        }
                    }
                }
            }
            TryStartNearbyYakumonoAction(this);
            break;
        }
        case YAKUMONO_STATE_REACTION_0:
        case YAKUMONO_STATE_REACTION_1:
        case YAKUMONO_STATE_REACTION_2:
        case YAKUMONO_STATE_REACTION_3: {
            int c;
            AnimChannelCommand *p = mCommandRunner.mChannels[1].mCommand;
            if (p == 0) {
                c = 1;
            } else if (mCommandRunner.mChannels[1].mWaitTimer == -1) {
                c = 1;
                if (p->mOp != 2) {
                    if (p->mOp != 24) {
                        c = 0;
                    }
                }
            } else {
                c = 0;
            }
            if (c == 0) {
                break;
            }
            if (mReaction->mActionId != 0) {
                if (IsAnimEnding(&mAnim, Billboard::mData) == 0) {
                    break;
                }
            }
            Yakumono *newYakumono = 0;
            Unk02003260A *newPokemon = 0;
            int pokemonId = 0;
            if (mPlayerIndex != -1) {
                func_02093704(this, mPlayerIndex);
            }
            if (mReaction->mAfterKind == YAKUMONO_AFTER_REMOVE) {
                if (!IsSelfSpawning(this)) {
                    if (mObjectData != 0) {
                        mObjectData->mUnk_04 = 5;
                    }
                }
                mCharacterFlags = mCharacterFlags | 4;
                if (RestoreYakumonoCells(this) != 0) {
                    Yakumono *q = *mListHead;
                    while (q != 0) {
                        OverrideYakumonoCells(q);
                        q = q->mNext;
                    }
                }
            } else if (mReaction->mAfterKind == YAKUMONO_AFTER_REPLACE) {
                MapObjectSpawnParams s;
                if (mObjectData != 0) {
                    mObjectData->mUnk_04 = 6;
                    mObjectData->mYakumonoId = mReaction->mReplacementYakumonoId;
                }
                mCharacterFlags = mCharacterFlags | 4;
                s.mObjectId = mReaction->mReplacementYakumonoId;
                Vec3 *v = vfunc_08();
                s.mPosition.x = v->x;
                s.mPosition.y = v->y;
                s.mPosition.z = v->z;
                s.mPosition.x = s.mPosition.x + (mCommandRunner.mOffsetX << 9);
                s.mPosition.y = s.mPosition.y + (mCommandRunner.mOffsetY << 9);
                s.mPosition.z = s.mPosition.z + (mCommandRunner.mOffsetZ << 9);
                s.mSpawnMapId = mSpawnMapId;
                s.mSpawnId = mSpawnId;
                newYakumono = ::new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&s, MapAccess::mUnk_00);
                if (mCommandRunner.mCarriedCommands != 0) {
                    TryStartYakumonoCommands(newYakumono, 1, mCommandRunner.mCarriedCommands);
                }
                mCommandRunner.mCarriedCommands = 0;
                func_02093704(newYakumono, mPlayerIndex);
            }
            s16 spawnId;
            MapSpawnMgr *spawnManager = MapAccess::mUnk_00->mSpawnMgr;
            if (mReaction->mSpawnsPokemon != 0) {
                int i;
                if (mState == YAKUMONO_STATE_REACTION_0) {
                    i = 0;
                } else if (mState == YAKUMONO_STATE_REACTION_1) {
                    i = 1;
                } else if (mState == YAKUMONO_STATE_REACTION_2) {
                    i = 2;
                } else if (mState == YAKUMONO_STATE_REACTION_3) {
                    i = 3;
                } else {
                    i = 0;
                }
                if (mUnk_5d4[i].mUnk_10 != 0) {
                    pokemonId = mUnk_5d4[i].mUnk_10;
                }
                spawnId = mSpawnId;
                if ((mCharacterFlags & 4) == 0) {
                    if (spawnManager != 0) {
                        if (mObjectData != 0) {
                            if (mObjectData->mSpawnSlotId == -1) {
                                mObjectData->mSpawnSlotId = TakeObjectSpawnSlot(spawnManager);
                            }
                            spawnId = mObjectData->mSpawnSlotId;
                        }
                    }
                }
                if (!(mObjectData != 0 && mObjectData->mSpawnSlotId != -1 &&
                      GetSpawnedCharacter(spawnManager, mObjectData->mSpawnSlotId) != 0) &&
                    pokemonId != 0) {
                    Vec3 w = *vfunc_08();
                    w.x = w.x + (mReaction->mSpawnOffsetX << 9);
                    w.y = w.y + (mReaction->mSpawnOffsetY << 9);
                    w.z = w.z + (mReaction->mSpawnOffsetZ << 9);
                    PokemonSpawnParams v3;
                    v3.mSpecies = pokemonId;
                    v3.mKind = 0;
                    v3.mPokemonFlags = 0;
                    v3.mPosition = w;
                    v3.mHeading = 0x3244;
                    v3.mSpawnMapId = mSpawnMapId;
                    v3.mSpawnId = spawnId;
                    v3.mPartyIndex = 1;
                    v3.mUnk_2c = 0;
                    v3.mUnk_2a = 0;
                    newPokemon =
                        (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&v3, MapAccess::mUnk_00);
                    if (IsSelfSpawning(this)) {
                        ((Pokemon *) newPokemon)->SetState42();
                    } else if (mUnk_5d4[i].mUnk_1a == 1) {
                        ((Pokemon *) newPokemon)->StartState18WithAngle(GetDirectionAngle(mUnk_5d4[i].mUnk_18));
                    } else if (mUnk_5d4[i].mUnk_1a == 2) {
                        ((Pokemon *) newPokemon)->StartState15Ahead(GetDirectionAngle(mUnk_5d4[i].mUnk_18));
                    }
                    if (IsTriggeredByPlayer() != 0) {
                        if (mReaction->mUnk_1f != 0) {
                            UnkStruct_020f18c8 *g = gModeMgr;
                            CaptureRequest e = g->vfunc_50(vfunc_08(), newPokemon);
                            e.mPartyIndex = mPlayerIndex;
                            if (e.mPokemonCount < 7) {
                                e.mPokemon.mEntries[e.mPokemonCount].mSpecies = pokemonId;
                                SetCharacterHandle(&e.mPokemon.mEntries[e.mPokemonCount].mHandle, newPokemon);
                                e.mPokemon.mEntries[e.mPokemonCount].mHeading = newPokemon->vfunc_138();
                                e.mPokemon.mEntries[e.mPokemonCount].mNotRemovable = 0;
                                e.mPokemonCount = e.mPokemonCount + 1;
                            } else {
                                e.mPokemon.mEntries[0].mSpecies = pokemonId;
                                SetCharacterHandle(&e.mPokemon.mEntries[0].mHandle, newPokemon);
                                e.mPokemon.mEntries[0].mHeading = newPokemon->vfunc_138();
                                e.mPokemon.mEntries[0].mNotRemovable = 0;
                            }
                            gModeMgr->vfunc_53(&e);
                        }
                    }
                }
                Unk02040018G *spawned =
                    (Unk02040018G *) (newYakumono != 0 ? (void *) newYakumono : (void *) newPokemon);
                if (spawned != 0) {
                    if (spawnManager != 0) {
                        if ((mCharacterFlags & 4) != 0) {
                            int r2 = FindSpawnId(spawnManager, (Unk02003260A *) this);
                            if (r2 != -1) {
                                SetSpawnSlotCharacter(spawnManager, (Unk02003260A *) spawned, r2);
                            }
                            if (mSpawnCharacterId != 0) {
                                spawned->mSpawnCharacterId = mSpawnCharacterId;
                            }
                        } else {
                            int r2 = -1;
                            if (mObjectData != 0) {
                                r2 = mObjectData->mSpawnSlotId;
                            }
                            if (r2 != -1) {
                                SetSpawnSlotCharacter(spawnManager, (Unk02003260A *) spawned, r2);
                            }
                        }
                    }
                }
            }
            if (IsTriggeredByPlayer() != 0) {
                gModeMgr->vfunc_32(mPlayerIndex, mReaction->mUnk_04, this, newYakumono, newPokemon);
                if (mUnk_504 != 0) {
                    gModeMgr->vfunc_33(mPlayerIndex, mUnk_504);
                } else if (gMissionState != 0) {
                    s32 r2 = FindYakuHelpDoneScriptId(gMissionData, this);
                    if (r2 != 0) {
                        gModeMgr->vfunc_33(mPlayerIndex, r2);
                    }
                }
            }
            mPlayerIndex = -1;
            if (mReaction->mAfterKind == YAKUMONO_AFTER_REST) {
                if (mYakumonoData != 0) {
                    SetYakumonoAction(this, mYakumonoData->mActionId);
                } else if (mListEntry != 0) {
                    SetYakumonoAction(this, mListEntry->mRestActionId);
                }
                mTriggeredByPlayer = 0;
                mState = YAKUMONO_STATE_REST;
            } else {
                mTriggeredByPlayer = 0;
                mState = YAKUMONO_STATE_DONE;
            }
            break;
        }
    }
}
