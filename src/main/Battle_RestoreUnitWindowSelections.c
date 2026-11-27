#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
extern void Battle_EnableCursorHeightWindow(void);
extern void Battle_SetUnitWindowSelection(s32, s32, s32, u8 *);
extern s32 Battle_GetBusyUnitWindowCode(void);
extern void MapCursor_SetMode(s32);
void Battle_RestoreUnitWindowSelections(Vt *vt, s32 b, u32 fl, u8 *c, s32 s0, s32 s1, s32 s2)
{
    if (fl & 4) Battle_EnableCursorHeightWindow();
    if (fl & 1) Battle_SetUnitWindowSelection(s0, s2, 0, c);
    if (fl & 2) Battle_SetUnitWindowSelection(s1, s2, 1, c + 8);
    vt->f(1);
    goto cond;
body:
    vt->f(1);
cond:
    if (Battle_GetBusyUnitWindowCode() != 0) goto body;
    MapCursor_SetMode(b);
}
