#include "types.h"
typedef struct { u16 f0; u16 f2; u8 f4, f5, f6; u8 p[0x100 - 7 + 0xa8 - 0]; u16 fa8; } G;
typedef struct { u8 p[0x11]; u8 f11; u8 q[2]; u16 f14; } T;
extern G *gMapControl;
extern T *gMapControlData;
extern s32 Map_IsInitialized(void);
extern s32 Map_IsUnloadedOrUninitialized(void);

static inline void set1(u16 a, u8 *b)
{
    gMapControl->f2 = a;
    if (b != 0) {
        gMapControl->f4 = b[0];
        gMapControl->f5 = b[1];
        gMapControl->f6 = b[2];
    } else {
        gMapControl->f4 = 0;
        gMapControl->f5 = 0;
        gMapControl->f6 = 0xff;
    }
}

#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
void Map_RequestLoad(u16 a, u8 *b)
{
    s32 i;
    if (Map_IsInitialized() == 0) return;
    if (Map_IsUnloadedOrUninitialized() == 0) return;
    set1(a, b);
    if (gMapControl->f5 == 4) gMapControl->f5 = 0;
    i = 0;
    ((u16 *)((u8 *)gMapControl + 0x100))[0xa8 / 2] = i;
    goto cond;
body:
    if (gMapControl->f2 == ((T *)((u8 *)gMapControlData + i * 0x14))->f14) {
        ((u16 *)((u8 *)gMapControl + 0x100))[0xa8 / 2] = i;
        goto done;
    }
    i++;
cond:
    if (i < gMapControlData->f11) goto body;
done:
    gMapControl->f0 = 3;
}
