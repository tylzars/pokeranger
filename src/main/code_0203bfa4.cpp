#include "main/code_02066e28.h"
#include "main/code_02067a20.h"
#include "main/code_0203bfa4.h"
#include "main/code_0203b534.h"
#include "main/code_0203bf48.h"
#include "main/code_0203d61c.h"
#include "main/code_0202cb30.h"
#include "main/code_02001af4.h"
#include "main/code_02004768.h"
#include "types.h"
#include "main/code_020054e0.h"
#include "main/code_020051a8.h"
#include "main/code_020053c8.h"
#include "main/code_0205f738.h"
#include "main/code_0206bc64.h"
#include "main/code_0206fd84.h"
#include "main/code_02040018.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fcf4.h"
#include "main/code_02040efc.h"
#include "main/code_02041028.h"
#include "main/code_02041324.h"
#include "main/code_02041624.h"
#include "main/code_02041714.h"
#include "main/code_020415d8.h"
#include "main/code_02042d84.h"
#include "main/code_020448bc.h"
#include "main/code_0204307c.h"
#include "main/code_02044934.h"
#include "main/code_02044ab4.h"
#include "main/code_020378d0.h"
#include "main/code_020b132c.h"
#include "code_020c1504.h"
#include "main/code_02042acc.h"
#include "main/code_0203fe8c.h"
#include "main/code_0203041c.h"
#include "main/code_02002e6c.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02001afc.h"
#include "main/code_02047210.h"

#pragma thumb on

static const s32 data_020dd8ac[16] = {-1, 6, 2, -1, 4, 5, 3, -1, 0, 7, 1, -1, -1, -1, -1, -1};

void func_0203cd98(Pokemon *a) {
    a->mToonShaded = 0;
    if (a->mUnk_63c != 0) {
        a->mUnk_63c = 0;
        a->mToonShaded = 1;
        return;
    }
    if (a->mCaptureCount != 0) {
        s32 b = a->mCaptureCount;
        s32 c = a->mCaptureCountNeeded;
        if (b >= c) {
            a->mToonShaded = 1;
        } else if (b >= c - 1) {
            if ((a->mUpdateFrames & 1) == 0) {
                a->mToonShaded = 1;
            }
        } else if (b >= c - 2) {
            if ((a->mUpdateFrames & 3) == 0) {
                a->mToonShaded = 1;
            }
        } else if (b >= c - 3) {
            if ((a->mUpdateFrames & 7) == 0) {
                a->mToonShaded = 1;
            }
        }
        if (a->mCaptureStarted != 0) {
            Vec3 v;
            SetVec(&v, 0x10000, 0x10000, 0x1000);
            a->mUnk_70.x = v.x;
            a->mUnk_70.y = v.y;
            a->mUnk_70.z = v.z;
        }
    } else {
        Vec3 w;
        SetVec(&w, 0x10000, 0x10000, 0x1000);
        a->mUnk_70.x = w.x;
        a->mUnk_70.y = w.y;
        a->mUnk_70.z = w.z;
    }
}

