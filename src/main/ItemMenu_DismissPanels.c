#include "types.h"
typedef struct { u32 f0; u32 f4; } G8;
extern struct { u32 f0; u32 f4_unused; G8 *f8; } data_02132410;
typedef struct { u8 pad[0xc]; void (*fc)(s32); } C;
extern void func_020e639c(void);
extern s32 func_020e649c(void);
extern void func_0210aa58(void);
extern s32 func_0210aa68(void);
extern void UiObj_RequestDestroy(void *p);
extern void UiObj_HideTree(void *p);
extern void Sound_PlayMenuEffect(s32 a);

void ItemMenu_DismissPanels(s32 a, s32 b, C *c, void *d, void *e, void *f, void *g)
{
    if (data_02132410.f8 != 0) {
        if (data_02132410.f8->f4 != 2) {
            func_020e639c();
            goto c1;
            b1:
            c->fc(1);
            c1:
            if (func_020e649c() != 6) goto b1;
        } else {
            func_0210aa58();
            goto c2;
            b2:
            c->fc(1);
            c2:
            if (func_0210aa68() == 0) goto b2;
        }
    }
    if (b != 0) {
        UiObj_RequestDestroy(d);
        UiObj_RequestDestroy(e);
        UiObj_RequestDestroy(f);
        UiObj_RequestDestroy(g);
    } else {
        UiObj_HideTree(d);
        UiObj_HideTree(e);
        UiObj_HideTree(f);
        UiObj_HideTree(g);
    }
    if (a != 0) {
        Sound_PlayMenuEffect(5);
    }
}
