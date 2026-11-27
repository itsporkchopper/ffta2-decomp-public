#include "types.h"
typedef struct {
    u8 pad[0x7c];
    u8 *p7c;
} Q;
typedef struct {
    u8 pad[0x14];
    Q *p14;
} P;
typedef struct {
    u8 pad[0x84];
    u8 f84;
    u8 pad2[0x1d6 - 0x85];
    u8 f1d6;
    u8 pad3[0x1dc - 0x1d7];
    u32 f1dc;
    u8 f1e0[0x40];
    u8 pad4[0x3e4 - 0x220];
    Q *p3e4;
    u8 pad5[0x3f4 - 0x3e8];
    u8 f3f4;
} S;
extern P *UiElement_FindById(void *a, u32 b);
extern u32 UiList_GetVisibleRowCount(Q *q);
extern void UiList_SetVisibleRowCount(Q *q);
extern void UiElements_SetTextBufferSlotBlockCount(void *a, u32 b);
extern void UiList_SetItemDrawCallback(Q *q, void *cb);
extern u32 MenuWidget_CollectStringSegments(u32 a, void *b, u32 c);
extern u32 MenuWidget_DrawStringListRow(void);
void MenuWidget_SetupStringList(S *a, u32 b, u32 c) {
    u8 *t;
    P *p = UiElement_FindById((u8 *)a + 0x24, 0x16);
    a->p3e4 = p->p14;
    if (a->f3f4 == 0) {
        a->f3f4 = UiList_GetVisibleRowCount(a->p3e4);
        *(u16 *)((u8 *)a->p3e4 + 0x98) = 0;
        UiList_SetVisibleRowCount(a->p3e4);
    }
    t = a->p3e4 ? a->p3e4->p7c : 0;
    if (t != 0) {
        UiElements_SetTextBufferSlotBlockCount(t + 0x24, 0x3e);
    }
    UiList_SetItemDrawCallback(a->p3e4, MenuWidget_DrawStringListRow);
    if (a->f84 == 0) {
        a->f1d6 = MenuWidget_CollectStringSegments(b, a->f1e0, 0x40);
        a->f1dc = c;
    }
}
