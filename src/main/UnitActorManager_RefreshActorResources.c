#include "types.h"
typedef struct B { u8 pad0[0x12]; u8 f12; u8 f13; } B;
typedef struct N {
    struct N *next;
    u8 pad4[0xbc];
    B *c0;
    u8 pad_c4[0x20];
    void *e4;
    u32 e8;
    u16 ec;
} N;
typedef struct { u8 pad[0x25a0]; N *head; void *p5a4; } O;
extern void *Mem_AllocHeap5(u32 n);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void Mem_Free(void *p);
extern void Battle_CancelTileSearchRequest(void *p);
extern void SpriteAnim_CompactResourceBuffers(void *p, u32 a);
extern void UnitActor_PreparePaletteBuffer(void *o, N *n);
extern void Map_GetTileDimensions(u8 *a, u8 *b);
extern B *Battle_AllocateTileSearchRequest(u32 a, u32 b);
extern u32 UnitActor_GetUnit(N *n);
extern void Battle_InitializeTileSearchRequestFromUnit(B *b, u32 a);
extern u32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern void Battle_EnqueueTileSearchRequest(B *b);
#pragma opt_lifetimes off
void UnitActorManager_RefreshActorResources(O *o, u32 arg)
{
    void *buf;
    N *n;
    u8 pr[2];
    n = o->head;
    goto c1;
b1:
    if (n->e4 != 0) {
        buf = Mem_AllocHeap5(n->ec);
        MI_CpuCopy8(n->e4, buf, n->ec);
        Mem_Free(n->e4);
        n->e4 = buf;
        n->e8 = 0;
    }
    if (n->c0 != 0) {
        Battle_CancelTileSearchRequest(n->c0);
        Mem_Free(n->c0);
        n->c0 = 0;
    }
    n = n->next;
c1:
    if (n != 0) goto b1;
    SpriteAnim_CompactResourceBuffers(o->p5a4, arg);
    n = o->head;
    goto c2;
b2:
    if (n->e4 != 0) {
        Mem_Free(n->e4);
        n->e4 = 0;
    }
    UnitActor_PreparePaletteBuffer(o, n);
    n = n->next;
c2:
    if (n != 0) goto b2;
    n = o->head;
    goto c3;
b3:
    if (n->c0 != 0) {
        Mem_Free(n->c0);
        n->c0 = 0;
        Map_GetTileDimensions(&pr[1], &pr[0]);
        n->c0 = Battle_AllocateTileSearchRequest(pr[1], pr[0]);
        Battle_InitializeTileSearchRequestFromUnit(n->c0, UnitActor_GetUnit(n));
        n->c0->f12 = Unit_GetBattleSlotProperty(UnitActor_GetUnit(n), 0x2e);
        n->c0->f13 = Unit_GetBattleSlotProperty(UnitActor_GetUnit(n), 0x2f);
        Battle_EnqueueTileSearchRequest(n->c0);
    }
    n = n->next;
c3:
    if (n != 0) goto b3;
}
