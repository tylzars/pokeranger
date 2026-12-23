#pragma once

#include "types.h"

char *strrchr(char *bytes, s32 letter);

char *strchr(const char *bytes, s32 letter);
s32 strncmp(const void *left, const char *right, u32 count);

char *strcat(char *out, const char *source);
s32 strcmp(const char *left, const char *right);

char *strncpy(char *dest, const char *src, u32 count);

char *strcpy(char *destBytes, const char *srcBytes);
