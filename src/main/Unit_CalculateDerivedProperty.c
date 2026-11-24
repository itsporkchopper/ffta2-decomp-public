#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct {
    u8 p0[0x44];
    u16 equipment[5];
} UnitEquipmentView;

extern u32 Unit_GetProperty(UnitEquipmentView *u, u32 n);
extern u32 Unit_GetDataProperty(UnitEquipmentView *u, u32 n);
extern u8 *ItemData_GetRecord(u32 id);
extern u32 SaveData_GetByteVariable(u32 n);

u32 Unit_CalculateDerivedProperty(UnitEquipmentView *unit, u16 *equipmentOverride, s32 kind)
{
    u8 *itemData;
    s32 i;
    u32 cap;
    u32 sum;
    u32 id;
    u32 flag;

    cap = 0x63;
    sum = 0;
    flag = 1;

    switch (kind) {
    case 0x21:
        cap = 1000 - flag;
        break;
    case 0x22:
        cap = 1000 - flag;
        break;
    case 0x23:
        cap = 1000 - flag;
        break;
    case 0x24:
        cap = 1000 - flag;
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
        id = equipmentOverride[i];
    } else {
        id = unit->equipment[i];
    }
    if (id == 0) goto next;
    itemData = ItemData_GetRecord(id);
    switch (kind) {
    case 0x75:
        sum += itemData[0x18];
        break;

    case 0x5d:
        cap = 0x61;
        sum += itemData[0x19];
        break;
    case 0x5e:
        cap = 0x61;
        sum += itemData[0x1a];
        break;
    case 0x11:
        sum += itemData[0x17];
        cap = 0x95;
        break;
    case 0x21:
        if (id == 0x3f) sum += SaveData_GetByteVariable(5);
        sum += itemData[0x13];
        if (itemData[6] == 1) {
            if (*(u16 *)itemData != 0x1a) flag = 0;
        }
        cap = 0x3e7;
        break;
    case 0x22:
        if (id == 0x152) sum += SaveData_GetByteVariable(6);
        sum += itemData[0x14];
        cap = 0x3e7;
        break;
    case 0x23:
        sum += itemData[0x15];
        cap = 0x3e7;
        break;
    case 0x24:
        sum += itemData[0x16];
        cap = 0x3e7;
        break;
    case 0x5b:
        if (itemData[0x12] == 0x44) return 3;
        break;
    case 0x5c:
        if (itemData[0x12] == 0x43) return 5;
        if (itemData[0x12] == 0x42) return 3;
        break;    }
next:
    i++;
cond:
    if (i < 5) goto body;

    if (kind > 0 && kind < 0x2a) {
        if (kind == 0x21 || kind == 0x23) {
            u32 scaledBaseProperty = Unit_GetProperty(unit, kind) * 25 / 100;
            if (kind == 0x21 && flag != 0) sum += Unit_GetDataProperty(unit, 0x7c);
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
