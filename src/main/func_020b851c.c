#include "types.h"

typedef struct {
    u32 a : 8;
    u32 b : 8;
    u32 c : 8;
    u32 d : 1;
    u32 e : 1;
    u32 rest : 6;
} W;

typedef struct { u16 id; u16 x; u32 y; } Ent;
typedef struct { u32 pad[8]; u32 flag : 1; } Rec;

extern s32 Unit_GetProperty(s32 o, s32 n);
extern Ent *Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void Mem_Free(void *p);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 func_020b6b4c(s32 a, void *p, s32 o, W *w);
extern Rec *AbilityData_GetRecord(s32 id);
extern void func_020b82fc(s32 a, s32 b, s32 c, s32 d, s32 e);

static inline BOOL z6(s32 a) { return Unit_GetProperty(a, 6) == 0; }

void func_020b851c(s32 a, s32 b, s32 c)
{
    Ent *buf;
    W w;
    u16 i;
    u32 n;
    u16 id;

    if (z6(a)) {
        return;
    }
    buf = Mem_AllocFromHeap(8, 0x100, 2, 0);
    MI_CpuFill8(&w, 0, 4);
    w.d = 0;
    w.e = 0;
    w.b = 0;
    w.a = Unit_GetProperty(a, 0xa);
    n = func_020b6b4c(0x20, buf, a, &w);
    i = 0;
    goto cond;
body:
    id = buf[i].id;
    if (id >= 1 && id <= 0x335) {
        Rec *r = AbilityData_GetRecord(id);
        if (r->flag == 0 && b == 0) {
        } else {
            func_020b82fc(a, 0xa, id, 0, c);
        }
    }
    i++;
cond:
    if (i < n) goto body;
    Mem_Free(buf);
}
