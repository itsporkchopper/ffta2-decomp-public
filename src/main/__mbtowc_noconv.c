#include "msl_locale.h"

s32 __mbtowc_noconv(u16 *destination, const char *source, u32 maxBytes)
{
    if (source == 0) return 0;
    if (maxBytes == 0) return -1;
    if (destination != 0) *destination = (u8)*source;
    if (*source == 0) return 0;
    return 1;
}
