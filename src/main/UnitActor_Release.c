#include "types.h"
typedef struct Nd { struct Nd *next; u32 f4, f8, fc; u8 *f10; } Nd;
extern void *UnitActor_GetUnit(void *o);
extern s32 Unit_UsesThreeByTwoFootprint(void *o);
extern Nd *List_Remove(Nd *l, Nd *n);
extern Nd *List_FindByKey(Nd *l, void *k);
extern void SpriteAnim_Release(u32 a, void *b);
extern void Mem_Free(void *p);
extern void UnitActor_RemoveStatusIconEntryByUnit(void *p);
extern void UnitActor_ReleasePaletteBuffer(void *o);
extern void Task_Kill(u32 p);
extern void Battle_CancelTileSearchRequest(u32 p);
extern void MI_CpuFill8(void *a, s32 b, s32 c);

#pragma opt_common_subs off
#pragma opt_lifetimes off
void UnitActor_Release(u8 *a, u8 *o)
{
    Nd *n;
    Nd *nx;
    s32 i;
    if (Unit_UsesThreeByTwoFootprint(UnitActor_GetUnit(o)) != 0) {
        i = 0;
        goto c1;
    b1:
        n = ((Nd **)(a + 0x25b4))[i];
        goto c2;
    b2:
        ((Nd **)(a + 0x25b4))[i] = List_Remove(((Nd **)(a + 0x25b4))[i], n);
        SpriteAnim_Release(*(u32 *)(a + 0x25a4), n->f10);
        n->f10 = 0;
        n->fc = 0;
        n = ((Nd **)(a + 0x25b4))[i];
    c2:
        if (n != 0) goto b2;
        i++;
    c1:
        if (i < 5) goto b1;
        Mem_Free(*(void **)(a + 0x25b0));
        Mem_Free(*(void **)(a + 0x25ac));
        *(u32 *)(a + 0x25ac) = 0;
        *(u32 *)(a + 0x25b0) = 0;
        *(u32 *)(a + 0x25a8) = 0;
    }
    UnitActor_RemoveStatusIconEntryByUnit(UnitActor_GetUnit(o));
    UnitActor_ReleasePaletteBuffer(o);
    *(Nd **)(a + 0x25a0) = List_Remove(*(Nd **)(a + 0x25a0), (Nd *)o);
    n = *(Nd **)(o + 0x78);
    goto c3;
b3:
    nx = n->next;
    *(Nd **)(o + 0x78) = List_Remove(*(Nd **)(o + 0x78), n);
    if (List_FindByKey(*(Nd **)(n->f10 + 0x150), o + 0x1c) != 0) {
        *(Nd **)(n->f10 + 0x150) = List_Remove(*(Nd **)(n->f10 + 0x150), (Nd *)(o + 0x1c));
    }
    SpriteAnim_Release(*(u32 *)(a + 0x25a4), n->f10);
    n->f10 = 0;
    n->fc = 0;
    n = nx;
c3:
    if (n != 0) goto b3;
    if (*(u32 *)(o + 0xf0) != 0) {
        Task_Kill(*(u32 *)(o + 0xf0));
        *(u32 *)(o + 0xf0) = 0;
    }
    n = *(Nd **)(o + 0x7c);
    goto c4;
b4:
    nx = n->next;
    *(Nd **)(o + 0x7c) = List_Remove(*(Nd **)(o + 0x7c), n);
    if (List_FindByKey(*(Nd **)(n->f10 + 0x150), o + 0x1c) != 0) {
        *(Nd **)(n->f10 + 0x150) = List_Remove(*(Nd **)(n->f10 + 0x150), (Nd *)(o + 0x1c));
    }
    SpriteAnim_Release(*(u32 *)(a + 0x25a4), n->f10);
    n->f10 = 0;
    n->fc = 0;
    n = nx;
c4:
    if (n != 0) goto b4;
    if (*(u32 *)(o + 0x88) != 0) Mem_Free(*(void **)(o + 0x88));
    if (*(u32 *)(o + 0xc0) != 0) {
        Battle_CancelTileSearchRequest(*(u32 *)(o + 0xc0));
        Mem_Free(*(void **)(o + 0xc0));
    }
    if (*(u32 *)(o + 0xe4) != 0) Mem_Free(*(void **)(o + 0xe4));
    MI_CpuFill8(o, 0, 0xf8);
}
#pragma opt_common_subs reset
#pragma opt_lifetimes reset
