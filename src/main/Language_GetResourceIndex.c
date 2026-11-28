#include "types.h"

extern s8 gLanguageResourceIndexLeadingBytes[];

s32 Language_GetResourceIndex(void)
{
    return gLanguageResourceIndexLeadingBytes[2];
}
