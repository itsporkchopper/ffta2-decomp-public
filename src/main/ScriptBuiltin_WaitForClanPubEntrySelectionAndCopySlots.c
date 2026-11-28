#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; u8 pad3[0x30]; u8 *f940; } G;
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern G *Battle_GetContext(void);
extern const char gScriptBuiltinWaitForClanPubEntrySelectionAndCopySlotsArgumentFormatStorage[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void ClanPub_RequestEntryHeaderCloseFromStateThree(void);
extern s32 ClanPub_CanReadEntrySelectionResult(void);
extern s32 ClanPub_HasEntrySelectionResult(void);
extern s32 ClanPub_GetSelectedEntryIndex(void);
extern void ClanPub_CopyWorkingEntrySlots(u8 *, s32);
s32 ScriptBuiltin_WaitForClanPubEntrySelectionAndCopySlots(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinWaitForClanPubEntrySelectionAndCopySlotsArgumentFormatStorage, &a);
    if (a != 0) ClanPub_RequestEntryHeaderCloseFromStateThree();
    for (;;) {
        Battle_GetContext()->vt->f(1);
        if (ClanPub_CanReadEntrySelectionResult() != 0) break;
    }
    if (ClanPub_HasEntrySelectionResult() == 0) {
        vmView->f208 = -1;
    } else {
        vmView->f208 = ClanPub_GetSelectedEntryIndex();
        ClanPub_CopyWorkingEntrySlots(Battle_GetContext()->f940 + 0x18, 6);
    }
    return 2;
}
