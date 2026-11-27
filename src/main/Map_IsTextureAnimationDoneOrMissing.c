#include "types.h"
typedef struct { u8 p[8]; u16 f8; } H;
extern H *func_0208c3f0();
BOOL Map_IsTextureAnimationDoneOrMissing(s32 a)
{
    H *h = func_0208c3f0(a);
    if (h == 0) return 1;
    return h->f8 == 0;
}
