#include "Runtime/dynamic_cast.h"
#include "Runtime/string_append_and_compare.h"
#include "Runtime/type_info_classes.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

static inline BOOL HasSameTypeName(VtablePrefix *prefix, VtablePrefix *other) {
    VtablePrefix *otherPrefix = other;

    if (prefix != NULL) {
        std::type_info *typeInfo = prefix->mTypeInfo;
        std::type_info *otherType = otherPrefix->mTypeInfo;
        if (typeInfo != NULL) {
            return strcmp(typeInfo->mUnk_04, otherType->mUnk_04) == 0;
        }
    }
    return FALSE;
}

// Walks a class and its bases for the two subobjects of a dynamic cast
void SearchCastBases(u8 *object, ClassTypeView *classType, CastSearch *search) {
    VtablePrefix *prefix;
    s32 i;
    CastPathState saved;

    if (search->mSource == object && IsSameType(search->mSourceType, (std::type_info *) classType) != FALSE) {
        if (search->mPathPublic != 0) {
            search->mSourcePublic = TRUE;
        }
        if (search->mPathTarget == NULL) {
            return;
        }
        if (search->mDownTarget == NULL) {
            search->mDownTarget = search->mPathTarget;
        } else if (search->mDownTarget != search->mPathTarget) {
            search->mDownAmbiguous = TRUE;
        }
        if (search->mPublicBelowTarget != 0) {
            search->mDownPublic = TRUE;
        }
        return;
    }
    saved.mPathTarget = search->mPathTarget;
    saved.mPublicBelowTarget = search->mPublicBelowTarget;
    saved.mPathPublic = search->mPathPublic;
    if (IsSameType(search->mTargetType, (std::type_info *) classType) != FALSE) {
        if (search->mTarget == NULL) {
            search->mTarget = object;
        } else if (search->mTarget != object) {
            search->mTargetAmbiguous = TRUE;
        }
        if (search->mPathPublic != 0) {
            search->mTargetPublic = TRUE;
        }
        search->mPathTarget = object;
        search->mPublicBelowTarget = TRUE;
    }
    prefix = (VtablePrefix *) (classType->mVtable - 8);
    if (HasSameTypeName(prefix, &gVmiClassVtable) != FALSE) {
    L1:
        s32 baseCount = classType->mBaseCount;
        u8 publicBelow = search->mPublicBelowTarget;
        u8 pathPublic = search->mPathPublic;
        for (i = 0; i < baseCount; i++) {
            BaseEntry *base = &classType->mBases[i];
            if ((base->mOffsetFlags & BASE_PUBLIC) == 0) {
                search->mPublicBelowTarget = FALSE;
                search->mPathPublic = FALSE;
            }
            SearchCastBases((base->mOffsetFlags & BASE_VIRTUAL) != 0
                                ? object + *(s32 *) (*(u8 **) object + (base->mOffsetFlags >> BASE_OFFSET_SHIFT))
                                : object + (base->mOffsetFlags >> 8),
                            base->mType, search);
            search->mPublicBelowTarget = publicBelow;
            search->mPathPublic = pathPublic;
        }
    } else if (HasSameTypeName(prefix, &gSiClassVtable) != FALSE) {
    L2:
        SearchCastBases(object, classType->mBaseType, search);
    } else if (HasSameTypeName(prefix, &gClassVtable) == FALSE) {
        if (HasSameTypeName(prefix, &gVmiClassVtable) != FALSE) {
            goto L1;
        } else if (HasSameTypeName(prefix, &gSiClassVtable) != FALSE) {
            goto L2;
        }
    }
    search->mPathTarget = saved.mPathTarget;
    search->mPublicBelowTarget = saved.mPublicBelowTarget;
    search->mPathPublic = saved.mPathPublic;
}

extern "C" u8 *__dynamic_cast(u8 **object, std::type_info *sourceType, std::type_info *targetType) {
    VtablePrefix *prefix;
    CastSearch search;

    prefix = (VtablePrefix *) (*object - 8);
    if (prefix->mTypeInfo == NULL) {
        return NULL;
    }
    search.mSource = (u8 *) object;
    search.mSourceType = sourceType;
    search.mTargetType = targetType;
    search.mTarget = NULL;
    search.mTargetPublic = FALSE;
    search.mTargetAmbiguous = FALSE;
    search.mSourcePublic = FALSE;
    search.mDownTarget = NULL;
    search.mDownPublic = FALSE;
    search.mDownAmbiguous = FALSE;
    search.mPathTarget = NULL;
    search.mPublicBelowTarget = FALSE;
    search.mPathPublic = TRUE;
    SearchCastBases((u8 *) object + prefix->mOffsetToTop, (ClassTypeView *) prefix->mTypeInfo, &search);
    if (search.mDownTarget != NULL && search.mDownPublic != 0 && search.mDownAmbiguous == 0) {
        return search.mDownTarget;
    }
    if (search.mTarget != NULL && search.mTargetPublic != 0 && search.mSourcePublic != 0 &&
        search.mTargetAmbiguous == 0) {
        return search.mTarget;
    }
    return NULL;
}
