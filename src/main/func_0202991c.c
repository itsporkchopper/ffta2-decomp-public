#include "types.h"
typedef struct { u8 pad[0x1d4]; u8 a[0x11]; struct { u8 f0:1; u8 f1:1; } f1e5; u8 pad2[0x6e]; u8 b[0x11]; struct { u8 f0:1; u8 f1:1; } f265; } D;
typedef struct { u8 pad[0xe0]; D *d; u8 pad2[0x10]; u16 f4; u8 pad3[0x9e]; u32 f194; u32 f198; } S;
extern u32 Curve_EvaluateChannel(u8 *a, u32 b);
extern void func_02029d4c(u8 *a, u32 b);
extern void func_02029990(S *a, u32 b);
void func_0202991c(S *self)
{
    D *d = self->d;
    if (d->f1e5.f1) { self->f194 = Curve_EvaluateChannel(d->a, 0); }
    if (d->f265.f1) { self->f198 = Curve_EvaluateChannel(d->b, 0); }
    func_02029d4c((u8 *)self + 0xfc, self->f4);
    func_02029d4c((u8 *)self + 0x148, self->f4);
    func_02029990(self, 0);
}
