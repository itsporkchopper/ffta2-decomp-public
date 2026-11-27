#include "types.h"
extern void EventScript_StartOpcodeSaveWriteTask(void);
extern void EventScript_PollOpcodeSaveWriteTask(void);
s32 EventScript_OpStartSaveWriteOverlayAndWait(u8 *self, u8 *cmd) {
    EventScript_StartOpcodeSaveWriteTask();
    *(void **)(self + 0x1c) = (void *)EventScript_PollOpcodeSaveWriteTask;
    return 0x15;
}
