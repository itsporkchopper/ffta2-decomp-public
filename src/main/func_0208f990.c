#include "types.h"
typedef struct { u32 p[3]; s32 f0c; } G;
extern G *data_0212eea8;
extern s32 func_0208f200(void);
extern void func_020d602c(void);
void func_0208f990(void)
{
    if (func_0208f200() == 0) return;
    if (((data_0212eea8->f0c << 25) >> 31) == 0) return;
    func_020d602c();
}
