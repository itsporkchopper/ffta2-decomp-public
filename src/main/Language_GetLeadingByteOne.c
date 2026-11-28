#include "types.h"

extern s8 gLanguageResourceIndexLeadingBytes[];

s32 Language_GetLeadingByteOne(void)
{
    return gLanguageResourceIndexLeadingBytes[1];
}
