#include "types.h"

typedef struct { s8 bank; } St;
typedef struct { u8 pad[0x218]; St *st; } Obj;

BOOL PartyMenu_IsBankSelectionAtStart(Obj *o)
{
    switch (o->st->bank) {
    default:
        return 0;
    case 0:
        return 1;
    }
}
