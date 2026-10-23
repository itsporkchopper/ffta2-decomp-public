#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;
extern Obj *func_02053150(s32 id);

struct Obj { u8 pad0[0xc]; s32 type; u8 pad[0x350 - 0x10]; u32 : 1; u32 b1 : 1; };
void func_02053e10(s32 id, u32 v)
{
    Obj *o = func_02053150(id);
    if (o == 0) return;
    switch (o->type) {
    case 0: o->b1 = v; break;
    case 1: o->b1 = v; break;
    case 2: break;
    }
}