int func_0203cc28(Pokemon *a) {
    s32 b = 0;
    u32 c = a->mKind;
    if (c == 0 || c == 2) {
        switch (a->func_020022cc()) {
            case 0xd3:
                if (a->mUnk_6f6 == 1 || a->mUnk_6f6 == 32) {
                    b = 1;
                }
                break;
            case 6:
                if (a->mUnk_6f6 == 1 || a->mUnk_6f6 == 25) {
                    b = 1;
                }
                break;
            case 0x86:
                if (a->mUnk_6f6 == 1 || a->mUnk_6f6 == 38) {
                    b = 1;
                }
                break;
            default:
                return 0;
        }
    }
    if (a->GetAnimation() == 1) {
        a->mUnk_6f6 = a->mUnk_6f6 + 1;
        if (b != 0) {
            if (a->mKind == 0) {
                Vec3 *p = GetPlayerPosition();
                s32 d = p->x - a->vfunc_08()->x;
                p = GetPlayerPosition();
                s32 e = p->z - a->vfunc_08()->z;
                s32 f = FX_Sqrt(MUL_FIXED12_ROUNDED(d, d) + MUL_FIXED12_ROUNDED(e, e));
                if (f < 0x50000) {
                    s32 g = (0x50000 - f) * 127 / 0x48000;
                    if (g > 127) {
                        g = 127;
                    }
                    if (g > 24) {
                        a->mFgmHandle[0].func_v2(17);
                        a->mFgmHandle[0].func_v8(g);
                    }
                }
            } else {
                a->mFgmHandle[0].func_v2(147);
            }
            func_020448fc(1);
        }
        if (IsAnimEnding(&a->mAnim, a->mUnk_30) != 0) {
            a->mUnk_6f6 = 0;
        }
    } else {
        a->mUnk_6f6 = 0;
    }
    return 1;
}

void func_0203ca1c(Pokemon *a) {
    a->mUnk_656 = 0;
    a->mUnk_657 = 0;
    a->mSlowed = 0;
    a->mUnk_659 = 0;
    switch (a->mState) {
        case 8:
        case 9:
        case 12:
        case 13:
            if ((s32) a->mNoActionTimer < 60) {
                a->mNoActionTimer = 60;
            }
            if ((s32) a->mUnk_684 < 60) {
                a->mUnk_684 = 60;
            }
            break;
        default:
            if ((s32) ((const Pokemon *) a)->mNoActionTimer > 0) {
                a->mNoActionTimer--;
            }
            if ((s32) ((const Pokemon *) a)->mUnk_684 > 0) {
                a->mUnk_684--;
            }
            break;
    }
    if (a->mCanHide != 0 && a->mHidden != 0) {
        a->mPokemonFlags |= 0x400;
        a->SetBodyOffsetAndRadius(0);
    } else {
        a->mPokemonFlags &= ~0x400;
        a->SetBodyOffsetAndRadius(1);
    }
    if ((a->mCharacterFlags & 0x10) != 0) {
        if (a->mHiddenInObject != 0 && a->mState != 31) {
            if (IsCharacterHandleValid(&a->mOtherObject) == 0 ||
                ((IsCharacterHandleValid(&a->mOtherObject) != 0 ? a->mOtherObject : 0)->mCharacterFlags & 0x10) == 0) {
                a->StartFadeOut();
            }
        }
        if (a->func_0200234c() == 0) {
            a->mUnk_724 = a->mUnk_724 + 1;
        }
    } else {
        a->mUnk_84 |= 1;
        a->mShadow.mHidden = 1;
    }
    PolygonEffect *e = a->mUnk_610.mEffect;
    if (e == 0 || a->mUnk_610.mId != e->mId || e->mPresent == 0) {
        e = 0;
    }
    if (e != 0) {
        Vec3 v = a->GetFacingPointPosition(a->GetFacing());
        func_02067c20(&a->mUnk_610, &v);
    }
    a->UpdateShrinkBack();
    u8 *p = &a->mUnk_65f;
    if (*p != 0) {
        u16 f = a->mState;
        if (f != 87 && f != 88) {
            *p = 0;
        }
    }
    if (a->func_020022a4() == 139 && a->mKind == 2) {
        a->func_0203b3d4();
    }
}

