#include "menu_graphics_unit_resource.h"
typedef struct { u8 pad[0x14]; s32 subDisplayState; u8 pad2[0x14]; s32 f2c; u8 pad3[0x20]; void *f50; } S;
extern S gMenuGraphicsSubDisplayTransitionOffsetX;
extern void ItemInfo_StopUnitTypeEquipmentPermissionView(void);
extern void Bg_ConfigureSubLayout(s32);
extern void *ResourceHeap_Alloc(s32, s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void Mem_FreeThunk(void *);
#pragma opt_propagation off
#pragma opt_common_subs off
void MenuTransition_RestoreMenuAfterItemInfoResourcesRelease(void) {
    void *q;
    void *source;
    S *s;
    MenuGraphicsUnitResourceState **pp;
    ItemInfo_StopUnitTypeEquipmentPermissionView();
    Bg_ConfigureSubLayout(0);
    gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState = 11;
    gMenuGraphicsSubDisplayTransitionOffsetX.f2c = 0;
    q = ResourceHeap_Alloc(4, 0x579c);
    s = &gMenuGraphicsSubDisplayTransitionOffsetX; pp = &gMenuGraphicsUnitResourceState; source = s->f50; *pp = q; MI_CpuCopy8(source, q, 0x579c);
    Mem_FreeThunk(gMenuGraphicsSubDisplayTransitionOffsetX.f50);
    gMenuGraphicsSubDisplayTransitionOffsetX.f50 = 0;
}
