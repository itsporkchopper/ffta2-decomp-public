#include "types.h"

typedef struct {
    u8 pad0[4];
    void *w4;
} G;

extern G *data_ov011_02143ca0;
extern s32 func_0208ac10(void);
extern void Mem_Free(void *);

void func_ov011_0213f190(void) {
    if (data_ov011_02143ca0 == 0) return;
    if (func_0208ac10() == 3 || func_0208ac10() == 6) {
        Mem_Free(data_ov011_02143ca0->w4);
        data_ov011_02143ca0->w4 = 0;
    }
    Mem_Free(data_ov011_02143ca0);
    data_ov011_02143ca0 = 0;
}
