#pragma opt_lifetimes off
#include "types.h"

extern void MenuWidget_InitializeEntryGroupCountdownForEvaluation(u32 a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MenuWidget_StoreEntryEvaluationSummary(u32 id, void *buf, u32 v);
extern void MenuWidget_ExpireEntryGroupCountdownForEvaluation(u32 id, u32 v);

typedef struct {
    u8 a : 3;
    u8 b : 2;
} B;

#pragma opt_strength_reduction off
void ClanPub_ApplyEntryEvaluationResults(u8 *p)
{
    s32 i;
    B buf;
    u8 *q;
    MenuWidget_InitializeEntryGroupCountdownForEvaluation(*(u16 *)(p + 0x80));
    i = 0;
    goto c1;
b1:
    q = p + 0xcc + i * 0x7c;
    MI_CpuFill8(&buf, 0, 1);
    buf.a = q[3];
    buf.b = q[5];
    MenuWidget_StoreEntryEvaluationSummary(*(u16 *)q, &buf, p[i * 0x7c + 0x144]);
    i++;
c1:
    if (i < p[0x82]) goto b1;
    if (((s32)(*(u32 *)(p + 0x9c) << 30)) >> 31) {
        i = 1;
        goto c2;
b2:
        MenuWidget_ExpireEntryGroupCountdownForEvaluation(*(u16 *)(p + 0x8c + i * 2), 3);
        i++;
c2:
        if (i < p[0x89]) goto b2;
    }
}
#pragma opt_strength_reduction reset

#pragma opt_lifetimes reset
