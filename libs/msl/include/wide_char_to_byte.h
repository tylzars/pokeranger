#pragma once


typedef unsigned short wchar_t;

#define _WCHAR_T_DEFINED

#ifdef __cplusplus
extern "C" {
#endif

int wctomb(char *dst, wchar_t wc);

#ifdef __cplusplus
}
#endif
