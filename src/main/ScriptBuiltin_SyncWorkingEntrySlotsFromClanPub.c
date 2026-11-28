#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0x3dd0]; s32 f3dd0; u8 pad2[0xc000 + 0x90c - 0x3dd4]; Vt *vt; u8 pad3[0x30]; u32 *f940; } G;
extern G *Battle_GetContext(void);
extern u32 ClanPub_CopyWorkingEntrySlots(void *, u32);
extern void Battle_ReplaceWorkingEntrySlotUnits(void);
s32 ScriptBuiltin_SyncWorkingEntrySlotsFromClanPub(void *vmContext, u32 functionId)
{
    u32 b[6];
    s32 i;
    s32 d = 0;
    ClanPub_CopyWorkingEntrySlots(b, 6);
    i = 0;
    goto cond;
body:
    if (b[i] != Battle_GetContext()->f940[i]) { d = 1; goto out; }
    i++;
cond:
    if (i < 6) goto body;
out:
    if (d != 0) {
        goto wc;
wb:
        Battle_GetContext()->vt->f(1);
wc:
        if (Battle_GetContext()->f3dd0 != 0) goto wb;
        ClanPub_CopyWorkingEntrySlots(Battle_GetContext()->f940 + 6, 6);
        Battle_ReplaceWorkingEntrySlotUnits();
    }
    return 2;
}
