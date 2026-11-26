#include "types.h"

typedef struct {
    u8 pad0[0x6e];
    u8 b6e;
    u8 b6f;
} Item;

typedef struct {
    u8 pad0[8];
    Item *item[0x180];
    s8 n;
    s8 cur;
} Self;

Item *PartyMenu_FindEntryAtTile(Self *self, u32 a, u32 b) {
    s32 i = 0;
    goto cond;
body:
    {
        Item *it = self->item[i];
        if (it->b6e == a && it->b6f == b) {
            return it;
        }
    }
    i++;
cond:
    if (i < ((volatile Self *)self)->n) goto body;
    return 0;
}