void func_0203c668(Pokemon *a, Vec3 *b) {
    s32 h = 0;
    s32 g;
    s32 f;
    s32 c;
    s32 d = 0;
    s32 e;
    s32 i;
    if (gGameData->mUnk_7468 == 0 && a->mUnk_464 == 0 && a->mUnk_474 == 0 && a->mUnk_468 == 0) {
        a->SetState(2);
        return;
    }
    if (a->mUnk_464 != 0 || a->mUnk_474 != 0 || a->mUnk_468 != 0) {
        func_02004768((UnkStruct_02007bc4 *) a);
        g = func_02005208((UnkStruct_02007bc4 *) a);
        e = func_020051fc((UnkStruct_02007bc4 *) a);
        if (g >= 227) {
            h |= 1;
        } else if (g <= -227) {
            h |= 2;
        }
        if (e <= -227) {
            h |= 8;
        } else if (e >= 227) {
            h |= 4;
        }
        c = FX_Sqrt(MUL_FIXED12_ROUNDED(g, g) + MUL_FIXED12_ROUNDED(e, e));
        if (c < 0x2aa) {
            c = 0;
        }
    } else {
        h = (GetHeldKeys(&gInputMgr->mUnk_1c) >> 4) & 15;
        d = GetPressedKeys(&gInputMgr->mUnk_1c);
        c = 0x955;
    }
    d &= 2;
    if (d != 0) {
        if (a->mUnk_4c8 != 0) {
            a->SetState(8);
        }
    } else {
        f = a->mFacing;
        i = data_020dd8ac[h];
        if (i >= 0) {
            s32 j;
            s32 k;
            if (c <= 0) {
                if (a->mFlying != 0 && a->vfunc_08()->y > 0) {
                    if (a->GetAnimation() != 12) {
                        func_020053c8((Character *) a, 12);
                    }
                } else {
                    if (a->GetAnimation() != 0) {
                        func_020053c8((Character *) a, 0);
                    }
                }
            } else if (c < 0x1000) {
                if (a->mFlying != 0) {
                    if (a->GetAnimation() != 13) {
                        func_020053c8((Character *) a, 13);
                    }
                } else {
                    if (a->GetAnimation() != 1) {
                        func_020053c8((Character *) a, 1);
                    }
                }
            } else {
                if (a->GetAnimation() != 2) {
                    if (func_020053c8((Character *) a, 2) == 0) {
                        if (a->mFlying != 0) {
                            if (a->GetAnimation() != 13) {
                                func_020053c8((Character *) a, 13);
                            }
                        } else {
                            if (a->GetAnimation() != 1) {
                                func_020053c8((Character *) a, 1);
                            }
                        }
                    }
                }
            }
            j = a->GetWalkSpeed();
            k = j * 7 / 10;
            switch (i) {
                case 0:
                    b->z = j;
                    a->SetFacing((f == 0 || f == 1) ? 0 : 3);
                    break;
                case 1:
                    b->x = -k;
                    b->z = k;
                    a->SetFacing(0);
                    break;
                case 2:
                    b->x = -j;
                    a->SetFacing((f == 0 || f == 3) ? 0 : 1);
                    break;
                case 3:
                    b->x = -k;
                    b->z = -k;
                    a->SetFacing(1);
                    break;
                case 4:
                    b->z = -j;
                    a->SetFacing((f == 0 || f == 1) ? 1 : 2);
                    break;
                case 5:
                    b->x = k;
                    b->z = -k;
                    a->SetFacing(2);
                    break;
                case 6:
                    b->x = j;
                    a->SetFacing((f == 0 || f == 3) ? 3 : 2);
                    break;
                case 7:
                    b->x = k;
                    b->z = k;
                    a->SetFacing(3);
                    break;
            }
            b->x = MUL_FIXED12_ROUNDED(b->x, c);
            b->z = MUL_FIXED12_ROUNDED(b->z, c);
        } else {
            switch (a->GetAnimation()) {
                case 0:
                case 12:
                    break;
                case 13:
                case 14:
                case 15:
                    if (a->mUnk_4ec != 0) {
                        func_020053c8((Character *) a, 12);
                    }
                    break;
                default:
                    if (a->mUnk_4bc != 0) {
                        func_020053c8((Character *) a, 0);
                    }
                    break;
            }
        }
    }
    a->mHeading = GetFacingHeading(a->GetFacing());
}

