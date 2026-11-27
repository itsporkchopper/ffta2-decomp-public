#pragma optimization_level 2
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#include "types.h"

typedef struct { u8 pad[3]; s8 f3; } E;
typedef struct { u16 h[0x15]; } R;
typedef struct { u16 a; u16 b; u16 c; } Q;
typedef struct { u16 id; u16 pad; R *r; s32 k[10]; } Ent;
typedef struct {
    u8 pad[0x9e];
    s16 h9e;
} X;
typedef struct {
    u8 pad[0x80];
    u32 w80;
    u32 pad84;
    X *x88;
} S;

extern u8 *gShop;
extern u32 EventScript_GetSavedEventState(void);
extern u32 Inventory_FindEntry(u32 a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern R *Shop_GetRecipeGroupData(u32 a);
extern u32 SaveData_GetFlag(u32 a);
extern Q *ItemRecipe_GetData(u32 a);
extern u32 ItemMenu_GetItemListingFlag(u32 a);
extern void *Mem_AllocSigned(u32 a, u32 b);
extern void MATH_QSort(void *base, u32 n, u32 size, void *cmp, void *buf);
extern void Mem_FreeThunk(void *p);
extern void UiList_ConfigureGrid(void *a, s32 b, u32 c, u32 d);
extern s32 UiList_GetVisibleRowCount(void *a);
extern void UiList_SetScrollAndSelection(void *a, u32 b, u32 c, u32 d);
extern void Shop_RequestRecipeGroupHelpRefresh(u32 a);
extern s32 Shop_CompareRecipeGroupsForDisplay(void *a, void *b);

#define G gShop
#define ENT(i) ((Ent *)(G + 0x334))[i]

void Shop_BuildRecipeGroupList(S *s)
{
    u16 arr[10] = {0};
    u32 lim;
    s32 i;
    s32 j;
    s32 j3;
    u32 flag;
    Ent *ent;
    R *r;
    Q *q;
    E *e;
    void *buf;
    u32 sz;
    s32 lg;
    u32 x, y, z;

    lim = EventScript_GetSavedEventState();
    for (i = 0; i < 0xcc; i++) {
        ((u32 *)(G + 4))[i] = Inventory_FindEntry((u16)(i + 0x1af));
    }
    MI_CpuFill8(G + 0x334, 0, 0x13e0);
    G[0x1714] = 0;
    i = 0;
    goto c0;
b0:
    flag = 1;
    r = Shop_GetRecipeGroupData(i);
    if (r == 0) goto n0;
    if (r->h[0] != 0 && r->h[0] > lim) goto n0;
    if (r->h[1] != 0 && SaveData_GetFlag(r->h[1]) == 0) goto n0;
    arr[0] = r->h[2];
    arr[1] = r->h[4];
    arr[2] = r->h[6];
    arr[3] = r->h[8];
    arr[4] = r->h[10];
    arr[5] = r->h[12];
    arr[6] = r->h[14];
    arr[7] = r->h[16];
    arr[8] = r->h[18];
    arr[9] = r->h[20];
    j = 0;
    goto c1;
b1:
    if (arr[j] == 0) goto n1;
    q = ItemRecipe_GetData(arr[j]);
    if (q == 0) goto n1;
    x = q->a;
    y = q->b;
    z = q->c;
    if (x != 0) {
        e = ((E **)(G + 4))[(s32)(x - 0x1af)];
        if (e != 0 && e->f3 > 0) goto hit;
    }
    if (y != 0) {
        e = ((E **)(G + 4))[(s32)(y - 0x1af)];
        if (e != 0 && e->f3 > 0) goto hit;
    }
    if (z == 0) goto n1;
    e = ((E **)(G + 4))[(s32)(z - 0x1af)];
    if (e == 0 || e->f3 <= 0) goto n1;
hit:
    if (flag == 0) goto n1;
    flag = 0;
    ENT(G[0x1714]).id = i;
    ENT(G[0x1714]).r = r;
    G[0x1714]++;
    goto after;
n1:
    j++;
c1:
    if (j < 10) goto b1;
after:
    if (flag != 0) goto n0;
    j = 0;
    goto c2;
b2:
    ent = &ENT(G[0x1714] - 1);
    if (arr[j] == 0) goto n2;
    q = ItemRecipe_GetData(arr[j]);
    if (q == 0) goto n2;
    ent->k[j] = 1;
    x = q->a;
    y = q->b;
    z = q->c;
    if (x != 0) {
        e = ((E **)(G + 4))[(s32)(x - 0x1af)];
        if (e == 0 || e->f3 <= 0) goto t2;
    }
    if (y != 0) {
        e = ((E **)(G + 4))[(s32)(y - 0x1af)];
        if (e == 0 || e->f3 <= 0) goto t2;
    }
    if (z != 0) {
        e = ((E **)(G + 4))[(s32)(z - 0x1af)];
        if (e == 0 || e->f3 <= 0) goto t2;
    }
    ent->k[j] = 2;
t2:
    if (ItemMenu_GetItemListingFlag(arr[j]) != 0) {
        ent->k[j] = 3;
    }
n2:
    j++;
c2:
    if (j < 10) goto b2;
    j3 = 0;
    goto c3;
b3:
    if (ENT(G[0x1714] - 1).k[j3] != 0 && ENT(G[0x1714] - 1).k[j3] != 3) goto d3;
    j3++;
c3:
    if (j3 < 10) goto b3;
d3:
    if (j3 == 10) {
        if (i != *(u16 *)(G + 0x18bc)) {
            G[0x1714]--;
            MI_CpuFill8(&ENT(G[0x1714]), 0, 0x30);
        }
    } else {
        if (i == *(u16 *)(G + 0x18bc)) {
            *(u16 *)(G + 0x18bc) = 0;
        }
    }
n0:
    i++;
c0:
    if (i < 0x6a) goto b0;
    lg = 31 - __clz(G[0x1714]);
    if (lg > 0) {
        sz = (31 - __clz(G[0x1714]) + 1) * 4 * 2;
    } else {
        sz = 4;
    }
    buf = Mem_AllocSigned(5, sz);
    MATH_QSort(G + 0x334, G[0x1714], 0x30, Shop_CompareRecipeGroupsForDisplay, buf);
    Mem_FreeThunk(buf);
    UiList_ConfigureGrid(s->x88, s->x88->h9e, G[0x1714], 0);
    if (*(u16 *)(G + 0x1718) != 0) {
        i = 0;
        goto c4;
b4:
        if (*(u16 *)(G + 0x1718) == ENT(i).id) {
            G[0x1715] = i;
            goto d4;
        }
        i++;
c4:
        if (i < G[0x1714]) goto b4;
d4:
        if (i == G[0x1714]) {
            G[0x1715] = 0;
            G[0x1716] = 0;
            *(u16 *)(G + 0x1718) = 0;
        }
    } else {
        G[0x1715] = 0;
        G[0x1716] = 0;
    }
    if (G[0x1716] > G[0x1714] - UiList_GetVisibleRowCount(s->x88)) {
        G[0x1716] = G[0x1714] - UiList_GetVisibleRowCount(s->x88);
    }
    UiList_SetScrollAndSelection(s->x88, G[0x1716], G[0x1715], 0);
    Shop_RequestRecipeGroupHelpRefresh(s->w80);
}
