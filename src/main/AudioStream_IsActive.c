#include "types.h"

extern s8 data_021277e7;

BOOL AudioStream_IsActive(void)
{
    if (data_021277e7 != 0) {
        return 1;
    }
    return 0;
}
