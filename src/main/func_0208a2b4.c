#include "types.h"

typedef struct { u8 pad[0x48]; s32 f48; } G;
extern G data_0212ee2c;
extern s32 func_0201db30(s32, void *, s32, s32);
extern void func_0208a2a8(void);

void func_0208a2b4(void)
{
    G *g = &data_0212ee2c;
    if (g->f48 != 0) return;
    g->f48 = func_0201db30(5, func_0208a2a8, 0x2000, 0xb0);
}
