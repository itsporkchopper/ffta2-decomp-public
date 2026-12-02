#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void ClanPub_Noop(void);
extern void ClanPub_ApplyCurrentEntrySlotAssociations(void);
extern s32 MenuGraphics_InitializeClanPubUnitStrip(void);
s32 ScriptBuiltin_ApplyClanPubEntrySlotAssociations(void *vmContext, u32 functionId)
{
    ClanPub_Noop();
    for (;;) {
        if (MenuGraphics_InitializeClanPubUnitStrip() != 0) break;
        Battle_GetContext()->task->yield(1);
    }
    ClanPub_ApplyCurrentEntrySlotAssociations();
    return 2;
}
