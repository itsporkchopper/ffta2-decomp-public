#include "types.h"
typedef struct { u16 a; u16 b; } P;
typedef struct { u8 pad[4]; u16 n; P p[1]; } O;
u8 *UiResource_FindLayoutById(O *o, u32 k) {
    P *p;
    s32 i;
    u32 b;
    u32 a;
    i = 0;
    p = o->p;
    goto cond;
body:
    a = p->a;
    b = p->b;
    p++;
    if (b == k) {
        return (u8 *)o + a;
    }
    i++;
cond:
    if (i < ((volatile O *)o)->n) goto body;
    return 0;
}
