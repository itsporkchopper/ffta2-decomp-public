#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;
extern Obj *func_02053150(s32 id);

struct Obj { u8 pad0[0xc]; s32 type; };
extern void func_0204fc38(Obj *o, s32 a, s32 b);
extern void func_02050240(Obj *o, s32 a, s32 b);
extern void func_02051614(Obj *o, s32 a, s32 b);
void func_020535b4(s32 id, s32 a, s32 b)
{
    Obj *o = func_02053150(id);
    if (o == 0) return;
    switch (o->type) {
    case 0: func_0204fc38(o, a, b); break;
    case 1: func_02050240(o, a, b); break;
    case 2: func_02051614(o, a, b); break;
    case 3: break;
    }
}
