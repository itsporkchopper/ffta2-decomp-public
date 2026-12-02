#include "item_data.h"

s32 BattleVisual_ShouldOverrideItemEffectSound(s32 itemId) {
    switch (ItemData_GetRecord(itemId)->type) {
    case ITEM_TYPE_0F: case ITEM_TYPE_10: case ITEM_TYPE_11:
    case ITEM_TYPE_13: case ITEM_TYPE_18:
        return 1;
    default:
        return 0;
    }
}
