#include "types.h"
typedef struct { u8 pad[0xc]; u8 fc[1]; } Q;
typedef struct { u8 pad[0x108]; Q *q; } G;
extern G *gMapControl;
extern BOOL func_02090f08();
u8 *func_02090f8c(void)
{
    if (func_02090f08() == 0) return 0;
    return gMapControl->q->fc;
}
