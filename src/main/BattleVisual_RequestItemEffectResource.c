#include "item_data.h"

typedef struct { void *effectHandle; u16 itemId; u16 hitEffectId; u16 hitSoundId; u16 ha; } ItemEffectResourceEntry;

extern void *Efx_RequestMagicResource(u32 magicResourceId, u32 sequenceResourceIndex);
extern s32 ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(u32 itemId);

s32 BattleVisual_RequestItemEffectResource(u32 itemId, ItemEffectResourceEntry *resourceEntry)
{
    ItemDataRecord *itemData = ItemData_GetRecord(itemId);
    if (itemData->attackEffectId == 0) return 0;
    resourceEntry->effectHandle = Efx_RequestMagicResource(itemData->attackEffectId, itemData->hitEffectId);
    if (resourceEntry->effectHandle == 0) return 0;
    resourceEntry->itemId = itemId;
    resourceEntry->hitEffectId = itemData->hitEffectId;
    resourceEntry->hitSoundId = itemData->hitSoundId;
    if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(itemId) != 0) resourceEntry->ha = 0x20; else resourceEntry->ha = 0x1f;
    return 1;
}
