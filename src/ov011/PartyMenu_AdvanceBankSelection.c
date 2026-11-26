#include "types.h"

typedef struct {
    u8 pad[0x990];
    s16 h990;
    s16 cur;
    s16 h994;
    s16 h996;
} Bank;

typedef struct {
    s8 bank;
    volatile s8 n;
    u8 pad[6];
    Bank banks[8];
} St;

typedef struct { u8 pad[0x218]; St *st; } Obj;

extern s32 func_ov011_02139c18(Obj *, s32);

s32 PartyMenu_AdvanceBankSelection(Obj *o)
{
    St *st = o->st;
    s32 start = st->bank;
    s32 i = start;
    do {
        i = (i + 1) % st->n;
        if (i == start) {
            break;
        }
    } while (st->banks[i].h990 == 0);
    return func_ov011_02139c18(o, i);
}
