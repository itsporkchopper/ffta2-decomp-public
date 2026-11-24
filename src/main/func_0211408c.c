#include "types.h"
#pragma opt_propagation off
#pragma opt_lifetimes off
typedef struct { u32 f0; u32 f4; } P;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; } E;
extern P gResourceHeapArena;
extern E gResourceHeaps[];
extern E gResourceHeapSizes[];
extern u32 gResourceHeapEntryPools[];
extern char data_02132f8c[];
extern char data_02132f94[];
extern u32 data_0211e8d0;
extern s32 Mem_AllocSigned(s32 a, u32 b);
extern void func_02114000(s32 a);
extern void func_021143b8(s32 a);
extern u32 func_02113fd4(u32 a);
extern u32 func_020860b8(s32 a, u32 b);
extern void MI_CpuFill8(u32 a, u32 b, u32 c);
extern void func_02086284(void *a, void *b);
extern E *Pool_AllocEntryThunk(void *a, s32 b, s32 c);
extern void DList_Append(void *a, void *b);
extern void func_0211465c(void);
void func_0211408c(void)
{
    u8 i;
    E *e;
    gResourceHeapArena.f4 = 0x29ee0;
    gResourceHeapArena.f0 = Mem_AllocSigned(4, 0x29ee0);
    func_02114000(0x258);
    if (data_0211e8d0 != 0) {
        s16 n = 0x80;
        u32 sz = (n * 0x14 + 0x1f) & ~0x1f;
        gResourceHeapEntryPools[0x14] = n;
        gResourceHeapEntryPools[3] = func_020860b8(3, sz);
        MI_CpuFill8(gResourceHeapEntryPools[3], 0, sz);
    }
    i = 0;
    goto cond1;
body1:
    if (i != 4) func_021143b8(i);
    i++;
cond1:
    if (i < 5) goto body1;
    gResourceHeaps[0].f0 = func_02113fd4(0x18800);
    gResourceHeaps[0].f4 = 0x18800;
    gResourceHeaps[1].f0 = func_02113fd4(0xe800);
    gResourceHeaps[1].f4 = 0xe800;
    if (data_0211e8d0 != 0) {
        func_02086284(data_02132f8c, gResourceHeapEntryPools);
        gResourceHeaps[4].f10 = 4;
        gResourceHeaps[4].f0 = func_020860b8(3, 0xb400);
        gResourceHeaps[4].f4 = 0xb400;
        e = Pool_AllocEntryThunk(gResourceHeapEntryPools, 3, 0x14);
        e->f8 = gResourceHeaps[4].f0;
        e->fc = gResourceHeaps[4].f4;
        DList_Append(e, data_02132f94);
        data_0211e8d0 = 0;
    }
    i = 0;
    goto cond2;
body2:
    if (i != 2) {
        if (i != 3) {
            if (i != 4) {
                e = Pool_AllocEntryThunk(gResourceHeapEntryPools, 4, 0x14);
                e->f8 = gResourceHeaps[i].f0;
                e->fc = gResourceHeapSizes[i].f0;
                DList_Append(e, &gResourceHeaps[i].f8);
            }
        }
    }
    i++;
cond2:
    if (i < 5) goto body2;
    func_0211465c();
}