void func_0203c3c8(Pokemon *a) {
    if (a->mCanHide != 0 && a->mHidden != 0 && a->mKind == 2) {
        a->SetCollisionEnabled(0);
    } else {
        a->SetCollisionEnabled(1);
    }
    switch (a->func_020022cc()) {
        case 6:
            if (a->mKind == 2) {
                a->mSpeciesTimer = 1;
            }
            if (a->func_020022a4() == 7) {
                a->mSpeciesTimerExpired = 1;
            }
            break;
        case 0xcb:
            if (a->mKind == 2) {
                a->mFlying = 0;
                a->mSpeciesTimer = MapRandomBelow(300) + 0x708;
            }
            break;
        case 0x81:
            if (a->mKind == 2) {
                a->mSpeciesTimer = MapRandomBelow(300) + 0x2d0;
                if (a->func_020022a4() == 0x88) {
                    u16 *p = &a->mUnk_706;
                    *p = 0;
                    a->mUnk_704 = *p;
                    SetPokemonSpecies(a, 0x89);
                    a->SetState(0x60);
                }
            }
            break;
        case 0x82:
            if (a->mKind == 2) {
                switch (a->func_020022a4()) {
                    case 0x8b:
                        a->SetState(0x61);
                        break;
                    case 0x8c:
                        a->SetState(0x62);
                        break;
                }
            }
            break;
        case 0xd5:
            if (a->mKind == 2) {
                if (a->func_020022a4() == 0xe5) {
                    a->mStateValue = 0;
                    a->SetState(0x5e);
                } else {
                    a->mSpeciesTimer = 0x528;
                }
            }
            break;
        default:
            if ((s32) a->mNoActionTimer < 0) {
                a->mNoActionTimer = 0;
            }
            break;
    }
    if (a->mMoveKind == 26) {
        a->SetAnimation(5);
    } else if (a->mFlying != 0 && a->vfunc_08()->y > 0) {
        a->SetAnimation(12);
    } else {
        a->SetAnimation(0);
    }
    if (a->mKind == 0 || a->mKind == 2) {
        if (a->GetIdleAction() == 8) {
            a->mUnk_680 = 1;
            a->mAlpha = 2;
            a->AdvanceFade();
        }
    }
    if (a->mKind == 2 && a->mMoveKind == 34) {
        a->mUnk_6a0 = a->mRecord->mUnk_28->mUnk_07;
        a->mUnk_06 = 2;
    }
    a->ApplyPokemonFlags(a->mPokemonFlags);
    if (a->mState == 0) {
        if (a->mKind == 2) {
            switch (a->mRecord->mUnk_30->mUnk_26) {
                case 1:
                    a->SetState(3);
                    return;
                case 2:
                    a->SetState((u16) a->GetRestState());
                    return;
                case 3:
                    if (func_0203bfa4(a) == 0) {
                        a->SetKind2IdleState();
                    }
                    return;
                default:
                    a->SetState(2);
                    return;
            }
        } else {
            a->SetState(2);
        }
    }
}

void func_0203c23c(Pokemon *a) {
    if (a->mHidden != 0 && (a->mUnk_84 & 1) == 0) {
        a->SpawnEffectPairBelow();
    }
    a->ResetActionFields();
    if (a->mKind == 2 && ShouldLeaveMap(a) != 0) {
        a->SetCollisionEnabled(0);
        a->ResetCaptureCount();
        a->SetState(0x5b);
        return;
    }
    if (func_0203bfa4(a) != 0) {
        return;
    }
    if (gGameData->mUnk_7468 != 0 || a->mUnk_464 != 0 || a->mUnk_474 != 0 || a->mUnk_468 != 0) {
        if (a->mState != 1) {
            a->SetState(1);
        }
        return;
    }
    if (a->mHiddenInObject != 0 && a->mHiddenInObjectTimer == 0) {
        a->StartFadeOut();
        return;
    }
    u32 b = a->mPokemonFlags;
    if ((b & 2) != 0) {
        a->ApplyCondition2();
        return;
    }
    if ((b & 0x10) != 0) {
        a->SetState(0x20);
        return;
    }
    if (a->mKind == 3) {
        a->SetState(0x63);
    } else if (a->mKind == 1) {
        s32 c = a->mFollowPoint.x;
        s32 d = a->mFollowPoint.z;
        Vec3 *p = a->vfunc_08();
        Vec3 *q = a->vfunc_08();
        if (ComputeLength2D(p->x - c, q->z - d) < 0x2000) {
            a->SetState((u16) a->GetRestState());
        } else {
            a->SetState(3);
        }
    } else if (a->mKind == 2) {
        a->SetKind2IdleState();
    } else if (a->mKind == 0) {
        a->SetKind0IdleState();
    }
}

