#include "types.h"
typedef struct {
    u16 id;
    u8 b2, b3, cnt, b5;
    u16 pad6;
    u32 e[1];
} R;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u8 func_ov007_0213e298(u32 a);
extern u8 *func_020cb288(u32 a);
extern u32 func_020f524c(u32 a);
extern void func_020f50bc(u32 a, u8 *b);
extern u8 UnitList_CollectUnits(u32 a, u32 b, u32 *c, u32 d);
extern u32 Unit_GetProperty(u32 a, u32 b);

void MenuWidget_InitializeEntryPreview(R *r, u16 id)
{
    struct { u8 lo : 3; u8 m : 2; u8 hi : 3; } st;
    u32 fl;
    s32 i;
    if (id == 0) return;
    MI_CpuFill8(r, 0, 0x20);
    r->id = id;
    r->b2 = func_ov007_0213e298(id);
    r->b3 = func_020cb288(id)[0x29];
    if (func_020f524c(id) == 0) return;
    func_020f50bc(id, (u8 *)&st);
    r->b5 = st.m;
    r->cnt = UnitList_CollectUnits(1, id, r->e, 6);
    i = 0;
    goto cond;
body:
    fl = (Unit_GetProperty(r->e[i], 8) & 2) ? 1 : 0;
    if (fl != 0) {
        u32 t = r->e[i];
        r->e[i] = r->e[0];
        r->e[0] = t;
        return;
    }
    i++;
cond:
    if (i < r->cnt) goto body;
}
