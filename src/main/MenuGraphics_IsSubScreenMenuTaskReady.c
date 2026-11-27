#include "types.h"
typedef struct { u32 f0, f4, f8, fc, f10, f14; } G;
extern G data_021318ec;
u32 MenuGraphics_IsSubScreenMenuTaskReady(void)
{
    return data_021318ec.fc;
}
