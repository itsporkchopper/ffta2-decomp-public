#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;
extern Obj *func_02053150(s32 id);

struct Obj { u8 pad0[0xc]; s32 type; u8 pad[0x270 - 0x10]; u32 fl; };
extern void func_02053980(Obj *o, s32 a);
void func_020539dc(s32 id, s32 a)
{
    Obj *o = func_02053150(id);
    if (o == 0) return;
    if (a != 0) {
        o->fl &= ~0x4;
        func_02053980(o, 0);
        if (((o->fl << 27) >> 31) == 1 && o->type == 1) o->fl &= ~0x10;
    } else {
        o->fl |= 0x4;
        func_02053980(o, 1);
        if (o->type == 1) o->fl |= 0x10;
    }
}
