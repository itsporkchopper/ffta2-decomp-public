#include "item_data.h"
#include "unit.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
extern u32 Unit_GetDataProperty(Unit *unit, u32 propertyId);
extern u32 SaveData_GetByteVariable(u32 variableIndex);

u32 Unit_CalculateDerivedProperty(Unit *unit, u16 *equipmentOverride, s32 kind)
{
    ItemDataRecord *itemData;
    s32 i;
    u32 cap;
    u32 sum;
    u32 itemId;
    u32 property7cApplies;

    cap = 0x63;
    sum = 0;
    property7cApplies = 1;

    switch (kind) {
    case 0x21:
        cap = 1000 - property7cApplies;
        break;
    case 0x22:
        cap = 1000 - property7cApplies;
        break;
    case 0x23:
        cap = 1000 - property7cApplies;
        break;
    case 0x24:
        cap = 1000 - property7cApplies;
        break;
    case 0x11:
        cap = 0x95;
        break;
    case 0x5d:
        cap = 0x61;
        break;
    case 0x5e:
        cap = 0x61;
        break;
    }

    i = 0;
    goto cond;
body:
    if (equipmentOverride != 0) {
        itemId = equipmentOverride[i];
    } else {
        itemId = unit->equippedItemIds[i];
    }
    if (itemId == 0) goto next;
    itemData = ItemData_GetRecord(itemId);
    switch (kind) {
    case 0x75:
        sum += itemData->unk_18;
        break;

    case 0x5d:
        cap = 0x61;
        sum += itemData->unk_19;
        break;
    case 0x5e:
        cap = 0x61;
        sum += itemData->unk_1a;
        break;
    case 0x11:
        sum += itemData->unk_17;
        cap = 0x95;
        break;
    case 0x21:
        if (itemId == 0x3f) sum += SaveData_GetByteVariable(5);
        sum += itemData->unk_13;
        if (itemData->equipLocation == ITEM_LOCATION_01) {
            if (itemData->type != ITEM_TYPE_1A) property7cApplies = 0;
        }
        cap = 0x3e7;
        break;
    case 0x22:
        if (itemId == 0x152) sum += SaveData_GetByteVariable(6);
        sum += itemData->unk_14;
        cap = 0x3e7;
        break;
    case 0x23:
        sum += itemData->unk_15;
        cap = 0x3e7;
        break;
    case 0x24:
        sum += itemData->unk_16;
        cap = 0x3e7;
        break;
    case 0x5b:
        if (itemData->unk_12 == 0x44) return 3;
        break;
    case 0x5c:
        if (itemData->unk_12 == 0x43) return 5;
        if (itemData->unk_12 == 0x42) return 3;
        break;    }
next:
    i++;
cond:
    if (i < 5) goto body;

    if (kind > 0 && kind < 0x2a) {
        if (kind == 0x21 || kind == 0x23) {
            u32 scaledBaseProperty = Unit_GetProperty(unit, kind) * 25 / 100;
            if (kind == 0x21 && property7cApplies != 0) sum += Unit_GetDataProperty(unit, 0x7c);
            sum += scaledBaseProperty;
        } else if (kind == 0x22 || kind == 0x24) {
            sum += Unit_GetProperty(unit, kind) * 25 / 100;
        } else {
            sum += Unit_GetProperty(unit, kind);
        }
        if (sum > cap) sum = cap;
        return sum;
    }
    if (kind == 0x75) {
        sum = sum + 100 - Unit_GetDataProperty(unit, kind);
        if (sum > cap) sum = cap;
        return sum;
    }
    sum += Unit_GetDataProperty(unit, kind);
    if (sum > cap) sum = cap;
    return sum;
}
