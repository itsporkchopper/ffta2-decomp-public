#include "event_script_context.h"
extern void EventScript_StartOpcodeSaveWriteTask(void);
extern s32 EventScript_PollOpcodeSaveWriteTask(void);
s32 EventScript_OpStartSaveWriteOverlayAndWait(EventScriptContext *opcodeContext, u8 *cmd) {
    EventScript_StartOpcodeSaveWriteTask();
    opcodeContext->waitPredicate = EventScript_PollOpcodeSaveWriteTask;
    return 0x15;
}
