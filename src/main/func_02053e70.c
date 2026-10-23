#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;
extern Obj *func_02053150(s32 id);
typedef struct { u32 b : 1; } F;
typedef struct { u8 n; u8 pad[7]; s16 h[4]; F fl[4]; } T;
struct Obj { u8 pad0[0xc]; s32 type; u8 pad[0x318 - 0x10]; T t; };
extern void func_0204cdb4(s32 a, s32 b);
extern void func_0205668c(s32 id, u32 a);
extern void func_020566b0(s32 id, u32 a);
void func_02053e70(s32 id, u32 i, s32 on)
{
    Obj *o = func_02053150(id);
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
            func_0204cdb4(t->h[i], 0x4210);
        } else {
            t->fl[i].b = 0;
            func_0204cdb4(t->h[i], 0x7fff);
        }
        break;
    case 1:
        n = o->t.n;
        t = &o->t;
        if (i >= n) return;
        if (on != 0) {
            t->fl[i].b = 1;
            func_0204cdb4(t->h[i], 0x4210);
        } else {
            t->fl[i].b = 0;
            func_0204cdb4(t->h[i], 0x7fff);
        }
        break;
    case 2:
        if (on != 0) func_0205668c(id, i);
        else func_020566b0(id, i);
        break;
    }
}
