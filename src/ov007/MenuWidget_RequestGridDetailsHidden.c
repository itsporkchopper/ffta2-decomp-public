#include "types.h"

typedef struct S S;
struct S {
    u8 pad[0x7c];
    u8 mode;
    u8 pad1[7];
    u8 b84;
    u8 pad2;
    u16 h86;
    u8 pad3[0x70c - 0x88];
    void *c[5];
    void *o720;
    u8 pad4[0x72c - 0x724];
    s32 g0 : 1;
    s32 g1 : 1;
    s32 g2 : 1;
    s32 g3 : 1;
    u32 p730;
};

extern u32 gMenuWidgetEntryGridDetailResourceNameStorage[];
extern void UiTextPanel_HideById(u32 v);
extern u32 ResourceLoad_GetFilePayloadByKey(u32 a, void *b);
extern void UiTextPanel_SetGroupOffset(u32 a, u32 b, s32 c);
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern void MenuWidget_RequestGridObjectTreeClose(void *s);
extern void MenuWidget_SetIconGridInputSuppressed(void *o, u32 v);
extern void *MenuWidget_CreateScrollIndicator(u32 a);
extern void *MenuWidget_CreateItemIconTextList(u32 a, u32 b);
extern void *MenuWidget_CreateTextPanelHost(u32 a, u32 b, u32 c);
extern void *MenuWidget_CreateOscillatingCellOverlay(u32 a);
extern void *MenuWidget_CreateCellOverlay(u32 a);
extern void MenuWidget_StartGridCellOverlayMove(void *s, s32 a, u32 b);
extern void MenuWidget_SetOscillatingCellOverlayOrigin(void *o, s32 a, s32 b);
extern void MenuWidget_SetCellOverlayOrigin(void *o, s32 a, s32 b);

void MenuWidget_RequestGridDetailsHidden(S *s, s32 flag)
{
    u32 r;
    s32 x, y;

    if (s == 0) return;
    if (s->mode != 10) return;
    if (flag != 0) {
        if (s->g1) return;
        if (s->g2) return;
        UiTextPanel_HideById(0x71);
        if (s->c[0] != 0) MenuWidget_RequestGridObjectTreeClose(s->c[0]);
        if (s->c[1] != 0) MenuWidget_RequestGridObjectTreeClose(s->c[1]);
        if (s->c[2] != 0) MenuWidget_RequestGridObjectTreeClose(s->c[2]);
        if (s->c[3] != 0) MenuWidget_RequestGridObjectTreeClose(s->c[3]);
        if (s->c[4] != 0) MenuWidget_RequestGridObjectTreeClose(s->c[4]);
        MenuWidget_SetIconGridInputSuppressed(s->o720, 1);
        s->b84 = 0;
        s->g1 = 1;
    } else {
        if (!s->g2) return;
        if (s->g3) return;
        r = ResourceLoad_GetFilePayloadByKey(s->p730, gMenuWidgetEntryGridDetailResourceNameStorage);
        UiTextPanel_SetGroupOffset(0, 0, -0x36);
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        UiTextPanel_Show(0, 0x71, 0x23de, 1);
        s->c[0] = MenuWidget_CreateScrollIndicator(r);
        s->c[1] = MenuWidget_CreateItemIconTextList(s->h86, r);
        s->c[2] = MenuWidget_CreateTextPanelHost(0x233b, s->h86 != 0xffff, r);
        s->c[3] = MenuWidget_CreateOscillatingCellOverlay(r);
        s->c[4] = MenuWidget_CreateCellOverlay(r);
        MenuWidget_StartGridCellOverlayMove(s, *(s16 *)((u8 *)s + 0x704), 0);
        x = (s16)-*(s16 *)((u8 *)s + 0x706);
        y = (s16)-*(s16 *)((u8 *)s + 0x708);
        MenuWidget_SetOscillatingCellOverlayOrigin(s->c[3], x, y);
        MenuWidget_SetCellOverlayOrigin(s->c[4], x, y);
        s->g2 = 0;
        s->g3 = 1;
    }
}
