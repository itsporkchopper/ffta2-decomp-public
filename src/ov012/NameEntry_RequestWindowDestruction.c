#include "types.h"

typedef struct { u8 pad[0x80]; s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; s32 b3 : 1; s32 b4 : 1; } O;

extern void UiObj_Destroy(O *);

static inline s32 chk(O *o) {
    return o ? o->b3 : 1;
}

void NameEntry_RequestWindowDestruction(O *o) {
    if (o == 0) return;
    if (chk(o) != 0) {
        if (o == 0) return;
        UiObj_Destroy(o);
        return;
    }
    if (o != 0) {
        if (!o->b2) {
            if (!o->b3) {
                o->b0 = 0;
                o->b1 = 1;
                o->b2 = 1;
            }
        }
    }
    o->b4 = 1;
}
