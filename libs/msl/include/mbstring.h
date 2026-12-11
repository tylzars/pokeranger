#pragma once

typedef unsigned short wchar_t;

#ifdef __cplusplus
extern "C" {
#endif

int wctomb(char *dst, wchar_t wc);

#ifdef __cplusplus
}
#endif
