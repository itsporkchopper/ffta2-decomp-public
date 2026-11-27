#include "types.h"

typedef struct { s8 bank; } St;
typedef struct { u8 pad[0x218]; St *st; } Obj;

extern s32 PartyMenu_FindLastNonemptyBank(Obj *);

BOOL PartyMenu_IsLastNonemptyBankSelected(Obj *o)
{
    St *st = o->st;
    return st->bank == PartyMenu_FindLastNonemptyBank(o);
}
