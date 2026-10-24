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

extern struct { Slot slots[8]; u32 e0; u8 e4; } data_02127f28;
extern Slot *func_02023be0(void);
extern u32 func_02023b74(u32);
extern s32 func_020238c0(Slot *);

u32 func_020232b8(u32 arg)
{
    Slot *s;
    u32 z;

    s = func_02023be0();
    if (s == 0) goto ret0;
    z = 0;
    data_02127f28.e0++;
    s->type = 3;
    s->id = (u16)data_02127f28.e0;
    s->a = 0;
    s->f4 = arg;
    s->f8 = z;
    s->f18 = z;
    s->f8 = func_02023b74(arg);
    if (s->f8 != 0) {
        s->f18 = 5;
    } else {
        if (func_020238c0(s) == 0) {
            *(u32 *)s = 0;
            s->f18 = 0;
            goto ret0;
        }
    }
    return *(u32 *)s;
ret0:
    return 0;
}
