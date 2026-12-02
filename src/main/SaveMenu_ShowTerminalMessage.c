#include "pad.h"


extern void Touch_Disable(void);
extern void Obj_ShowMessageAndWaitForClose(void *task, void *messageId, u32 yPlacementOperand, u32 backgroundQuadEnabled, u32 initialDelayTicks, u32 titleSelector, u32 textControllerAdvanceFlags);

typedef struct { u8 pad[0xc]; void (*yield)(u32 a); } O;

void SaveMenu_ShowTerminalMessage(O *task, void *messageId)
{
    Pad_Disable();
    Touch_Disable();
    Obj_ShowMessageAndWaitForClose(task, messageId, 0x40, 0, 8, 0, 0);
    for (;;) {
        task->yield(1);
    }
}
