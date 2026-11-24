#include "types.h"

extern void ItemInfo_RequestDetailView(u32 a);
extern void ItemInfo_SetAbilityCategory(u32 a);

void ItemInfo_ShowAbilityCategory(u32 abilityCategory)
{
    ItemInfo_RequestDetailView(4);
    ItemInfo_SetAbilityCategory(abilityCategory);
}
