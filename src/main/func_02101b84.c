#include "types.h"
typedef struct { u32 f0, f4, f8, fc; } G;
extern G data_02131cf0;
s32 func_02101b84(void)
{
    return data_02131cf0.f8 == 0;
}
