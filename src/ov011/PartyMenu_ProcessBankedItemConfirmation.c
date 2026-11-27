#include "types.h"

typedef struct { u8 pad[0x7c]; u8 *sub; u8 pad2[0x218 - 0x80]; u8 *st; } Obj;
typedef struct { s32 a; s32 b; s32 c; } Msg;

extern void MapCursor_SetSuspended(s32);
extern void PartyMenu_EquipSelectedBankedItem(void *, void *);
extern void PartyMenu_SortInventoryAndRebuildBanks(void *);

s32 PartyMenu_ProcessBankedItemConfirmation(Obj *o, s32 flag)
{
    u8 *st = o->st;
    Msg m;
    if (st[3] == 0) {
        MapCursor_SetSuspended(0);
    }
    if (flag != 0) {
        return 0;
    }
    if (st[3] == 0) {
        u8 *s;
        s32 v;
        m.b = 0x8001;
        s = o->sub;
        if (s == 0) {
            v = 0;
        } else {
            v = *(s16 *)(s + 0x9e) * (*(s16 *)(s + 0xa6) + *(s16 *)(s + 0xa4))
                  + (*(s16 *)(s + 0xa8) + *(s16 *)(s + 0xa2));
        }
        m.c = v;
        PartyMenu_EquipSelectedBankedItem(o, &m);
    } else {
        PartyMenu_SortInventoryAndRebuildBanks(o);
        return 0;
    }
    return 1;
}
