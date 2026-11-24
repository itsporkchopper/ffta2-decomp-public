#include "types.h"

typedef struct {
    u8 pad[0x30];
    u16 h30;
} T;

typedef struct {
    u8 pad[0x24];
    u8 f24[0x5c];
    u32 f80;
    u8 pad84;
    u8 b85;
} O;

extern T data_0211af78[];

extern void *UiElement_FindById(void *p, s32 v);
extern void func_020b039c(void *p);
extern void func_020dd620(void *o);

#pragma opt_propagation off
void func_020dd6b4(O *o)
{
    T *t;
    if (o == 0) {
        return;
    }
    t = &data_0211af78[o->b85];
    func_020b039c(UiElement_FindById(o->f24, t->h30));
    func_020dd620(o);
    o->f80 = 0;
}
