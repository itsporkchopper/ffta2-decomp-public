#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 padc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 pad28; u32 f2c; u32 f30; u32 f34; u32 f38; } data_02132634;
extern struct { u32 f0; u32 pad; u32 f8; } data_02132bc4;
extern void Sound_PlayMenuEffect(s32 a);

void func_02111568(void)
{
    if (data_02132bc4.f0 == 4 && data_02132bc4.f8 == 2) {
        if (data_02132634.f1 > 1) {
            if (data_02132634.f0 == 0) {
                data_02132634.f0 = data_02132634.f1 - 1;
            } else {
                data_02132634.f0 = data_02132634.f0 - 1;
            }
            data_02132634.f30 = 1;
            Sound_PlayMenuEffect(8);
        }
    }
}
