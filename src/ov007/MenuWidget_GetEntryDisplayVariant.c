#include "types.h"
extern u32 MenuWidget_GetSavedEntryState(u32 entryId);
extern u32 MenuWidget_GroupHasEntryInStatesSevenEightOrTwelve(u32 entryId);
u32 MenuWidget_GetEntryDisplayVariant(u32 entryId)
{
    if (entryId == 0xffff) return 0;
    switch (MenuWidget_GetSavedEntryState(entryId)) {
    case 1:
    case 2:
        return 1;
    case 3:
    case 4:
    case 5:
    case 6:
    case 10:
    case 11:
        if (MenuWidget_GroupHasEntryInStatesSevenEightOrTwelve(entryId) != 0) return 3;
        return 2;
    case 7:
    case 8:
    case 12:
        return 3;
    case 9:
        return 4;
    case 13:
        return 5;
    default:
        return 0;
    }
}
