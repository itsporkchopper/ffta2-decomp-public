#include "types.h"
extern void Mem_Free(void *);
typedef struct T { u8 pad[0x124]; void *f124; } T;
s32 BattleScriptNative_DestroyUnitList(u8 *s)
{
    T *t = *(T **)(s + 0x2d0);
    if (t->f124 != 0) {
        Mem_Free(t->f124);
        t->f124 = 0;
    }
    return 2;
}
