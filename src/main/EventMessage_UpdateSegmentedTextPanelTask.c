#include "event_message_task.h"
#include "event_script_task.h"
#include "types.h"
extern const char gEventMessageSegmentedTextPanelLayoutNameStorage[];
extern u32 EventMessage_IsSegmentedTextPanelExitRequested(void);
extern void EfxPool_BeginSharedEfxLoad(s32 resourceId);
extern u32 UiLayout_Load(const char *resourceName, s32 allocationMode);
extern s32 EfxPool_IsSharedEfxLoadReady(void);
extern s32 UiResource_AreLoadsComplete(void);
extern void EventMessage_CreateSegmentedTextPanel(EventMessageSegmentedPanelContext *panelContext);
extern void EfxPool_CreateSharedEfxInstance(void);
extern void EventMessage_RequestSegmentedTextPanelDestroy(EventMessageSegmentedPanelContext *panelContext);
extern void EfxPool_RequestSharedEfxFadeOut(void);
extern s32 EventMessage_PollSegmentedTextPanelAbsent(EventMessageSegmentedPanelContext *panelContext);
extern s32 EfxPool_PollSharedEfxFadeOut(void);
extern void UiResource_FreeLoadedData(u32 resourceData);
void EventMessage_UpdateSegmentedTextPanelTask(TaskRecord *task)
{
    EventMessageSegmentedPanelContext *context = task->context;
    if (context == 0) return;
    switch (context->state) {
    case 0:
        if (EventMessage_IsSegmentedTextPanelExitRequested() != 0) {
            context->state = 4;
            return;
        }
        EfxPool_BeginSharedEfxLoad(context->effectSelector + 1);
        context->layoutResource = UiLayout_Load(gEventMessageSegmentedTextPanelLayoutNameStorage, 2);
        context->state = 1;
        return;
    case 1:
        if (EfxPool_IsSharedEfxLoadReady() == 0) return;
        if (UiResource_AreLoadsComplete() == 0) return;
        EventMessage_CreateSegmentedTextPanel(context);
        EfxPool_CreateSharedEfxInstance();
        context->state = 2;
        return;
    case 2:
        if (context->elapsedTicks < 0x1c0) {
            context->elapsedTicks++;
            if (EventMessage_IsSegmentedTextPanelExitRequested() == 0) return;
        }
        context->state = 3;
        EventMessage_RequestSegmentedTextPanelDestroy(context);
        EfxPool_RequestSharedEfxFadeOut();
        return;
    case 3:
        if (EventMessage_PollSegmentedTextPanelAbsent(context) == 0) return;
        if (EfxPool_PollSharedEfxFadeOut() != 0) context->state = 4;
        return;
    case 4:
        UiResource_FreeLoadedData(context->layoutResource);
        EventScript_FinalizeTaskContext(task);
        Task_Kill(task);
        gEventMessageTaskState.segmentedPanelTask = 0;
        return;
    }
}
