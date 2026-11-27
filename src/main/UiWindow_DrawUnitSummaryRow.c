#include "types.h"

typedef struct Obj {
    u8 pad0[0x80];
    s32 f80;
} Obj;

typedef struct Ent {
    u8 pad0[8];
    u32 f8_0 : 27;
    u32 f8_27 : 1;
} Ent;

extern s32 gTextEntryDetailSubstitutionValue;

extern Ent *UiElement_FindById(void *p, s32 n);
extern void UiText_SetMessage(Ent *e, u32 a, s32 z);
extern s32 UiWindow_GetUnitSummaryRowItemAndFlag(Obj *o, u32 idx, s32 *out);
extern s32 Unit_GetProperty(s32 a, s32 b);

s32 UiWindow_DrawUnitSummaryRow(Obj *o, void *p, s32 unused, u32 id)
{
    s32 flag;
    Ent *e;
    s32 r;
    u32 n;

    e = UiElement_FindById(p, 2);
    UiText_SetMessage(e, (u16)(id + 0x23b7), 0);
    r = UiWindow_GetUnitSummaryRowItemAndFlag(o, id, &flag);
    e->f8_27 = (flag != 0);
    e = UiElement_FindById(p, 3);
    n = 0x23bd;
    if (Unit_GetProperty(o->f80, 6) != 0x80 && r != 0xffff) {
        if (id == 5) {
            n = n + 1;
            gTextEntryDetailSubstitutionValue = r;
        } else {
            n = (u16)(r + 0x2af8);
        }
    }
    UiText_SetMessage(e, n, 0);
    e->f8_27 = (flag != 0);
    return 1;
}
