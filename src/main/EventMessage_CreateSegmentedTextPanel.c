#include "types.h"
typedef struct { u8 pad[0x14]; u8 b14; u8 pad2[3]; u32 panelObject; } SegmentedTextPanelContext;
extern u32 UiObj_Create(s32 objectStorage, s32 size, void *handlerAddress, void *initMessage);
extern void EventMessage_HandleSegmentedTextPanelMessage(void);
void EventMessage_CreateSegmentedTextPanel(SegmentedTextPanelContext *panelContext)
{
    struct { u32 a; SegmentedTextPanelContext *o; u32 n; } initMessage;
    initMessage.o = panelContext;
    initMessage.n = panelContext->b14 + 1;
    panelContext->panelObject = UiObj_Create(0, 0x7c, EventMessage_HandleSegmentedTextPanelMessage, &initMessage);
}
