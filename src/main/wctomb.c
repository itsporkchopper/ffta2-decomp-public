#include "msl_locale.h"

s32 wctomb(char *destination, u16 character)
{
    return gMslCurrentLocale.characterConversions->encodeWideCharacter(destination, character);
}
