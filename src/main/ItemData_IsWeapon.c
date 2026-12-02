#include "item_data.h"

/* Types 1-25: ITEM_TYPE_01 through ITEM_TYPE_19. */
BOOL ItemData_IsWeapon(s32 itemId)
{
    switch (ItemData_GetRecord(itemId)->type) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
        return 1;
    default:
        return 0;
    }
}
