#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#include "types.h"

typedef struct { u8 pad[0xe]; s16 y; } B2;
typedef struct { u8 pad[0x12]; u16 w; } B1;

extern void *UiElement_FindById(void *p, u32 i);
extern void *MenuWidget_GetTimedEntryFlowLayoutResource(void);
extern void *MenuWidget_GetGridContentFlowLayoutResource(void);
extern void *ClanPub_GetResource(void);
extern u8 *UiResource_FindLayoutById(void *p, u32 v);
extern u8 gMenuWidgetListRowVisibilityGroup0Storage[];
extern u8 gMenuWidgetResourceSource[];

void MenuWidget_AdjustListViewport(u8 *p)
{
    B1 *o1[3];
    B2 *o2[3];
    u8 a[3];
    u8 b[3];
    s32 i;
    u8 *r;
    s32 d;
    r = 0;
    a[0] = gMenuWidgetListRowVisibilityGroup0Storage[0x2ec];
    a[1] = gMenuWidgetListRowVisibilityGroup0Storage[0x2ed];
    a[2] = gMenuWidgetListRowVisibilityGroup0Storage[0x2ee];
    b[0] = gMenuWidgetListRowVisibilityGroup0Storage[0x2ef];
    b[1] = gMenuWidgetListRowVisibilityGroup0Storage[0x2f0];
    b[2] = gMenuWidgetListRowVisibilityGroup0Storage[0x2f1];
    switch (p[0x84]) {
    case 0:
    case 3:
    case 4:
        switch (gMenuWidgetResourceSource[0]) {
        case 0:
            r = MenuWidget_GetTimedEntryFlowLayoutResource();
            break;
        case 1:
            r = MenuWidget_GetGridContentFlowLayoutResource();
            break;
        case 2:
            r = ClanPub_GetResource();
            break;
        }
        r = UiResource_FindLayoutById(r, 9);
        break;
    case 1:
    case 2:
    case 5:
        return;
    }
    i = 0;
    goto c1;
b1:
    o1[i] = UiElement_FindById(p + 0x24, a[i]);
    o2[i] = UiElement_FindById(p + 0x24, b[i]);
    i++;
c1:
    if (i < 3) goto b1;
    if (r == 0) {
        return;
    }
    d = *(u16 *)(r + 0xa) - 4;
    *(s16 *)(p + 0x1e) -= d;
    *(u16 *)(p + 0x22) += d;
    i = 0;
    goto c2;
b2:
    o1[i]->w += d;
    o2[i]->y += d;
    i++;
c2:
    if (i < 3) goto b2;
}
#pragma opt_lifetimes reset
