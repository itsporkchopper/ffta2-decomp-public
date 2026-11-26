#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#include "types.h"
typedef struct {
    u16 a;
    u8 b;
    u8 pad;
} E;
typedef struct {
    u8 n;
    u8 pad;
    E e[4];
} L;
typedef struct {
    u8 pad[0x8];
    u32 f8;
} Obj;
typedef struct {
    u8 pad0[8];
    u8 n0;
    u8 pad1;
    struct { u16 a; u8 b; u8 pad; } e0[2];
    u8 n1;
    struct { u8 a; u8 b; } e1[4];
    u8 n2;
    u8 e2[4];
} T;
extern u8 data_ov007_0214263a[];
extern u8 gMenuWidgetEntryGroup0DisplayHeader[];
extern u8 gMenuWidgetEntryGroup1DisplayPreset[];
extern u8 data_ov007_02142692[];
extern u32 func_020e524c(u32 a);
extern Obj *UiElement_FindById(void *a, u32 b);
extern void func_020b0c04(void *a, u32 b);
extern void UiText_Clear(void *a);
extern void MenuWidget_UpdateEntryGroupDisplay(void *a, u32 b, void *c, void *d, u32 e);

typedef struct {
    u8 pad[0x3f8];
    T *p3f8;
    u32 f3fc;
    u32 f400;
} S;

void MenuWidget_UpdateEntryGroupDisplays(S *a, u32 b) {
    L l;
    signed long i;
    Obj *o;
    u32 r;
    if (a->p3f8 == 0) {
        return;
    }
    r = func_020e524c(a->f400);
    l.n = a->p3f8->n0;
    i = 0;
    goto C1;
B1:
    l.e[i].a = a->p3f8->e0[i].a;
    l.e[i].b = a->p3f8->e0[i].b;
    func_020b0c04(UiElement_FindById((u8 *)a + 0x24, *(u16 *)(data_ov007_0214263a + i * 10)), r);
    i++;
C1:
    if (i < l.n) goto B1;
    goto F1;
G1:
    l.e[i].b = 0xff;
    i++;
F1:
    if (i < 4) goto G1;
    MenuWidget_UpdateEntryGroupDisplay(a, 0, gMenuWidgetEntryGroup0DisplayHeader, &l, b);
    l.n = a->p3f8->n1;
    i = 0;
    goto C2;
B2:
    l.e[i].a = a->p3f8->e1[i].a;
    l.e[i].b = a->p3f8->e1[i].b;
    i++;
C2:
    if (i < l.n) goto B2;
    goto F2;
G2:
    l.e[i].b = 0xff;
    i++;
F2:
    if (i < 4) goto G2;
    MenuWidget_UpdateEntryGroupDisplay(a, 1, gMenuWidgetEntryGroup1DisplayPreset, &l, b);
    l.n = a->p3f8->n2;
    i = 0;
    goto C3;
B3:
    l.e[i].a = a->p3f8->e2[i];
    l.e[i].b = 0xff;
    i++;
C3:
    if (i < l.n) goto B3;
    goto F3;
G3:
    l.e[i].b = 0xff;
    i++;
F3:
    if (i < 4) goto G3;
    MenuWidget_UpdateEntryGroupDisplay(a, 2, data_ov007_02142692, &l, b);
    o = UiElement_FindById((u8 *)a + 0x24, 0x3f);
    o->f8 &= ~0x400000;
    UiText_Clear(o);
    o = UiElement_FindById((u8 *)a + 0x24, 0x40);
    o->f8 &= ~0x400000;
    UiText_Clear(o);
}
