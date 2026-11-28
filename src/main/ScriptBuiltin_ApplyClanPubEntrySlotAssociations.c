#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; u8 pad2[0x30]; u8 *f940; } G;
extern G *Battle_GetContext(void);
extern void ClanPub_Noop(void);
extern void ClanPub_ApplyCurrentEntrySlotAssociations(void);
extern s32 MenuGraphics_InitializeClanPubUnitStrip(void);
s32 ScriptBuiltin_ApplyClanPubEntrySlotAssociations(void *vmContext, u32 functionId)
{
    ClanPub_Noop();
    for (;;) {
        if (MenuGraphics_InitializeClanPubUnitStrip() != 0) break;
        Battle_GetContext()->vt->f(1);
    }
    ClanPub_ApplyCurrentEntrySlotAssociations();
    return 2;
}
