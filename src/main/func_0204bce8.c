#include "types.h"

extern s32 data_021299c4[];
extern s32 data_021299bc[];
extern s32 data_021299b4[];
extern s32 data_021299ac[];
extern struct { u32 pad0; u32 pad4; s32 f8; } data_02129998;
extern void func_020a18a4(s32 a, s32 *b);
extern void func_0208610c(s32 p);
extern void func_020a5000(s32 a);

void func_0204bce8(s32 i)
{
    if (data_021299c4[i] != -1) {
        func_020a18a4(1, &data_021299c4[i]);
    }
    if (data_021299bc[i] != -1) {
        func_020a18a4(9, &data_021299bc[i]);
    }
    if (data_021299b4[i] != 0) {
        func_0208610c(data_021299b4[i]);
        data_021299b4[i] = 0;
    }
    if (data_021299ac[i] != 0) {
        func_0208610c(data_021299ac[i]);
        data_021299ac[i] = 0;
    }
    if (data_02129998.f8 != 0) {
        func_020a5000(3);
        data_02129998.f8 = 0;
    }
}
