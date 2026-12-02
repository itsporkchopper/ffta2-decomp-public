#include "types.h"

typedef struct {
    u32 placementMode;
    u16 verticalOffset;
    u32 faceTextureEnabled;
    u32 revealDelayMode;
    u8 requestedWidth;
    u32 textAdvanceInputSuppressed : 1;
    u32 f1 : 1;
    u32 closeSoundSuppressed : 1;
} SideSlidingMessageWindowParameters;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void Msg_CopyRecord(u32 messageId, void *recordOut);
extern u32 Obj_CreateSideSlidingMessageWindow(void *inputWindowParams, void *inputMessageRecord);

void Shop_CreateMessageWindow(u32 *out, u32 messageId)
{
    SideSlidingMessageWindowParameters windowParameters;
    u32 messageRecord[4];
    MI_CpuFill8(&windowParameters, 0, 0x18);
    windowParameters.placementMode = 1;
    windowParameters.faceTextureEnabled = 1;
    windowParameters.revealDelayMode = 1;
    windowParameters.requestedWidth = 0xfa;
    windowParameters.verticalOffset = 0x12;
    windowParameters.textAdvanceInputSuppressed = 1;
    windowParameters.closeSoundSuppressed = 1;
    Msg_CopyRecord(messageId, messageRecord);
    *out = Obj_CreateSideSlidingMessageWindow(&windowParameters, messageRecord);
}
