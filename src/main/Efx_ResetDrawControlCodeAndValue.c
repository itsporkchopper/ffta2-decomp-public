#include "types.h"

typedef struct G { s32 f0, f4, f8, fc; } G;
extern G gEfxDrawControlCode;

void Efx_ResetDrawControlCodeAndValue(void)
{
    G *g = &gEfxDrawControlCode;
    g->f0 = 0;
    g->f8 = 0;
    g->fc = 0;
}
