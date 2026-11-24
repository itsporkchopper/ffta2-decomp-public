#include "types.h"
#pragma opt_lifetimes off
typedef struct { u8 b0; u8 pad[6]; u8 b7; u8 pad2[8]; } T;
typedef struct { s16 n; s16 pad; T t[1]; } A;
typedef struct N { struct N *next; u8 pad[4]; s32 f8; u32 fc; void *f10; void *f14; struct N *f18; } N;
#define R N
#define L N
typedef struct {
    u8 pad[8]; s32 f8; u32 fc; A *f10; R *f14; R *f18; u16 f1c; u16 pad3; u32 f20;
} O;
typedef struct {
    u8 pad[0x3dc0];
    void *f3dc0; void *f3dc4; void *f3dc8; void *f3dcc; void *f3dd0;
} C;
extern void Mem_Free(void *p);
extern void FileEntry_Close(void *p);
extern void *List_Remove(void *l, void *n);
extern L *List_FindByKey(void *l, u32 k);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void SpriteResource_ReleaseAnimation(C *c, O *o)
{
    s32 i;
    T *e;
    L *r;
    N *n;
    N *nx;
    u32 fl, id;
    o->f14->f8--;
    if (o->f14->f8 <= 0) {
        Mem_Free(o->f14->f10);
        c->f3dcc = List_Remove(c->f3dcc, o->f14);
        MI_CpuFill8(o->f14, 0, 0x18);
    }
    o->f18->f8--;
    if (o->f18->f8 <= 0) {
        Mem_Free(o->f18->f10);
        c->f3dc8 = List_Remove(c->f3dc8, o->f18);
        MI_CpuFill8(o->f18, 0, 0x18);
    }
    i = 0;
    e = (T *)((u8 *)o->f10 + 4);
    goto cond;
body:
    if (e->b0 == 1) {
        u32 k;
        fl = o->f20;
        id = o->f1c;
        if (fl & 1) {
            k = ((volatile T *)e)->b7 | (id << 16);
        } else {
            k = ((volatile T *)e)->b7 | (id << 16) | 0x80000000;
        }
        r = List_FindByKey(c->f3dc4, k);
        if (r == 0) {
            r = List_FindByKey(c->f3dd0, o->f1c);
            if (r != 0) {
                n = r->f18;
                goto icond;
ibody:
                {
                    nx = n->next;
                    if (n->fc == e->b7) {
                        n->f8--;
                        if (n->f8 <= 0) {
                            if (n->f10 != 0) Mem_Free(n->f10);
                            if (n->f14 != 0) FileEntry_Close(n->f14);
                            r->f18 = List_Remove(r->f18, n);
                            Mem_Free(n);
                        }
                    }
                    n = nx;
                }
icond:
                if (n != 0) goto ibody;
            }
        } else {
            r->f8--;
            if (r->f8 <= 0) {
                Mem_Free(r->f10);
                c->f3dc4 = List_Remove(c->f3dc4, r);
                MI_CpuFill8(r, 0, 0x18);
            }
        }
    }
    i++;
    e++;
cond:
    if (i < o->f10->n) goto body;
    o->f8--;
    if (o->f8 > 0) return;
    Mem_Free(o->f10);
    c->f3dc0 = List_Remove(c->f3dc0, o);
    MI_CpuFill8(o, 0, 0x28);
}
