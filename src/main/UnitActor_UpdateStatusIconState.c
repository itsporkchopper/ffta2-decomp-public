#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#include "types.h"
typedef struct {
    u8 b0;
    u8 pad[3];
    u32 f4;
    u8 rest[0x1c];
} E;
typedef struct {
    E e[12];
    u8 b1b0;
    s8 b1b1;
    u8 flag : 1;
} G;
extern G data_021316ec;
extern s32 DualScreen3D_IsEnabled(void);
extern void UnitActor_StepStatusIconAnimation(void *p);
extern void UnitActor_RebuildStatusIconSelection(u32 a, void *p, s32 c);
void UnitActor_UpdateStatusIconState(void)
{
    s32 i;
    if (DualScreen3D_IsEnabled() != 0) {
        return;
    }
    if (data_021316ec.b1b0 == 0) {
        data_021316ec.b1b1 = 0x1f;
    } else if (data_021316ec.b1b0 == 1) {
        data_021316ec.b1b1 = data_021316ec.b1b1 - 2;
        if (data_021316ec.b1b1 <= 1) {
            data_021316ec.b1b1 = 1;
        }
    } else if (data_021316ec.b1b0 == 2) {
        data_021316ec.b1b1 = data_021316ec.b1b1 + 2;
        if (data_021316ec.b1b1 >= 0x1f) {
            data_021316ec.b1b1 = 0x1f;
            data_021316ec.b1b0 = 0;
        }
    }
    if (data_021316ec.b1b1 <= 1) {
        return;
    }
    i = 0;
    goto c1;
b1:
    if (data_021316ec.e[i].b0 != 0) {
        UnitActor_StepStatusIconAnimation(data_021316ec.e[i].rest);
    }
    i++;
c1:
    if (i < 12) {
        goto b1;
    }
    if (data_021316ec.flag) {
        data_021316ec.flag = 0;
        i = 0;
        goto c2;
b2:
        if (data_021316ec.e[i].b0 != 0) {
            UnitActor_RebuildStatusIconSelection(data_021316ec.e[i].f4, data_021316ec.e[i].rest, 1);
        }
        i++;
c2:
        if (i < 12) {
            goto b2;
        }
    }
}
