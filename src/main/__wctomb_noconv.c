#include "msl_locale.h"

s32 __wctomb_noconv(char *destination, u16 character)
{
    if (destination == 0) return 0;
    *destination = (char)character;
    return 1;
}
