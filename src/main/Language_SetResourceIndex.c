#include "types.h"

extern s8 gLanguageResourceIndexLeadingBytes[];

void Language_SetResourceIndex(s8 resourceLanguageIndex)
{
    gLanguageResourceIndexLeadingBytes[2] = resourceLanguageIndex;
}
