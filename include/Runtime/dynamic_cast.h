#pragma once

#include "types.h"

namespace std {
class type_info;
}
// Low bits and shift of a base entry offset word
#define BASE_VIRTUAL 1
#define BASE_PUBLIC 2
#define BASE_OFFSET_SHIFT 8

struct VtablePrefix {
    /* 00 */ s32 mOffsetToTop;
    /* 04 */ std::type_info *mTypeInfo;
};

struct ClassTypeView;

struct BaseEntry {
    /* 00 */ ClassTypeView *mType;
    /* 04 */ s32 mOffsetFlags;
};

struct ClassTypeView {
    /* 00 */ VtablePrefix *mVtable;
    /* 04 */ std::type_info *mName;
    /* 08 */ ClassTypeView *mBaseType;
    /* 0c */ s32 mBaseCount;
    /* 10 */ BaseEntry mBases[1];
};

struct CastSearch {
    /* 00 */ u8 *mSource;
    /* 04 */ std::type_info *mSourceType;
    /* 08 */ std::type_info *mTargetType;
    /* 0c */ u8 *mTarget;
    /* 10 */ u8 mTargetPublic;
    /* 11 */ u8 mTargetAmbiguous;
    /* 12 */ u8 mSourcePublic;
    /* 14 */ u8 *mDownTarget;
    /* 18 */ u8 mDownPublic;
    /* 19 */ u8 mDownAmbiguous;
    /* 1c */ u8 *mPathTarget;
    /* 20 */ u8 mPublicBelowTarget;
    /* 21 */ u8 mPathPublic;
};

struct CastPathState {
    /* 00 */ u8 *mPathTarget;
    /* 04 */ s32 mPublicBelowTarget;
    /* 08 */ s32 mPathPublic;
};

extern VtablePrefix gVmiClassVtable;
extern VtablePrefix gSiClassVtable;
extern VtablePrefix gClassVtable;

extern "C" u8 *__dynamic_cast(VtablePrefix **object, std::type_info *sourceType, std::type_info *targetType);
void SearchCastBases(u8 *object, ClassTypeView *classType, CastSearch *search);
