#include "types.h"
typedef struct { u16 requestOperand; } MenuWidgetMessageRequestInitStorage;
typedef struct { u32 x; MenuWidgetMessageRequestInitStorage *initArgs; u32 y; } MenuWidgetCreateMessageStorage;
extern void MenuWidget_HandleMessageRequestHostMessage(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void UiObj_Create(u32 a, u32 b, void *c, void *d);
void MenuWidget_CreateMessageRequestHost(u16 requestOperand)
{
    MenuWidgetMessageRequestInitStorage initStorage;
    MenuWidgetCreateMessageStorage createMessage;
    MI_CpuFill8(&initStorage, 0, 2);
    initStorage.requestOperand = requestOperand;
    createMessage.initArgs = &initStorage;
    UiObj_Create(0, 0x8c, MenuWidget_HandleMessageRequestHostMessage, &createMessage);
}
