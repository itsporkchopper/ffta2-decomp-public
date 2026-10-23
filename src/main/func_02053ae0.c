#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;
extern Obj *func_02053150(s32 id);

struct Obj { u8 pad0[0xc]; s32 type; u8 pad[0x68c - 0x10]; u8 n; u8 p1; u8 sel; u8 p2[0x69c - 0x68f]; u16 h[1]; };
u32 func_02053ae0(s32 id, u32 v)
{
    Obj *o = func_02053150(id);
    if (o != 0 && o->type == 2) {
        s32 i;
        i = 0;
        goto cond;
body:
        if (v == o->h[i]) return (u8)i;
        i++;
cond:
        if (i < ((volatile Obj *)o)->n) goto body;
    }
    return 0;
}
