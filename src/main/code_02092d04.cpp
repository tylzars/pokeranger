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

static inline BOOL IsSelfSpawning(Yakumono *yakumono) {
    int result = 0;
    YakumonoListEntry *info = yakumono->mListEntry;
    if (info != NULL) {
        if (info->mAutoReacts != 0) {
            result = 1;
        }
    }
    return result;
}

static inline BOOL IsSelfSpawningConst(const Yakumono *yakumono) {
    int result = 0;
    YakumonoListEntry *info = yakumono->mListEntry;
    if (info != NULL) {
        if (info->mAutoReacts != 0) {
            result = 1;
        }
    }
    return result;
}

static inline BOOL CanCountSelfSpawnTimer(const Yakumono *yakumono) {
    if (yakumono == NULL) {
        return FALSE;
    }
    if (yakumono->mControl != NULL) {
        return FALSE;
    }
    if (!IsSelfSpawningConst(yakumono)) {
        return FALSE;
    }
    if (gModeMgr->IsDraggingOrHelping() != FALSE) {
        return FALSE;
    }
    return TRUE;
}

// Runs once a frame: the object's commands, its own timed reactions and the end of a reaction.
void Yakumono::UpdateCurrentState() {
    int isControlled = mControl != NULL;
    if (mSpawnsChosen == 0) {
        InitYakumonoSpawns(this);
    }
    SetYakumonoVolumeByDistance(this);
    // At rest, unless flagged to keep running, it only updates whether it is in view.
    if (mState == YAKUMONO_STATE_REST) {
        if ((mCharacterFlags & (CHARACTER_FLAG_NEAR_VIEW | CHARACTER_FLAG_ALWAYS_UPDATE)) == 0) {
            UpdateCharacterInView(this);
            return;
        }
    }
    UpdateCharacterTintAndEffects(this);
    Character::UpdateVelocity();
    if ((mCharacterFlags & CHARACTER_FLAGS_HIDDEN) == 0) {
        AdvanceYakumonoCommands(&mCommandRunner, this, isControlled);
    }
    if (mSegmentChain != NULL) {
        AdvanceSegmentChain(mSegmentChain);
    }
    AdvanceYakumonoExtraSpawn(this);
    // An object under control takes no state action.
    if (isControlled != 0) {
        return;
    }
    switch (mState) {
        case 0:
        case YAKUMONO_STATE_DONE:
            break;
        case YAKUMONO_STATE_REST: {
            // Some objects react on their own after a timer, unless a spawn point of the map placed them.
            if (IsSelfSpawning(this)) {
                if (CanCountSelfSpawnTimer(this)) {
                    if (mAutoReactTimerDisabled == 0) {
                        if (IsMapSpawnYakumono(MapAccess::mAccessMap, mSpawnId) == FALSE) {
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
            int isCommandDone;
            AnimChannelCommand *command = mCommandRunner.mChannels[1].mCommand;
            // Wait until the reaction's commands are over, then its animation.
            if (command == NULL) {
                isCommandDone = 1;
            } else if (mCommandRunner.mChannels[1].mWaitTimer == -1) {
                isCommandDone = 1;
                if (command->mOp != 2) {
                    if (command->mOp != 24) {
                        isCommandDone = 0;
                    }
                }
            } else {
                isCommandDone = 0;
            }
            if (isCommandDone == 0) {
                break;
            }
            if (mReaction->mActionId != 0) {
                if (IsAnimEnding(&mAnim, Billboard::mData) == FALSE) {
                    break;
                }
            }
            Yakumono *newYakumono = 0;
            Pokemon *newPokemon = 0;
            int pokemonId = 0;
            if (mPlayerIndex != -1) {
                RecordPlayerYakumonoReaction(this, mPlayerIndex);
            }
            // Then remove the object, or swap another one in its place.
            if (mReaction->mAfterKind == YAKUMONO_AFTER_REMOVE) {
                if (!IsSelfSpawning(this)) {
                    if (mObjectData != NULL) {
                        mObjectData->mYakumonoStatus = 5;
                    }
                }
                mCharacterFlags = mCharacterFlags | CHARACTER_FLAG_DELETE_REQUESTED;
                if (RestoreYakumonoCells(this) != FALSE) {
                    Yakumono *other = *mListHead;
                    while (other != NULL) {
                        OverrideYakumonoCells(other);
                        other = other->mNext;
                    }
                }
            } else if (mReaction->mAfterKind == YAKUMONO_AFTER_REPLACE) {
                MapObjectSpawnParams spawnParams;
                if (mObjectData != NULL) {
                    mObjectData->mYakumonoStatus = 6;
                    mObjectData->mYakumonoId = mReaction->mReplacementYakumonoId;
                }
                mCharacterFlags = mCharacterFlags | CHARACTER_FLAG_DELETE_REQUESTED;
                spawnParams.mObjectId = mReaction->mReplacementYakumonoId;
                Vec3 *position = GetPosition();
                spawnParams.mPosition.x = position->x;
                spawnParams.mPosition.y = position->y;
                spawnParams.mPosition.z = position->z;
                spawnParams.mPosition.x = spawnParams.mPosition.x + (mCommandRunner.mOffsetX << 9);
                spawnParams.mPosition.y = spawnParams.mPosition.y + (mCommandRunner.mOffsetY << 9);
                spawnParams.mPosition.z = spawnParams.mPosition.z + (mCommandRunner.mOffsetZ << 9);
                spawnParams.mSpawnMapId = mSpawnMapId;
                spawnParams.mSpawnId = mSpawnId;
                newYakumono = ::new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&spawnParams, MapAccess::mAccessMap);
                if (mCommandRunner.mCarriedCommands != NULL) {
                    TryStartYakumonoCommands(newYakumono, 1, mCommandRunner.mCarriedCommands);
                }
                mCommandRunner.mCarriedCommands = NULL;
                RecordPlayerYakumonoReaction(newYakumono, mPlayerIndex);
            }
            s16 spawnId;
            MapSpawnMgr *spawnManager = MapAccess::mAccessMap->mSpawnMgr;
            // Some reactions release a Pokemon, chosen by which of the four reactions played.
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
                if (mReactionSpawns[i].mSpecies != 0) {
                    pokemonId = mReactionSpawns[i].mSpecies;
                }
                spawnId = mSpawnId;
                // Take a spawn slot so that the same Pokemon is not released twice.
                if ((mCharacterFlags & CHARACTER_FLAG_DELETE_REQUESTED) == 0) {
                    if (spawnManager != NULL) {
                        if (mObjectData != NULL) {
                            if (mObjectData->mSpawnSlotId == -1) {
                                mObjectData->mSpawnSlotId = TakeObjectSpawnSlot(spawnManager);
                            }
                            spawnId = mObjectData->mSpawnSlotId;
                        }
                    }
                }
                if (!(mObjectData != NULL && mObjectData->mSpawnSlotId != -1 &&
                      GetSpawnedCharacter(spawnManager, mObjectData->mSpawnSlotId) != NULL) &&
                    pokemonId != 0) {
                    Vec3 spawnPosition = *GetPosition();
                    spawnPosition.x = spawnPosition.x + (mReaction->mSpawnOffsetX << 9);
                    spawnPosition.y = spawnPosition.y + (mReaction->mSpawnOffsetY << 9);
                    spawnPosition.z = spawnPosition.z + (mReaction->mSpawnOffsetZ << 9);
                    PokemonSpawnParams pokemonParams;
                    pokemonParams.mSpecies = pokemonId;
                    pokemonParams.mKind = 0;
                    pokemonParams.mPokemonFlags = 0;
                    pokemonParams.mPosition = spawnPosition;
                    pokemonParams.mHeading = 0x3244;
                    pokemonParams.mSpawnMapId = mSpawnMapId;
                    pokemonParams.mSpawnId = spawnId;
                    pokemonParams.mPartyIndex = 1;
                    pokemonParams.mSourcePokemon = NULL;
                    pokemonParams.mUnk_2a = 0;
                    newPokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&pokemonParams, MapAccess::mAccessMap);
                    if (IsSelfSpawning(this)) {
                        newPokemon->SetState42();
                    } else if (mReactionSpawns[i].mStartKind == 1) {
                        newPokemon->StartJumpAheadStateWithAngle(GetDirectionAngle(mReactionSpawns[i].mDirection));
                    } else if (mReactionSpawns[i].mStartKind == 2) {
                        newPokemon->StartFallStateAhead(GetDirectionAngle(mReactionSpawns[i].mDirection));
                    }
                    // When a player caused it, the Pokemon can go straight into a capture.
                    if (IsTriggeredByPlayer() != FALSE) {
                        if (mReaction->mStartsCapture != 0) {
                            ModeMgr *modeMgr = gModeMgr;
                            CaptureRequest request = modeMgr->MakeCaptureRequest(GetPosition(), newPokemon);
                            request.mPartyIndex = mPlayerIndex;
                            if (request.mPokemonCount < 7) {
                                request.mPokemon.mEntries[request.mPokemonCount].mSpecies = pokemonId;
                                SetCharacterHandle(&request.mPokemon.mEntries[request.mPokemonCount].mHandle,
                                                   newPokemon);
                                request.mPokemon.mEntries[request.mPokemonCount].mHeading = newPokemon->GetHeading();
                                request.mPokemon.mEntries[request.mPokemonCount].mNotRemovable = 0;
                                request.mPokemonCount = request.mPokemonCount + 1;
                            } else {
                                request.mPokemon.mEntries[0].mSpecies = pokemonId;
                                SetCharacterHandle(&request.mPokemon.mEntries[0].mHandle, newPokemon);
                                request.mPokemon.mEntries[0].mHeading = newPokemon->GetHeading();
                                request.mPokemon.mEntries[0].mNotRemovable = 0;
                            }
                            gModeMgr->RequestCapture(&request);
                        }
                    }
                }
                // Give the new character the spawn slot, inheriting this one's when the object is being removed.
                Character *spawned = newYakumono != NULL ? (Character *) newYakumono : newPokemon;
                if (spawned != NULL) {
                    if (spawnManager != NULL) {
                        if ((mCharacterFlags & CHARACTER_FLAG_DELETE_REQUESTED) != 0) {
                            int slotIndex = FindSpawnId(spawnManager, this);
                            if (slotIndex != -1) {
                                SetSpawnSlotCharacter(spawnManager, spawned, slotIndex);
                            }
                            if (mSpawnCharacterId != 0) {
                                spawned->mSpawnCharacterId = mSpawnCharacterId;
                            }
                        } else {
                            int slotIndex = -1;
                            if (mObjectData != NULL) {
                                slotIndex = mObjectData->mSpawnSlotId;
                            }
                            if (slotIndex != -1) {
                                SetSpawnSlotCharacter(spawnManager, spawned, slotIndex);
                            }
                        }
                    }
                }
            }
            // Show the player the reaction's message and set the script that is to run after it.
            if (IsTriggeredByPlayer() != FALSE) {
                gModeMgr->SetHelpMessage(mPlayerIndex, mReaction->mReactionMessageId, this, newYakumono, newPokemon);
                if (mHelpDoneScriptId != 0) {
                    gModeMgr->SetHelpDoneScript(mPlayerIndex, mHelpDoneScriptId);
                } else if (gMissionState != NULL) {
                    s32 scriptId = FindYakuHelpDoneScriptId(gMissionData, this);
                    if (scriptId != 0) {
                        gModeMgr->SetHelpDoneScript(mPlayerIndex, scriptId);
                    }
                }
            }
            mPlayerIndex = -1;
            // Rest again, or stay finished.
            if (mReaction->mAfterKind == YAKUMONO_AFTER_REST) {
                if (mYakumonoData != NULL) {
                    SetYakumonoAction(this, mYakumonoData->mActionId);
                } else if (mListEntry != NULL) {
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
