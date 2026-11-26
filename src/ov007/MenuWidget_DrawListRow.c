#include "types.h"

typedef struct { u32 pad[2]; u32 pad2 : 22; u32 f : 1; } B;

extern B *UiElement_FindById(void *p, u32 i);
extern void UiImage_SetTextureRectIndex(B *b, u32 v);
extern void MenuWidget_ApplyListRowVisibilityPreset(void *l, u32 i);
extern u32 MenuWidget_GetListContentKind(u32 a);
extern u32 MenuWidget_DrawEntryValueListItem(void *p, void *l, u32 a, u32 b);
extern u32 MenuWidget_DrawIndexedMessageRow(void *p, void *l, u32 a, u32 b);
extern u32 MenuWidget_DrawIndexedMessageImageRow(void *p, void *l, u32 a, u32 b);

typedef struct { u8 pad[0x9e]; s16 a9e; u8 pad2[2]; s16 aa2; s16 aa4; s16 aa6; s16 aa8; } T;

u32 MenuWidget_DrawListRow(u8 *p, void *l, u32 a2, u32 idx)
{
    u32 flag = 0;
    B *b;
    u32 cur;
    T *t;
    if (p == 0) {
        return 0;
    }
    MenuWidget_ApplyListRowVisibilityPreset(l, p[0x88]);
    b = UiElement_FindById(l, 4);
    b->f = 0;
    b = UiElement_FindById(l, 0x17);
    b->f = 0;
    b = UiElement_FindById(l, 0x16);
    b->f = 0;
    b = UiElement_FindById(l, 0x15);
    b->f = 0;
    b = UiElement_FindById(l, 0x18);
    b->f = 0;
    b = UiElement_FindById(l, 0x13);
    b->f = 0;
    switch (MenuWidget_GetListContentKind(p[0x88])) {
    case 0:
        if (MenuWidget_DrawEntryValueListItem(p, l, a2, idx) == 0) {
            return flag;
        }
        break;
    case 1:
        if (MenuWidget_DrawIndexedMessageRow(p, l, a2, idx) == 0) {
            return flag;
        }
        break;
    case 2:
        if (MenuWidget_DrawIndexedMessageImageRow(p, l, a2, idx) == 0) {
            return flag;
        }
        break;
    }
    t = *(T **)(p + 0x1d8);
    if (t == 0) {
        cur = 0;
    } else {
        cur = t->a9e * (t->aa6 + t->aa4) + (t->aa8 + t->aa2);
    }
    if (idx == cur) {
        flag = 1;
    }
    b = UiElement_FindById(l, 0x14);
    UiImage_SetTextureRectIndex(b, (u8)(flag ? 0x25 : 0x24));
    b = UiElement_FindById(l, 1);
    b->f = flag;
    b = UiElement_FindById(l, 2);
    b->f = flag;
    b = UiElement_FindById(l, 3);
    b->f = flag;
    return 1;
}
