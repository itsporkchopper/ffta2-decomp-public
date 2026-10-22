#include "types.h"

typedef struct {
    s8 state;
    u8 f1;
    u8 idx;
    u8 type;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
} Ent;
typedef struct {
    u32 type : 3;
    u32 off : 24;
    u32 top : 5;
    u32 lo : 16;
    u32 hi : 16;
} T;

extern Ent data_0212622c[];

extern void func_02009594(void *p, u32 v, u32 n);
extern void func_02009650(void *src, void *dst, u32 n);
extern void func_0201fa3c(u32 a, u32 *x, u32 *y, u32 *z);

Ent *func_0201fce4(u8 *a, u32 b, s32 c, u32 d)
{
    u32 o18;
    u32 o14;
    u32 o10;
    T ta;
    T tb;
    s32 i;
    Ent *e;
    T *pa;
    T *pb;
    func_02009594(&ta, 0, 8);
    func_02009594(&tb, 0, 8);
    func_02009650(a + 4 + c * 6, &ta, 6);
    func_02009650(a + 4 + (c + 1) * 6, &tb, 6);
    pa = &ta;
    pb = &tb;
    e = data_0212622c;
    i = 0;
    goto cond;
body:
    if (e->state == 0) {
        e->idx = i;
        func_0201fa3c(b, &o18, &o10, &o14);
        e->type = pa->type;
        if (e->type == 0) {
            e->f8 = (pb->off - pa->off) << 2;
            e->fc = 0;
        } else {
            e->f8 = (pb->top + pa->lo) << 7;
            e->fc = o18;
        }
        e->f4 = o10 + (pa->off << 2);
        e->state = 1;
        e->f1c = 0;
        e->f1 = d;
        return e;
    }
    i++;
    e++;
cond:
    if (i < 0x60) goto body;
    return 0;
}
