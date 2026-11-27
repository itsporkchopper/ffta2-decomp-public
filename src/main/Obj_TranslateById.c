#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G gObjManager;
extern Obj *Obj_FindById(s32 id);

struct Obj { u8 pad0[0xc]; s32 type; };
extern void Obj_TranslateMessageWindow(Obj *o, s32 a, s32 b);
extern void Obj_TranslateFramedWindow(Obj *o, s32 a, s32 b);
extern void Obj_TranslateListWindow(Obj *o, s32 a, s32 b);
void Obj_TranslateById(s32 id, s32 a, s32 b)
{
    Obj *o = Obj_FindById(id);
    if (o == 0) return;
    switch (o->type) {
    case 0: Obj_TranslateMessageWindow(o, a, b); break;
    case 1: Obj_TranslateFramedWindow(o, a, b); break;
    case 2: Obj_TranslateListWindow(o, a, b); break;
    case 3: break;
    }
}
