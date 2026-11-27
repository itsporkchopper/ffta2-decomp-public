#include "types.h"
typedef struct { u32 a, b, c, d; } V4;
typedef struct { V4 a, b, c, d; } M;
typedef struct { u8 pad[0x50]; V4 v50; V4 v60; } O;
extern M func_02031788(O *o, V4 *a, V4 *b);
M EfxElement_BuildMotionAlignmentMatrix(O *o)
{
    return func_02031788(o, &o->v60, &o->v50);
}
