#include "types.h"

typedef struct {
    u32 a, b;
} E;
extern s32 gArenaBackingHeapIds[];

extern E *Mem_GetHeapEntry(u32 n);
extern u32 Mem_GetMainHeapBase(void);
extern u32 OS_GetArenaLo(u32 a);
extern u32 OS_GetArenaHi(u32 a);
extern u32 OS_InitAlloc(u32 a, u32 b, u32 c, u32 d);
extern void OS_SetArenaLo(u32 a, u32 b);
extern u32 OS_CreateHeap(u32 a, u32 b, u32 c);
extern void OS_SetCurrentHeap(u32 a, u32 b);
extern s32 OS_GetTotalFreeSize(u32 a, u32 b);
extern u32 OS_AllocFromHeap(u32 a, u32 b, u32 c);
extern u32 NNS_FndCreateExpHeapEx(u32 a, u32 b, u32 c);
extern void NNS_FndSetAllocModeForExpHeap(u32 a, u32 b);

void Mem_InitializeArenaHeap(u32 a, u32 b, s32 c, u32 d)
{
    s32 *tab = gArenaBackingHeapIds;
    E *e = Mem_GetHeapEntry(b);
    if (e == 0) {
        return;
    }
    e->b = 0;
    if (a == 0) {
        u32 r = Mem_GetMainHeapBase();
        tab[a] = 0;
        e->a = r + d;
    } else {
        if (tab[a] < 0) {
            u32 x = OS_GetArenaLo(a);
            u32 y = OS_GetArenaHi(a);
            u32 z = OS_InitAlloc(a, x, y, d);
            OS_SetArenaLo(a, z);
            if (a == 3) {
                return;
            }
            x = OS_GetArenaLo(a);
            y = OS_GetArenaHi(a);
            tab[a] = OS_CreateHeap(a, x, y);
            OS_SetCurrentHeap(a, tab[a]);
        }
        if (c < 0) {
            c = OS_GetTotalFreeSize(a, tab[a]);
        }
        e->a = OS_AllocFromHeap(a, tab[a], c);
    }
    e->b = NNS_FndCreateExpHeapEx(e->a, c, 2);
    NNS_FndSetAllocModeForExpHeap(e->b, 1);
}
