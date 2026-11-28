#include "types.h"

extern s8 gLanguageResourceIndexLeadingBytes[];

s32 Language_GetLeadingByteZero(void)
{
    return gLanguageResourceIndexLeadingBytes[0];
}
