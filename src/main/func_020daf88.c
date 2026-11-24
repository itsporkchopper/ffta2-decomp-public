#include "types.h"

typedef struct { s32 f0; void *f4; } G;
extern G gUiWindows;
extern s32 func_020e5c78(void);
extern void func_020e5cb8(void *);

void func_020daf88(void)
{
    if (gUiWindows.f4 == 0) return;
    if (func_020e5c78() != 4) return;
    func_020e5cb8(gUiWindows.f4);
}
