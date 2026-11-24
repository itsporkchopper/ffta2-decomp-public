#include "types.h"
extern struct { u32 p[3]; u32 f0c; } *gMapControl;
extern s32 func_0208f0d4(void);
extern s32 func_0208f268(void);
extern void func_0208f234(void);
extern void Mem_Free(void *);
void func_0208f074(void)
{
    if (func_0208f0d4() != 0) return;
    if (func_0208f268() == 0) {
        func_0208f234();
        gMapControl->f0c |= 2;
    } else {
        if (gMapControl != 0) Mem_Free(gMapControl);
        gMapControl = 0;
    }
}
