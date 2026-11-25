#include "types.h"

extern void Title_ApplyLanguageChoice(u32 a)
{
    switch (a) {
    case 1:
        Language_SetResourceIndex(2);
        break;
    case 2:
        Language_SetResourceIndex(3);
        break;
    case 0:
        Language_SetResourceIndex(0);
        break;
    }
}
