#include "types.h"
typedef struct { u32 f0, f4, f8, fc; u8 f10; } G;
extern G gMenuGraphicsControl;
void MenuGraphics_AdvanceSubOamCursor(void)
{
    gMenuGraphicsControl.f10++;
}
