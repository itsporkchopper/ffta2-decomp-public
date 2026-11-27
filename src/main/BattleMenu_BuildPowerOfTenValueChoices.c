#include "types.h"
extern struct { u32 pad[1]; u32 f4; } gBattleMenuRetainedChoiceState;
extern u32 Msg_GetString(u32 a, s32 b, s32 c);
extern u32 Unit_GetProperty(u32 a, s32 b);
extern u8 *SaveData_GetUnitRosterBase(void);
extern void BattleMenu_DisableEntry(void *self, s32 i);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 UiTextPanel_GetMinimumGroupY(s32 a);
extern void UiWindow_GetOrCreateNumericWindow(s32 a, void *b);
typedef struct {
    u8 pad0[0x7c];
    u32 f7c;
    u8 pad1[0x5c4 - 0x80];
    u32 f5c4[4];
} S;
typedef struct {
    u32 f0;
    u8 pad4[0x16 - 4];
    s16 f16;
    u8 pad18[0x1a - 0x18];
    u8 f1a;
    u8 pad1b[0x20 - 0x1b];
    u32 f20;
    u8 pad24[0x34 - 0x24];
    u32 f34;
} A;
static inline s32 chk(u32 h, s32 m)
{
    return (Unit_GetProperty(h, 8) & m) != 0;
}
#pragma opt_strength_reduction off
s32 BattleMenu_BuildPowerOfTenValueChoices(S *self, A *a, u8 *b)
{
    struct {
        u32 w0;
        u32 w1;
        u32 w2;
        u16 h0;
        u16 h1;
    } buf;
    s32 j;
    s32 i;
    u32 acc;
    u32 v;
    acc = 10;
    i = 0;
    v = Unit_GetProperty(self->f7c, 0xe) & 0xff;
    j = i;
    goto cond;
body:
    {
        u32 h;
        s32 f;
        *(u32 *)(b + i * 4 + 4) = Msg_GetString((u16)(j + 0x38c + 0x2000), 0, 0);
        *(u16 *)(b + i * 2 + 0x408) = j + 0xa;
        h = self->f7c;
        f = 1;
        if (!chk(h, 1)) {
            if (!chk(h, 4)) f = 0;
        }
        if (f) {
            if (j == 1 && v < 0xb) {
                BattleMenu_DisableEntry(self, i);
            } else if (j == 2 && v < 0x15) {
                BattleMenu_DisableEntry(self, i);
            } else if (j == 3 && v < 0x28) {
                BattleMenu_DisableEntry(self, i);
            }
        } else {
            if (acc > *(u32 *)(SaveData_GetUnitRosterBase() + 0x25dc)) BattleMenu_DisableEntry(self, i);
        }
        self->f5c4[i] = acc;
        acc = acc * 10;
        i++;
        j++;
    }
cond:
    if (j < 4) goto body;
    a->f0 = 2;
    a->f34 = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.f4 + 0x3b8 + 0x800), 0, 0);
    a->f20 = 0;
    a->f1a = i > 5 ? 5 : i;
    MI_CpuFill8(&buf, 0, 0x10);
    buf.w2 = 2;
    buf.h0 = 0xfff;
    buf.h1 = UiTextPanel_GetMinimumGroupY(0) + 8;
    UiWindow_GetOrCreateNumericWindow(0, &buf);
    a->f16 = a->f16 - 0x10;
    return i;
}
