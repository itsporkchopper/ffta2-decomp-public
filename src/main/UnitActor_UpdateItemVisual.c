#include "item_data.h"
#include "sprite_resource.h"
#include "unit_actor.h"
extern void UnitActor_SetAnimationLayerVisible(UnitActor *actor, s32 animationId, s32 layerIndex, s32 visible);
void UnitActor_UpdateItemVisual(UnitActor *actor, s32 animationId, s32 b, s32 c)
{
    ItemDataRecord *s1 = ItemData_GetRecord(b);
    ItemDataRecord *s2 = ItemData_GetRecord(c);
    if (s1->spriteId == s2->spriteId) {
        actor->animationEntry->animation->layers[1].paletteIndexOffset = s2->unk_07;
        return;
    }
    UnitActor_SetAnimationLayerVisible(actor, animationId, 1, 0);
    UnitActor_SetAnimationLayerVisible(actor, animationId, 2, 1);
}
