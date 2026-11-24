#include "types.h"

typedef struct {
    u8 pad0[4];
    void *f4;
    u8 pad8[0x35];
    u8 f3d;
} Ch;

typedef struct {
    u8 pad0[8];
    u16 f8;
    u8 padA[0xe];
    u32 f18;
    u8 pad1c[8];
} E;

extern E data_02124224[];
extern void func_0201b4d0(void *p);
extern Ch *NNS_FndGetNextListObject(void *list, void *prev);
extern void func_0201ba20(Ch *c);
extern Ch *func_0201ba58(u32 a);
extern void func_0201b97c(void *list, Ch *c);

Ch *func_0201b7a0(Ch **p, u32 idx, s32 prio)
{
    E *e = &data_02124224[idx];
    Ch *c;
    if (*p != 0) {
        func_0201b4d0(p);
    }
    if (e->f8 >= e->f18) {
        c = NNS_FndGetNextListObject(e, 0);
        if (c == 0) {
            return 0;
        }
        if (prio < c->f3d) {
            return 0;
        }
        func_0201ba20(c);
    }
    c = func_0201ba58(prio);
    if (c == 0) {
        return 0;
    }
    func_0201b97c(e, c);
    *(Ch **)c = (Ch *)p;
    *p = c;
    return c;
}
