#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G gObjManager;
extern Obj *Obj_FindById(s32 id);
typedef struct { u32 b : 1; } F;
typedef struct { u8 n; u8 pad[7]; s16 h[4]; F fl[4]; } T;
struct Obj { u8 pad0[0xc]; s32 type; u8 pad[0x318 - 0x10]; T t; };
extern void TextObject_SetColorById(s32 a, s32 b);
extern void Obj_DisableChoiceById(s32 id, u32 a);
extern void Obj_EnableChoiceById(s32 id, u32 a);
void Obj_SetChoiceDisabledWithTextColorById(s32 id, u32 i, s32 on)
{
    Obj *o = Obj_FindById(id);
    T *t;
    u32 n;
    if (o == 0) return;
    switch (o->type) {
    case 0:
        n = o->t.n;
        t = &o->t;
        if (i >= n) return;
        if (on != 0) {
            t->fl[i].b = 1;
            TextObject_SetColorById(t->h[i], 0x4210);
        } else {
            t->fl[i].b = 0;
            TextObject_SetColorById(t->h[i], 0x7fff);
        }
        break;
    case 1:
        n = o->t.n;
        t = &o->t;
        if (i >= n) return;
        if (on != 0) {
            t->fl[i].b = 1;
            TextObject_SetColorById(t->h[i], 0x4210);
        } else {
            t->fl[i].b = 0;
            TextObject_SetColorById(t->h[i], 0x7fff);
        }
        break;
    case 2:
        if (on != 0) Obj_DisableChoiceById(id, i);
        else Obj_EnableChoiceById(id, i);
        break;
    }
}
