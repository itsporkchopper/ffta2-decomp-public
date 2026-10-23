#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;

struct Obj { u8 pad0[0xc]; s32 type; };
extern void func_0204feb4(Obj *o, s32 a);
extern void func_02050748(Obj *o, s32 a);
extern void func_02052f38(Obj *o, s32 a);
void func_02053980(Obj *o, s32 a)
{
    switch (o->type) {
    case 0: func_0204feb4(o, a); break;
    case 1: func_02050748(o, a); break;
    case 2: func_02052f38(o, a); break;
    case 3: break;
    }
}
