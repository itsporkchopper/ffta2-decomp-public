#include "types.h"

extern s8 data_02125a1c[];

void Language_SetResourceIndex(s8 resourceLanguageIndex)
{
    data_02125a1c[2] = resourceLanguageIndex;
}
