#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G gObjManager;
extern Obj *Obj_FindById(s32 id);

struct Obj { u8 pad0[0xc]; s32 type; u8 pad[0x31b - 0x10]; u8 f31b; };
u32 Obj_GetWindowChoiceIndexById(s32 id)
{
    Obj *o = Obj_FindById(id);
    if (o != 0) {
        switch (o->type) {
        case 0: return o->f31b;
        case 1: return o->f31b;
        case 2: return 0;
        }
    }
    return 0;
}
