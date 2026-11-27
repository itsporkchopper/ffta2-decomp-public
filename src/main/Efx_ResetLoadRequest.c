#include "types.h"
typedef struct { u32 a, b, c, d; } E;
extern E gEfxFirstLoadRequestInUse[];
extern void EfxLoadRequest_Reset(E *e);
void Efx_ResetLoadRequest(u32 i)
{
    EfxLoadRequest_Reset(&gEfxFirstLoadRequestInUse[i]);
}
