#include "types.h"
typedef struct C { u8 p0[8]; u32 f8; void (*fc)(void *, u32, u32, u32); u32 f10; u32 f14; } C;
typedef struct S { u32 f0; u8 f4[1]; } S;
extern void *NNS_FndGetPrevListObject(void *l, void *c);
extern void NNS_FndRemoveListObject(void *l, void *c);
extern void func_0201b1d0(u32 a, u32 b);
extern void func_0201c6c4(void);
extern void func_0201c688(S *s);
void func_0201c520(S *s)
{
    void *o;
    u32 flag;
    C *c;
    flag = 0;
    o = NNS_FndGetPrevListObject(s->f4, 0);
    while (o != 0) {
        c = NNS_FndGetPrevListObject(o, 0);
        while (c != 0) {
            if (c->fc != 0) {
                c->fc((u8 *)c + 0x20, c->f8, c->f10, c->f14);
                flag = 1;
            }
            c = NNS_FndGetPrevListObject(o, c);
        }
        NNS_FndRemoveListObject(s->f4, o);
        o = NNS_FndGetPrevListObject(s->f4, 0);
    }
    func_0201b1d0(s->f0, 3);
    if (flag != 0) func_0201c6c4();
    func_0201c688(s);
}
