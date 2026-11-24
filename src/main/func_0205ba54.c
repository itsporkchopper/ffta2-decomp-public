#include "types.h"

typedef struct O {
    u8 pad[0xe4];
    void *fe4;
    u8 pade8[4];
    u16 fec;
} O;

extern s32 func_0205ec1c(O *);
extern void func_0205eca8(O *);
extern void *UnitActor_GetUnit(O *);
extern void func_020d399c(void *, void *, u32);

void func_0205ba54(O *o)
{
    if (func_0205ec1c(o) != 0) {
        func_0205eca8(o);
    } else {
        func_020d399c(UnitActor_GetUnit(o), o->fe4, o->fec);
    }
}
