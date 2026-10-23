#include "types.h"
typedef struct Obj Obj;
struct Obj { s32 pad0; Obj *next; s32 id; s32 type; };
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;
extern Obj *func_02053150(s32 id);
extern void func_0204fa0c(Obj *o);
extern void func_0205005c(Obj *o);
extern void func_02050d24(Obj *o);
extern void func_020530a8(Obj *o);
extern void func_02052fd4(Obj *o, s32 f);
extern void func_02085914(Obj *o, List *l);
extern void func_020858ac(Obj *o, List *l);
extern void func_021144c8(s32 a, Obj *o);
void func_0205361c(s32 *p)
{
    Obj *o;
    if (*p == -1 || data_021299e8.list == 0) {
        *p = -1;
        return;
    }
    o = func_02053150(*p);
    if (o == 0) return;
    switch (o->type) {
    case 0:
        func_0204fa0c(o);
        func_02085914(o, data_021299e8.list);
        break;
    case 1:
        func_0205005c(o);
        func_02085914(o, data_021299e8.list);
        break;
    case 2:
        func_02050d24(o);
        func_02085914(o, data_021299e8.list);
        break;
    case 3:
        func_020530a8(o);
        func_02052fd4(o, 1);
        func_020858ac(o, data_021299e8.list);
        func_021144c8(4, o);
        break;
    }
    data_021299e8.list->n--;
    *p = -1;
}
