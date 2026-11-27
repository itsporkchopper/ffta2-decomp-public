#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0x3dd0]; s32 f3dd0; u8 pad2[0x9db8 - 0x3dd4]; u8 f9db8[0xc000 + 0x90c - 0x9db8]; Vt *vt; u8 pad3[0x30]; s32 *f940; } G;
extern G *Battle_GetContext(void);
extern void ClanPub_CopySlotEvaluationCodes(s32 *, u8 *, s32);
extern s32 UnitActor_AreAllQueuesEmpty(u8 *);
extern void UnitActor_ApplyPreviewAnimationByUnit(s32, u32, s32);
extern void UnitActor_ConfigureWorkingEntryAnimationByUnit(s32, u32, s32, s32);
void Battle_ApplyWorkingEntryAnimations(s32 a, s32 flag)
{
    u8 buf[8];
    s32 *p;
    u8 *bp;
    s32 i;
    s32 r;
    if (flag != 0) {
        ClanPub_CopySlotEvaluationCodes(Battle_GetContext()->f940 + 6, buf, 6);
        p = Battle_GetContext()->f940 + 6;
    } else {
        ClanPub_CopySlotEvaluationCodes(Battle_GetContext()->f940, buf, 6);
        p = Battle_GetContext()->f940;
    }
    goto c1;
b1: Battle_GetContext()->vt->f(1);
c1: if (Battle_GetContext()->f3dd0 != 0) goto b1;
    goto c2;
b2: Battle_GetContext()->vt->f(1);
c2: if (Battle_GetContext() == 0) r = 1; else r = UnitActor_AreAllQueuesEmpty(Battle_GetContext()->f9db8);
    if (r == 0) goto b2;
    bp = buf;
    i = 0;
    goto c4;
b4: if (p[i] != 0) {
        if (i == 0) UnitActor_ApplyPreviewAnimationByUnit(p[i], bp[i], a);
        else UnitActor_ConfigureWorkingEntryAnimationByUnit(p[i], bp[i], 0, a);
    }
    i++;
c4: if (i < 6) goto b4;
    goto c3;
b3: Battle_GetContext()->vt->f(1);
c3: if (Battle_GetContext() == 0) r = 1; else r = UnitActor_AreAllQueuesEmpty(Battle_GetContext()->f9db8);
    if (r == 0) goto b3;
}
