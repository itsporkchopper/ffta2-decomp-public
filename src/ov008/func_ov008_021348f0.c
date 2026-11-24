#include "types.h"

extern const u16 data_ov008_02139a6c[8];
extern void func_020b2574(u32 a, void *b);
extern void UiObj_ShowTree(u32 a);
extern void func_020e0ac0(u32 a, u32 b, u32 c, u32 d);
extern void func_ov008_021348c4(void);
extern void func_020e0b90(u32 a);
extern void Stub_ReturnZero(u32 a, u32 b);

typedef struct { u16 v[8]; } T16;

u32 func_ov008_021348f0(u32 a, u32 *b)
{
    T16 t;
    switch (*b) {
    case 1:
        t = *(const T16 *)data_ov008_02139a6c;
        func_020b2574(a, &t);
        UiObj_ShowTree(a);
        break;
    case 3:
        func_020e0ac0(1, 0x4b, 0x23c8, 0);
        func_ov008_021348c4();
        break;
    case 4:
        func_020e0b90(0x4b);
        break;
    default:
        Stub_ReturnZero(a, 0);
        return;
    }
    return 0;
}
