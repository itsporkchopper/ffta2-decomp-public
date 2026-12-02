#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptNativeStartEffectSequenceWithParametersArgumentFormat[];
extern void MI_CpuFill8(void *, s32, u32);
extern u8 Unit_GetProperty(void *, s32);
extern void EfxPool_StartSequenceWithParameters(void *);
typedef struct { u8 pad[0x110]; void *currentEffectHandle; } BattleScriptContextAccess;
typedef struct { void *handle; u8 sequenceSelector, primaryAttachmentSlotCode, cameraFocusTileX, cameraFocusTileY; u8 reorderPrimaryAttachment : 1; u8 rest : 7; u8 p[3]; } EfxPoolSequenceStartRequestView;
s32 BattleScriptNative_StartEffectSequenceWithParameters(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 sequenceSelector, unit;
    s32 cameraFocusTileX, cameraFocusTileY;
    EfxPoolSequenceStartRequestView request;
    BattleScriptContextAccess *context = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeStartEffectSequenceWithParametersArgumentFormat, &sequenceSelector, &unit, &cameraFocusTileX, &cameraFocusTileY);
    MI_CpuFill8(&request, 0, 12);
    request.handle = context->currentEffectHandle;
    request.sequenceSelector = sequenceSelector;
    if (unit == 0) {
        request.primaryAttachmentSlotCode = 0;
    } else {
        request.primaryAttachmentSlotCode = Unit_GetProperty((void *)unit, 2);
        request.reorderPrimaryAttachment = 1;
    }
    request.cameraFocusTileX = cameraFocusTileX;
    request.cameraFocusTileY = cameraFocusTileY;
    EfxPool_StartSequenceWithParameters(&request);
    return 2;
}
