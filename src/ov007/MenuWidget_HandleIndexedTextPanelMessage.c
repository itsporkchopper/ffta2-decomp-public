#include "types.h"

extern void func_ov007_02136df4(void *p, u32 i);
extern void UiObj_ShowTree(void *p);
extern void UiObj_HideTree(void *p);
extern void UiObj_Destroy(void *p);
extern void Stub_ReturnZero(void *p, u32 q);
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern void UiTextPanel_HideById(u32 a);

typedef struct { u32 pad[0x20]; u32 f0 : 1; s32 f1 : 1; u32 f2 : 1; u32 f3 : 1; s32 f4 : 1; } S;

u32 MenuWidget_HandleIndexedTextPanelMessage(S *p, u32 *m)
{
    switch (m[0]) {
    case 1: {
        u8 *d = (u8 *)m[1];
        *(u32 *)((u8 *)p + 0x80) = 0;
        ((u8 *)p)[0x7c] = 3;
        ((u8 *)p)[0x84] = d[0];
        UiTextPanel_Show(1, 0x63, 0x4274, 0);
        func_ov007_02136df4(p, ((u8 *)p)[0x84]);
        UiObj_ShowTree(p);
        break;
    }
    case 5:
        p->f0 = 1;
        break;
    case 4:
        UiTextPanel_HideById(0x63);
        break;
    case 8:
        if (p->f1) {
            UiObj_HideTree(p);
            p->f1 = 0;
        }
        break;
    case 6:
        p->f3 = 1;
        if (p->f4) {
            UiObj_Destroy(p);
        }
        break;
    default:
        Stub_ReturnZero(p, 0);
        return;
    }
    return 0;
}
