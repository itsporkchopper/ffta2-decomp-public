#include "types.h"

typedef struct {
    u16 f0, f2, f4, f6, f8;
    u8 fa;
    u8 fb_lo : 2;
    u8 fb_pad : 6;
    u8 pad[4];
    u16 f10;
    u16 pad2;
    u32 f14;
} G;
extern G gPad;

extern void Pad_Reset(void);

void func_0201eb1c(void)
{
    gPad.f14 = 1;
    Pad_Reset();
}
