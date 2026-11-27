#pragma opt_propagation off
#include "types.h"

typedef struct {
    u32 a : 6;
    u32 id : 22;
    u32 type : 4;
    u32 f4;
    u32 f8;
    u8 pad_c[0xc];
    u8 f18;
} Slot;

extern struct { Slot slots[8]; u32 e0; u8 e4; } gEfxMapHandleEntries;
extern Slot *EfxMap_FindFreeHandleEntry(void);
extern u32 EfxMap_FindSharedResourceGroup(u32);
extern s32 EfxMap_BeginResourceLoad(Slot *);

u32 EfxMap_CreateLoadRequest(u32 arg)
{
    Slot *s;
    u32 z;

    s = EfxMap_FindFreeHandleEntry();
    if (s == 0) goto ret0;
    z = 0;
    gEfxMapHandleEntries.e0++;
    s->type = 3;
    s->id = (u16)gEfxMapHandleEntries.e0;
    s->a = 0;
    s->f4 = arg;
    s->f8 = z;
    s->f18 = z;
    s->f8 = EfxMap_FindSharedResourceGroup(arg);
    if (s->f8 != 0) {
        s->f18 = 5;
    } else {
        if (EfxMap_BeginResourceLoad(s) == 0) {
            *(u32 *)s = 0;
            s->f18 = 0;
            goto ret0;
        }
    }
    return *(u32 *)s;
ret0:
    return 0;
}
