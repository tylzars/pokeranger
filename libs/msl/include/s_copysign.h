#pragma once

#define __HI(x) *(1 + (int *) &x)

#ifdef __cplusplus
extern "C" {
#endif

double copysign(double magnitude, double sign);

#ifdef __cplusplus
}
#endif
