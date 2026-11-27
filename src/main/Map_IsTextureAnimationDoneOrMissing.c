#include "types.h"
typedef struct { u8 p[8]; u16 f8; } H;
extern H *Map_FindTextureAnimationById();
BOOL Map_IsTextureAnimationDoneOrMissing(s32 a)
{
    H *h = Map_FindTextureAnimationById(a);
    if (h == 0) return 1;
    return h->f8 == 0;
}
