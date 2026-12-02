#include "menu_widget_flow.h"

typedef struct {
    u8 initialChoiceValue;
    MenuWidgetGridContentChoiceList *choiceData;
} MenuWidgetValueChoiceHostInitArgs;

typedef struct {
    s32 f0;
    MenuWidgetValueChoiceHostInitArgs *initArgs;
    s32 f8;
} MenuWidgetValueChoiceHostCreateMessage;

extern void MenuWidget_HandleValueChoiceHostMessage(void);
extern void *UiObj_Create(s32, s32, void *, void *);

void *MenuWidget_CreateValueChoiceHost(u8 initialChoiceValue, MenuWidgetGridContentChoiceList *choiceData)
{
    MenuWidgetValueChoiceHostCreateMessage createMessage;
    MenuWidgetValueChoiceHostInitArgs initArgs;
    initArgs.initialChoiceValue = initialChoiceValue;
    initArgs.choiceData = choiceData;
    createMessage.initArgs = &initArgs;
    return UiObj_Create(0, 0x90, MenuWidget_HandleValueChoiceHostMessage, &createMessage);
}
