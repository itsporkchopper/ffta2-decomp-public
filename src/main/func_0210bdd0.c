#include "types.h"
#pragma opt_propagation off

typedef struct {
    u8 pad[0x24];
    u8 sub[0x60];
    u16 h84;
} O;

extern void *UiElement_FindById(void *p, u32 id);
extern void *Msg_GetString(u32 a, u32 b, s32 *out);
extern void *func_0204b328(void *p);
extern void func_020b02dc(void *p, void *q, s32 v);

void func_0210bdd0(O *o, u32 v)
{
    s32 out;
    u32 x = 0x9858;
    void *p;
    void *q;

    out = 0;
    o->h84 = v;
    if (v != 0xffff) {
        x = (u16)(x + v);
    }
    p = UiElement_FindById(o->sub, 10);
    q = Msg_GetString(x, 0, &out);
    func_020b02dc(p, q, out);
    p = UiElement_FindById(o->sub, 11);
    if (q != 0) q = func_0204b328(q);
    func_020b02dc(p, q, out);
    p = UiElement_FindById(o->sub, 12);
    if (q != 0) q = func_0204b328(q);
    func_020b02dc(p, q, out);
}
