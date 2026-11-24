#include "types.h"

extern BOOL UnitActor_IsFogEnabled(void *o);
extern void func_0203ed9c(void *a, u32 b);

typedef struct {
    u8 pad[0x10];
    void *f10;
} Q;

typedef struct {
    u8 pad[0x74];
    Q *f74;
    u8 pad2[0xda - 0x78];
    u16 da;
} O;

BOOL UnitActor_SetFogEnabled(O *o, u32 v)
{
    BOOL old = UnitActor_IsFogEnabled(o);
    if (v != 0) {
        o->da |= 0x10;
    } else {
        o->da &= ~0x10;
    }
    if (o->f74 != 0) {
        func_0203ed9c(o->f74->f10, v);
    }
    return old;
}
