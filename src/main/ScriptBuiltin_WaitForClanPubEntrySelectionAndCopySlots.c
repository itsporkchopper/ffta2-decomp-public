#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinWaitForClanPubEntrySelectionAndCopySlotsArgumentFormatStorage[];
extern void ClanPub_RequestEntryHeaderCloseFromStateThree(void);
extern s32 ClanPub_CanReadEntrySelectionResult(void);
extern s32 ClanPub_HasEntrySelectionResult(void);
extern s32 ClanPub_GetSelectedEntryIndex(void);
extern void ClanPub_CopyWorkingEntrySlots(u8 *, s32);
s32 ScriptBuiltin_WaitForClanPubEntrySelectionAndCopySlots(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 requestHeaderClose;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinWaitForClanPubEntrySelectionAndCopySlotsArgumentFormatStorage, &requestHeaderClose);
    if (requestHeaderClose != 0) ClanPub_RequestEntryHeaderCloseFromStateThree();
    for (;;) {
        Battle_GetContext()->task->yield(1);
        if (ClanPub_CanReadEntrySelectionResult() != 0) break;
    }
    if (ClanPub_HasEntrySelectionResult() == 0) {
        vmView->intResult = -1;
    } else {
        vmView->intResult = ClanPub_GetSelectedEntryIndex();
        ClanPub_CopyWorkingEntrySlots((*(u8 * *)&Battle_GetContext()->entrySlotWorkBuffer) + 0x18, 6);
    }
    return 2;
}
