#include "types.h"

typedef struct {
    void *p[4];
    u8 pad[0x50 - 0x10];
    s32 w50;
} St;

typedef struct { u8 pad[0x218]; St *st; } Obj;

extern void func_020a18a4(u32, void *);
extern void func_020b039c(void *);

s32 func_ov011_0213ac9c(Obj *o)
{
    St *st = o->st;
    s32 i;
    if (st == 0) {
        return 0;
    }
    if (st->w50 != -1) {
        func_020a18a4(1, &st->w50);
        st->w50 = -1;
    }
    i = 0;
    goto cond;
body:
    if (st->p[i] != 0) {
        func_020b039c(st->p[i]);
    }
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
