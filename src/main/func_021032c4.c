#include "types.h"
typedef struct { u8 pad[8]; s32 used; s32 id; u8 pad2[0x2c]; } E;
typedef struct { u8 pad[0xe8]; void *list; s32 cnt; } O;
extern E *func_02103290(O *o);
extern void func_02009594(void *p, s32 v, s32 n);
extern void *func_020415d8(void *list, void *e);
E *func_021032c4(O *o)
{
    E *e = func_02103290(o);
    if (e != 0) {
        func_02009594(e, 0, 0x38);
        o->cnt++;
        e->id = o->cnt;
        e->used++;
        o->list = func_020415d8(o->list, e);
    }
    return e;
}
