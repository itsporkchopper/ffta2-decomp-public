#include "types.h"
#pragma opt_propagation off
typedef struct { u16 h0; u16 p2; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; } G;
extern G data_02131bb8;
typedef struct { u8 b[14]; } B14;
extern B14 data_02131c3c;
extern const B14 data_0211e5fc;
extern void func_020140f0(void *, u32);
extern u32 func_020421f4(void *, u32);
void func_020f9bec(u32 a, u32 b)
{
    B14 *d;
    const B14 *s;
    if (data_02131bb8.fc != 0) return;
    d = &data_02131c3c;
    s = &data_0211e5fc;
    *d = *s;
    func_020140f0(&data_02131c3c, a);
    if (b != 0) {
        data_02131bb8.fc = 0;
    } else {
        data_02131bb8.fc = func_020421f4(&data_02131c3c, 7);
    }
}
