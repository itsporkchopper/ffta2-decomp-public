#include "types.h"

extern s8 data_02125a1c[];
extern u8 gLanguageResourceCodeUs[];
extern u8 gLanguageResourceCodeDe[];
extern u8 gLanguageResourceCodeEs[];
extern u8 gLanguageResourceCodeFr[];
extern u8 gLanguageFallbackResourceCodeUs[];

u8 *Language_GetResourceCode(void)
{
    switch (data_02125a1c[2]) {
    case 0:
        return gLanguageResourceCodeUs;
    case 1:
        return gLanguageResourceCodeDe;
    case 2:
        return gLanguageResourceCodeEs;
    case 3:
        return gLanguageResourceCodeFr;
    default:
        return gLanguageFallbackResourceCodeUs;
    }
}
