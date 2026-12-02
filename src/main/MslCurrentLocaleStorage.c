#include "msl_locale.h"

MslLocale gMslCurrentLocale = {
    &gMslCLocaleTime,
    &gMslCLocaleCollation,
    &gMslCLocaleCharacterConversions,
};
