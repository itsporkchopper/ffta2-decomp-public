#include "types.h"

typedef struct { u8 pad[6]; u8 b6; } Q;
typedef struct { Q *f0; s32 f4; } T;
typedef struct { u8 pad[0x82]; u8 b82; } R;
extern R *func_020e6268(s32);
extern void UiWindow_OpenRequest(R *);

R *func_020daa9c(T *t)
{
    R *r = func_020e6268(t->f4);
    r->b82 = t->f0->b6;
    UiWindow_OpenRequest(r);
    return r;
}
