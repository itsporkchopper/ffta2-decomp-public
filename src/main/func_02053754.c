#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;
extern Obj *func_02053150(s32 id);

struct Obj { u8 pad[0x268]; s32 f268; u32 pad2; u32 fl : 1; };
extern void func_0204eabc(Obj *o);
void func_02053754(s32 *p)
{
    Obj *o = func_02053150(*p);
    if (o == 0) return;
    func_0204eabc(o);
    o->fl = 1;
    o->f268 = (s32)p;
}
