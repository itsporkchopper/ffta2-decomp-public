#include "types.h"
typedef struct { u32 f0; u32 f4; } P;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; } E;
extern P gResourceHeapArena;
extern P gResourceHeaps;
extern char gResourceHeapEntryPools[];
extern char gResourceHeapFreeLists[];
extern s32 Mem_AllocSigned(s32 a, u32 b);
extern void func_02114000(s32 a);
extern void func_021143b8(s32 a);
extern u32 func_02113fd4(u32 a);
extern E *Pool_AllocEntryThunk(void *a, s32 b, s32 c);
extern void DList_Append(void *a, void *b);
extern void func_0211465c(void);
void func_0211426c(void)
{
    u8 i;
    E *e;
    gResourceHeapArena.f4 = 0x10a00;
    gResourceHeapArena.f0 = Mem_AllocSigned(4, 0x10a00);
    func_02114000(0x80);
    i = 0;
    goto cond;
body:
    if (i != 4) func_021143b8(i);
    i++;
cond:
    if (i < 5) goto body;
    gResourceHeaps.f0 = func_02113fd4(0x10000);
    gResourceHeaps.f4 = 0x10000;
    e = Pool_AllocEntryThunk(gResourceHeapEntryPools, 4, 0x14);
    e->f8 = gResourceHeaps.f0;
    e->fc = gResourceHeaps.f4;
    DList_Append(e, gResourceHeapFreeLists);
    func_0211465c();
}
