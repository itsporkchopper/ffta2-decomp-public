#include "types.h"
extern void Graphics_DisableMainScreenFadeOverlay(void);
s32 EventScript_OpDisableMainScreenFadeOverlay(void) { Graphics_DisableMainScreenFadeOverlay(); return 0x10; }
