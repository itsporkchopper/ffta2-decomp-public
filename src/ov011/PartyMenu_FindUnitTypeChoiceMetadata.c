#include "types.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
} Ent;

extern Ent *func_020cb494(s32);

Ent *PartyMenu_FindUnitTypeChoiceMetadata(u32 key) {
    s32 i = 0;
    goto cond;
body:
    {
        Ent *e = func_020cb494(i);
        if (e->b3 == key) {
            return e;
        }
        i++;
    }
cond:
    if (i < 0x42) goto body;
    return 0;
}
