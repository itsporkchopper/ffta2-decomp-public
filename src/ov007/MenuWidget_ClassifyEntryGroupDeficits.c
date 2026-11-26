#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u16 id;
    u8 v;
    u8 pad;
} A;
typedef struct {
    u8 idx;
    u8 th;
} B;
typedef struct {
    u8 mode;
    u8 pad1[3];
    s32 lim;
    u8 n1;
    u8 pad2;
    A a[2];
    u8 n2;
    B b[4];
} P;

extern u8 gMenuWidgetListRowVisibilityGroup0Storage[];
extern u8 *func_020bd270(void);
extern s32 Inventory_GetOwnedMinusEquippedCount(u32 a);

#pragma opt_strength_reduction off
u32 MenuWidget_ClassifyEntryGroupDeficits(P *p)
{
    u8 t2[4];
    u8 t1[6];
    enum { I_MIN = -2147483647, I_MAX = 2147483647 } i;
    u32 n;
    t1[0] = gMenuWidgetListRowVisibilityGroup0Storage[0x2b4];
    t1[1] = gMenuWidgetListRowVisibilityGroup0Storage[0x2b5];
    t1[2] = gMenuWidgetListRowVisibilityGroup0Storage[0x2b6];
    t1[3] = gMenuWidgetListRowVisibilityGroup0Storage[0x2b7];
    t1[4] = gMenuWidgetListRowVisibilityGroup0Storage[0x2b8];
    t1[5] = gMenuWidgetListRowVisibilityGroup0Storage[0x2b9];
    if (p->mode == 1) {
        i = *(u16 *)(func_020bd270() + 0x25e0);
    } else {
        i = *(s32 *)(func_020bd270() + 0x25dc);
    }
    if (i < p->lim) {
        return 1;
    }
    n = 0;
    i = p->n1 - 1;
    goto c1;
b1:
    if (Inventory_GetOwnedMinusEquippedCount(p->a[i].id) < p->a[i].v) {
        n = (u8)(n + 1);
    }
    i--;
c1:
    if (i >= 0) goto b1;
    if (n != 0) {
        return t1[n - 1];
    }
    t2[0] = func_020bd270()[0x25e4];
    t2[1] = func_020bd270()[0x25e5];
    t2[2] = func_020bd270()[0x25e6];
    t2[3] = func_020bd270()[0x25e7];
    n = 0;
    i = p->n2 - 1;
    goto c2;
b2:
    if (t2[p->b[i].idx] < p->b[i].th) {
        n = (u8)(n + 1);
    }
    i--;
c2:
    if (i >= 0) goto b2;
    if (n != 0) {
        return (t1 + 2)[n - 1];
    }
    return 0;
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
