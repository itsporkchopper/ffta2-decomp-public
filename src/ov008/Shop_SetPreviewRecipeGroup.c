#include "types.h"

typedef struct {
    u8 pad0[6];
    u16 f6;
    u8 pad8[2];
    u8 arr[6];
    u8 f10;
    u8 f11;
    u8 pad12[0x3b];
    u8 flag0 : 1;
} S;

typedef struct {
    u16 f0, f2, f4;
} R;

extern S data_ov008_02139b60;
extern u8 data_ov008_02139b6a[];

extern R *Shop_GetRecipeGroupData(void);
extern u32 ItemRecipe_GetData(u16 v);
extern void Shop_SortRecipeIngredientIds(u16 *out, u32 v);
extern u8 *func_020cb444(u32 v);

void Shop_SetPreviewRecipeGroup(u32 a)
{
    R *r = Shop_GetRecipeGroupData();
    u16 buf[4];
    s32 i;
    if (a == 0 || r == 0 || data_ov008_02139b60.f10 == 1) {
        return;
    }
    data_ov008_02139b60.flag0 = 1;
    data_ov008_02139b60.f6 = a;
    Shop_SortRecipeIngredientIds(buf, ItemRecipe_GetData(r->f4));
    i = data_ov008_02139b60.f11 = 0;
    goto cond;
body:
    if (buf[i] != 0) {
        u8 *p = func_020cb444(buf[i]);
        ((volatile u8 *)data_ov008_02139b6a)[data_ov008_02139b60.f11] = p[4];
        ((volatile S *)&data_ov008_02139b60)->f11++;
    }
    i++;
cond:
    if (i < 3) goto body;
}
