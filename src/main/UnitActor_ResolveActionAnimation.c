#include "types.h"
typedef struct { u16 itemType; u8 pad[6]; u16 spriteResourceId; } UnitActorActionItemVisualPrefixView;
extern UnitActorActionItemVisualPrefixView *ItemData_GetRecord(s32 itemId);
extern u32 UnitActor_GetUnit(u32 actor);
extern s32 Unit_GetFootprintAndRenderVariant(u32 unit);
u32 UnitActor_ResolveActionAnimation(u32 actor, s32 animationSelector, s32 itemId, s32 animationVariant, u16 *layerResourceIdOut, u16 *layerAnimationIdOut)
{
    UnitActorActionItemVisualPrefixView *itemRecord;
    *layerResourceIdOut = 0;
    *layerAnimationIdOut = 0;
    switch (animationSelector) {
    case 0xffff:
        if (itemId == 0) {
            switch (animationVariant) {
            case 0: return 0xb;
            case 1: return 0xc;
            case 2: return 0xd;
            default: return 0xff;
            }
        }
        itemRecord = ItemData_GetRecord(itemId);
        *layerResourceIdOut = itemRecord->spriteResourceId;
        switch (animationVariant) {
        case 0: *layerAnimationIdOut = 0; break;
        case 2: *layerAnimationIdOut = 2; break;
        default: *layerAnimationIdOut = 1; break;
        }
        switch (itemRecord->itemType) {
        case 14:
            switch (animationVariant) {
            case 0: return 0xb;
            case 2: return 0xd;
            default: return 0xc;
            }
        case 1: case 2: case 3: case 4: case 5:
        case 7: case 8: case 9:
            switch (animationVariant) {
            case 0: return 0x21;
            case 2: return 0x23;
            default: return 0x22;
            }
        case 6: case 10:
            switch (animationVariant) {
            case 0: return 0x24;
            case 2: return 0x26;
            default: return 0x25;
            }
        case 15: case 16: case 17:
            switch (animationVariant) {
            case 0: return 0x27;
            case 2: return 0x29;
            default: return 0x28;
            }
        case 11: case 12: case 13: case 18:
        case 21: case 22: case 23: case 25:
            switch (animationVariant) {
            case 0: return 0x2a;
            case 2: return 0x2c;
            default: return 0x2b;
            }
        case 19: case 20:
            switch (animationVariant) {
            case 0: return 0x2d;
            case 2: return 0x2f;
            default: return 0x2e;
            }
        case 24:
            return 0xf;
        default:
            return 0xc;
        }
    case 0xfffd:
        if (itemId == 0) return 0x44;
        *layerAnimationIdOut = 5;
        itemRecord = ItemData_GetRecord(itemId);
        *layerResourceIdOut = itemRecord->spriteResourceId;
        switch (itemRecord->itemType) {
        case 14:
            return 0x44;
        case 1: case 2: case 3: case 4: case 5:
        case 7: case 8: case 9:
            return 0x45;
        case 6: case 10:
            return 0x46;
        case 15: case 16: case 17:
            return 0x47;
        case 11: case 12: case 13: case 18:
        case 21: case 22: case 23: case 25:
            return 0x48;
        case 19: case 20:
            return 0x2e;
        case 24:
            return 0xf;
        default:
            return 0xc;
        }
    case 0xfffc:
        if (itemId == 0) return 0x41;
        itemRecord = ItemData_GetRecord(itemId);
        *layerResourceIdOut = itemRecord->spriteResourceId;
        *layerAnimationIdOut = 4;
        return 0x41;
    case 0xfffb:
        if (itemId == 0) return 9;
        itemRecord = ItemData_GetRecord(itemId);
        *layerResourceIdOut = itemRecord->spriteResourceId;
        *layerAnimationIdOut = 3;
        return 9;
    case 0xfffa:
        if (Unit_GetFootprintAndRenderVariant(UnitActor_GetUnit(actor)) == 0) return 0x42;
        return 0x23;
    case 0xff:
    case 0xfffe:
        return 0xff;
    case 0xfff9:
        if (itemId != 0) {
            itemRecord = ItemData_GetRecord(itemId);
            *layerResourceIdOut = itemRecord->spriteResourceId;
            *layerAnimationIdOut = 6;
        }
        return 0x32;
    default:
        return animationSelector;
    }
}
