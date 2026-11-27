#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G gObjManager;

struct Obj { u8 pad0[0xc]; s32 type; };
extern void Obj_SetMessageWindowTextVisible(Obj *o, s32 a);
extern void Obj_SetFramedWindowTextVisible(Obj *o, s32 a);
extern void func_02052f38(Obj *o, s32 a);
void Obj_SetTextVisibility(Obj *o, s32 a)
{
    switch (o->type) {
    case 0: Obj_SetMessageWindowTextVisible(o, a); break;
    case 1: Obj_SetFramedWindowTextVisible(o, a); break;
    case 2: func_02052f38(o, a); break;
    case 3: break;
    }
}
