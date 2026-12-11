#include "s_copysign.h"

// magnitude with the sign bit of sign.
double copysign(double magnitude, double sign) {
    __HI(magnitude) = (__HI(magnitude) & 0x7fffffff) | (__HI(sign) & 0x80000000);
    return magnitude;
}
