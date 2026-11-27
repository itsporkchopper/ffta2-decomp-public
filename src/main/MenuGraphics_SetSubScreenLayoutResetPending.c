#include "types.h"
typedef struct { u32 f0, f4, f8, fc, f10, f14; } G;
extern G data_021318ec;
void MenuGraphics_SetSubScreenLayoutResetPending(u32 v)
{
    data_021318ec.f4 = v;
}
