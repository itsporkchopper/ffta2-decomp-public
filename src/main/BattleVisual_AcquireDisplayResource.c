#include "types.h"

typedef struct { s32 f0, f4, f8, fc, f10; } E;
typedef struct { u8 pad[0x6b8]; s32 f6b8; } S;
typedef struct { u8 pad[0x6d4]; s32 f6d4; } S2;

extern s32 *List_FindByKey(s32 a);
extern E *BattleVisual_FindUnusedDisplayResourceSlot(void *s);
extern s32 Graphics_GetDisplayResourceEntry(s32 a, s32 b);
extern s32 Graphics_CalculateDisplayTextureBytes(void);
extern s32 Heap_AllocById(s32 a, s32 b);
extern void Graphics_QueueDisplayResourceEntryTransfer(s32 a, s32 b, s32 c);
extern s32 List_Prepend(s32 a, E *b);

s32 BattleVisual_AcquireDisplayResource(u8 *s, s32 b)
{
    s32 *q;
    E *e;

    q = List_FindByKey(*(s32 *)(s + 0x6b8));
    if (q != 0) {
        q[2]++;
        return 1;
    }
    e = BattleVisual_FindUnusedDisplayResourceSlot(s);
    if (e == 0) return 0;
    e->f8++;
    e->fc = b;
    Graphics_GetDisplayResourceEntry(*(s32 *)(s + 0x6d4), b);
    e->f10 = Heap_AllocById(8, Graphics_CalculateDisplayTextureBytes());
    Graphics_QueueDisplayResourceEntryTransfer(*(s32 *)(s + 0x6d4), b, e->f10);
    *(s32 *)(s + 0x6b8) = List_Prepend(*(s32 *)(s + 0x6b8), e);
    return 1;
}