int func_0203bfa4(Pokemon *a) {
    if (a->mSpeciesTimerExpired != 0) {
        a->mSpeciesTimerExpired = 0;
        switch (a->func_020022a4()) {
            case 6:
                RequestEffectFinishByOwner(&a->mUnk_00->mUnk_19b0, (s32) a);
                SetPokemonSpecies(a, 8);
                a->mSpeciesTimer = MapRandomBelow(60) + 0xe10;
                return 0;
            case 7:
                if (a->mKind == 2) {
                    a->SetState(0x5f);
                    return 1;
                }
                return 0;
            case 8:
                SetPokemonSpecies(a, 6);
                a->SetState(0x5f);
                return 1;
            case 0xdb: {
                if (a->mFlying != 0) {
                    if (a->mSpeciesTimer == 0) {
                        a->mSpeciesTimer = 1;
                    }
                    return 0;
                }
                a->mFlying = 1;
                a->SetState(0x58);
                return 1;
            }
            case 0xe5:
            case 0xe6:
            case 0xe8:
            case 0xea:
                if (a->mKind == 2) {
                    if (a->func_020043d8() == 0) {
                        a->mSpeciesTimer = 30;
                        break;
                    }
                    a->mStateValue = 0;
                    a->SetState(0x5e);
                    return 1;
                }
                break;
            case 0xcf:
                SetPokemonSpecies(a, 0xce);
                if (a->mUnk_00->mUnk_0374.mPulseKiriOn != 0) {
                    a->SetState(0x30);
                    return 1;
                }
                return 0;
            case 0x88:
                if (IsFullyInView(a) != 0) {
                    u16 *q;
                    a->mSpeciesTimer = MapRandomBelow(180) + 0xe10;
                    q = &a->mUnk_706;
                    *q = 0;
                    a->mUnk_704 = *q;
                    SetPokemonSpecies(a, 0x89);
                    a->SetState(0x60);
                    return 1;
                }
                if (a->mSpeciesTimer == 0) {
                    a->mSpeciesTimer = 1;
                }
                return 0;
            case 0x89: {
                u16 *q;
                a->mSpeciesTimer = MapRandomBelow(300) + 0x2d0;
                q = &a->mUnk_706;
                *q = 0;
                a->mUnk_704 = *q;
                SetPokemonSpecies(a, 0x88);
                return 0;
            }
            case 0x8c:
            case 0x8d:
                a->StopRecordEffect();
                a->SetState(0x62);
                return 1;
        }
    }
    if (a->func_020043d8() != 0 && a->mMoveKind == 30) {
        a->SetState(0x2e);
        return 1;
    }
    if (a->mKind == 2) {
        switch (a->func_020022a4()) {
            case 0xce: {
                MapWeatherLayers *q = &a->mUnk_00->mUnk_0374;
                if (q->mPulseKiriOn != 0) {
                    SetMapWeatherPulseKiri(q, 0, 60);
                }
                return 0;
            }
            case 0xcf:
                if (a->mUnk_00->mUnk_0374.mPulseKiriOn == 0) {
                    SetPokemonSpecies(a, 0xce);
                }
                return 0;
        }
    }
    return 0;
}
