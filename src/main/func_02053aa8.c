#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;
extern Obj *func_02053150(s32 id);

struct Obj { u8 pad0[0xc]; s32 type; u8 pad[0x68e - 0x10]; u8 f68e; u8 p2[0x69c - 0x68f]; u16 h[1]; };
u32 func_02053aa8(s32 id)
{
    Obj *o = func_02053150(id);
    if (o != 0 && o->type == 2) return o->h[o->f68e];
    return 0;
}
