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
    s8 n;
    u8 pad[6];
    Bank banks[8];
} St;

typedef struct { u8 pad[0x218]; St *st; } Obj;

extern s32 PartyMenu_SelectBank(Obj *, s32);

s32 PartyMenu_SelectPreviousNonemptyBank(Obj *o)
{
    St *st = o->st;
    s32 start = st->bank;
    s32 i = start;
    do {
        i--;
        if (i < 0) {
            i = st->n - 1;
        }
        if (i == start) {
            break;
        }
    } while (st->banks[i].h990 == 0);
    return PartyMenu_SelectBank(o, i);
}
