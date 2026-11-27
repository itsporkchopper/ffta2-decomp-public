#include "types.h"
extern struct { u32 pad[4]; u16 *p; } data_0212eff8;
extern u16 *UiTexture_RequestFaceById(u32 a, u32 b);
void EventScript_EnsureChoiceFaceTexture(u32 a, u32 b)
{
    u16 *r;
    if (data_0212eff8.p != 0) return;
    r = UiTexture_RequestFaceById(a, 0);
    data_0212eff8.p = r;
    if (r != 0 && b != 0) r[6] |= 0x8000;
}
