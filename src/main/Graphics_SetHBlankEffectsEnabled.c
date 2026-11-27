#include "types.h"
typedef struct { u32 a, b, c, d, e, f, g, h, i; } G;
extern G gGraphicsHBlankEffectState;
extern void OS_SetIrqFunction(u32 a, void (*f)(void));
extern void OS_EnableIrqMask(u32 a);
extern void GX_HBlankIntr(u32 a);
extern void OS_DisableIrqMask(u32 a);
extern void Graphics_HandleHBlankEffects(void);
void Graphics_SetHBlankEffectsEnabled(u32 on)
{
    vu16 *ime = (vu16 *)0x4000208;
    if (on) {
        if (gGraphicsHBlankEffectState.i == 0) {
            *ime;
            *ime = 0;
            OS_SetIrqFunction(2, Graphics_HandleHBlankEffects);
            OS_EnableIrqMask(2);
            GX_HBlankIntr(1);
            *ime;
            *ime = 1;
        }
        gGraphicsHBlankEffectState.i++;
    } else {
        if (--gGraphicsHBlankEffectState.i != 0) return;
        *ime;
        *ime = 0;
        OS_DisableIrqMask(2);
        GX_HBlankIntr(0);
        *ime;
        *ime = 1;
    }
}
