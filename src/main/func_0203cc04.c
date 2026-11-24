#include "types.h"
typedef struct { u8 b0; u8 pad[6]; u8 b7; u8 pad2[8]; } T;
typedef struct { s16 n; s16 pad; T t[1]; } A;
typedef struct { u8 pad[8]; s32 f8; } R;
typedef struct {
    u8 pad[8];
    s32 f8; u32 fc; A *f10; R *f14; R *f18;
} X;
typedef struct { u8 pad[0x3dc4]; void *f3dc4; } C;
extern R *List_FindByKey(void *l, u32 k);
void func_0203cc04(X *o, C *c, u32 k)
{
    T *e;
    s32 i = 0;
    o->f8++;
    o->f14->f8++;
    o->f18->f8++;
    e = (T *)((u8 *)o->f10 + 4);
    goto cond;
body:
    if (e->b0 == 1) {
        R *r = List_FindByKey(c->f3dc4, e->b7 | (k << 16));
        if (r != 0) r->f8++;
    }
    e++;
    i++;
cond:
    if (i < o->f10->n) goto body;
}
