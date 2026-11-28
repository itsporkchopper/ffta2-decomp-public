#include "event_script_opcode.h"
extern void Graphics_DisableMainScreenFadeOverlay(void);
s32 EventScript_OpDisableMainScreenFadeOverlay(EventScriptContext *context, u8 *command) { Graphics_DisableMainScreenFadeOverlay(); return 0x10; }
