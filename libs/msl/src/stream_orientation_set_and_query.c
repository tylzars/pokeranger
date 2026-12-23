#include "stream_orientation_set_and_query.h"

int fwide(FILE *stream, int mode) {
    if (stream == 0 || stream->mKind == FILE_KIND_NONE) {
        return 0;
    }
    switch (stream->mWideMode) {
        case FILE_WIDE_MODE_UNSET:
            if (mode > 0) {
                stream->mWideMode = FILE_WIDE_MODE_POSITIVE;
            } else if (mode < 0) {
                stream->mWideMode = FILE_WIDE_MODE_NEGATIVE;
            }
            break;
        case FILE_WIDE_MODE_NEGATIVE:
            mode = -1;
            break;
        case FILE_WIDE_MODE_POSITIVE:
            mode = 1;
            break;
    }
    return mode;
}
