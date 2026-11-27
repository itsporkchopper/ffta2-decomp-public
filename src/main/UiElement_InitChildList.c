#include "types.h"

typedef struct {
    u8 pad0[6];
    u8 b6;
    u8 pad7[9];
    u8 layoutId;
    u8 rowCount;
    u8 columnCount;
    u8 b13;
    u8 b14;
} UiChildListDescriptorAccess;

typedef struct {
    u8 pad0[4];
    s16 originX;
    s16 originY;
} UiLayoutOriginAccess;

typedef struct {
    UiLayoutOriginAccess *layout;
} UiElementOwnerAccess;

typedef struct {
    u8 pad0[4];
    s16 originX;
    s16 originY;
    u16 cellWidth;
    u16 cellHeight;
} UiListLayoutAccess;

typedef struct {
    u8 pad0[0x40];
    u32 f40;
    u8 pad44[0x24];
} UiListRenderObjectAccess;

typedef struct {
    u8 pad0[0x20];
    u16 width;
    u16 height;
    u8 pad24[0x58];
    UiListRenderObjectAccess *renderObject;
    u8 pad80[0x10];
    u16 h90;
    u16 h92;
    u8 pad94[4];
    u16 h98;
    u16 h9a;
    u8 pad9c[0xe];
    u16 haa;
    u8 bac;
    u8 bad;
    u16 hae;
    u8 padb0[0x14];
    u32 fc4_lo : 2;
    u32 fc4_a : 5;
    u32 fc4_b : 1;
} UiChildListAccess;

typedef struct {
    UiChildListDescriptorAccess *descriptor;
    UiElementOwnerAccess *owner;
    u8 pad8[0xc];
    UiChildListAccess *childList;
} UiChildListElementAccess;

typedef struct {
    u32 parent;
    u32 drawContext;
    UiListLayoutAccess *layout;
    u16 columnCount;
    u16 rowCount;
    u16 cellWidth;
    u16 cellHeight;
    u16 z;
    u32 drawCallback;
} UiChildListCreateInfo;

extern UiListLayoutAccess *UiResource_FindLayoutById(u32 a, u32 b);
extern UiChildListAccess *UiList_Create(UiChildListCreateInfo *s);
extern void UiObj_SetRect(UiChildListAccess *x, s32 a, s32 b, u32 c, u32 d);
extern void UiElements_SetTextBufferSlotBlockCount(void *q, s32 a);
extern void UiElements_BuildFromLayout(void *q, u32 a, u32 b, u32 c);
extern void UiObj_AttachChild(void *a, UiChildListAccess *x);

s32 UiElement_InitChildList(UiChildListElementAccess *element, u32 resource, u8 *parentObject)
{
    UiChildListDescriptorAccess *descriptor = element->descriptor;
    UiListLayoutAccess *layout = UiResource_FindLayoutById(resource, descriptor->layoutId);
    UiElementOwnerAccess *owner = element->owner;
    UiChildListAccess *childList;
    UiListRenderObjectAccess *renderObject;
    UiChildListCreateInfo createInfo;

    createInfo.drawContext = (u32)parentObject;
    createInfo.cellWidth = layout->cellWidth;
    createInfo.cellHeight = layout->cellHeight;
    createInfo.drawCallback = 0;
    createInfo.parent = (u32)parentObject;
    createInfo.columnCount = descriptor->columnCount;
    createInfo.rowCount = descriptor->rowCount;
    createInfo.z = 0;
    createInfo.layout = layout;
    childList = element->childList = UiList_Create(&createInfo);
    UiObj_SetRect(childList, (s16)(layout->originX - owner->layout->originX), (s16)(layout->originY - owner->layout->originY),
                  (u16)(layout->cellWidth * descriptor->columnCount), (u16)(layout->cellHeight * descriptor->rowCount));
    childList->h90 = childList->width;
    childList->h92 = childList->height;
    childList->h98 = descriptor->rowCount;
    childList->h9a = descriptor->columnCount;
    childList->fc4_b = ((descriptor->b6 >> 5) & 1) != 0;
    childList->bac = descriptor->b13;
    childList->bad = descriptor->b14;
    childList->haa = 0;
    childList->fc4_lo = 0;
    childList->hae = 0;
    renderObject = childList->renderObject;
    renderObject->f40 |= 2;
    ((u8 *)renderObject)[0x34] = descriptor->rowCount;
    ((u8 *)renderObject)[0x35] = descriptor->columnCount;
    UiElements_SetTextBufferSlotBlockCount((u8 *)renderObject + 0x24, (s8)parentObject[0x37]);
    UiElements_BuildFromLayout((u8 *)renderObject + 0x24, resource, descriptor->layoutId, 0);
    if ((u8 *)renderObject + 0x24 != 0) {
        renderObject->f40 &= ~1;
    }
    UiObj_AttachChild(parentObject, childList);
    return 0;
}
