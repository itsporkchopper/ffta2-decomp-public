#include "types.h"

typedef struct { u8 pad[8]; u8 w; u8 h; } S;
typedef struct { u8 x, y; } Pr;
typedef struct { u8 pad[0x20]; u32 f20; } O;

extern s32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern O *Battle_FindAiAbilityUnitRecord(S *s, u32 a, u32 b);
extern s32 Battle_ClassifyAiAbilityTargetEligibility(S *s, u32 a, u32 b);
extern s32 Array_ReadSignedByteGridCell(S *s, s8 *buf, u32 x, u32 y);
extern s32 abs(s32 v);
extern void Array_WriteSignedByteGridCell(S *s, s8 *buf, u32 x, u32 y, s32 v, u32 add);

#pragma opt_propagation off
#pragma opt_common_subs off
void Battle_ApplyAiTargetEligibilityToPositionGrid(S *s, s8 *buf, u32 c, u32 d, Pr *list, s32 count)
{
    s32 n;
    s32 m1;
    u32 cx;
    s32 k;
    s32 t;
    O *o;
    u32 flag;
    u32 cy;
    cx = Unit_GetBattleSlotProperty(c, 0x2e) & 0xff;
    cy = Unit_GetBattleSlotProperty(c, 0x2f) & 0xff;
    o = Battle_FindAiAbilityUnitRecord(s, d, c);
    t = Battle_ClassifyAiAbilityTargetEligibility(s, c, d);
    if (t == -2) {
        return;
    }
    m1 = -1;
    n = count;
    k = 0;
    goto cond;
body:
    if (list[k].x >= s->w) goto next;
    if (list[k].y >= s->h) goto next;
    if (Array_ReadSignedByteGridCell(s, buf, list[k].x, list[k].y) < 0) goto next;
    {
        flag = 1;
        if (o->f20 & 0x10) {
            s32 dx = abs(cx - list[k].x);
            s32 dy = abs(cy - list[k].y);
            if (dx + dy <= 2) {
                if (dx == 0 || dy == 0) {
                    flag = 0;
                }
            }
        }
        if (flag != 0 && t > 0) {
            Array_WriteSignedByteGridCell(s, buf, list[k].x, list[k].y, 2, 1);
        } else {
            Array_WriteSignedByteGridCell(s, buf, list[k].x, list[k].y, m1, 0);
        }
    }
next:
    k++;
cond:
    if (k < n) goto body;
}
