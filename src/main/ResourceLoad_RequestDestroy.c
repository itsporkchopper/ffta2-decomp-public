#include "types.h"

typedef struct O {
    u32 pad[0x20];
    u32 f80_0 : 1;
    u32 rest : 31;
    u8 f84;
} O;

extern void UiObj_Destroy(O *o);

void ResourceLoad_RequestDestroy(O *o)
{
    if (o == 0) return;
    if (o->f84 == 1) {
        UiObj_Destroy(o);
        return;
    }
    o->f80_0 = 1;
}
