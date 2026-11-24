#include "types.h"
typedef struct { void *f0; u32 f4; void *f8; u32 fc; } E;
typedef struct { u8 pad[0x10]; void *f10; } O;
extern E gItemIconLoadSlots[];
extern u32 gItemIconBankHeaders[];
extern char gItemIconPakAllocPathFmt[];
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void OS_SPrintf(void *buf, void *fmt, u32 n);
extern O *UiResource_LoadFileByMode(void *name, u32 b, u32 c);
void ItemIcon_StartBankLoad(u32 idx, u32 b)
{
    u8 buf[0x40];
    E *e = &gItemIconLoadSlots[idx];
    O *o;
    void *p;
    if (e->f0 != 0 || e->f8 != 0) return;
    MI_CpuFill8(buf, 0, 0x40);
    OS_SPrintf(buf, gItemIconPakAllocPathFmt, idx);
    o = UiResource_LoadFileByMode(buf, b, 1);
    e->f0 = o;
    p = o->f10;
    e->f8 = p;
    e->f4 = gItemIconBankHeaders[idx];
    e->fc = 1;

}