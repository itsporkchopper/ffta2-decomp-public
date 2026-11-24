#include "types.h"
typedef struct { u8 pad[2]; s8 n; } It;
extern It *Inventory_FindEntry(u32 id);
s32 Unit_SetEquipmentSlot(u8 *o, u32 idx, u32 id, s32 flag)
{
    It *p;
    if (id < 1 || id > 0x19b) return 0;
    *(u16 *)(o + idx * 2 + 0x44) = id;
    if (flag != 0) {
        p = Inventory_FindEntry(id);
        if (p->n < 99) p->n++;
    }
    return 1;
}
