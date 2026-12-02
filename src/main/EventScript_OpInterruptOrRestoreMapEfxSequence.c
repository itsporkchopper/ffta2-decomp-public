#include "event_script_opcode.h"
#include "save_data.h"
extern u8 *EventScript_GetSceneLoadParameters(void); /* &SaveSceneLoadParameters.paletteVariantSelector, base + 4 */
extern void EfxMapController_InterruptOrRestoreSequence(u32 interrupt, u32 b);
s32 EventScript_OpInterruptOrRestoreMapEfxSequence(EventScriptContext *scriptContext, u8 *command) {
    s32 commandFlags, interrupt;
    u8 *sceneLoadParameters = EventScript_GetSceneLoadParameters();
    commandFlags = command[2];
    interrupt = (commandFlags & 1) == 0;
    if (((SaveSceneLoadParameters *)(sceneLoadParameters - 4))->mapEffectResourceId != 0) EfxMapController_InterruptOrRestoreSequence(interrupt, ((commandFlags >> 1) & 1) == 0);
    return 0x10;
}
