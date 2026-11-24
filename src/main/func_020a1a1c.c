#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
typedef struct { u32 pad[2]; u32 f8, fc; } R;
extern E data_0212f12c[];
extern u8 data_0212f054[];
extern u8 data_0212f154[];
extern u8 data_0212f140[];
extern u8 data_0212f208[];
extern u8 data_0212f148[];
extern void func_020862b4(void *, void *, u32);
extern R *Pool_AllocEntryThunk(void *, u32, u32);
extern void DList_Append(R *, void *);
extern void func_020a16c8(u32);
void func_020a1a1c(void) {
    R *r;
    func_020862b4(data_0212f154, data_0212f054, 4);
    func_020862b4(data_0212f140, data_0212f054, 4);
    func_020862b4(data_0212f208, data_0212f054, 3);
    func_020a16c8(1);
    data_0212f12c[1].a = 0x18000;
    data_0212f12c[1].b = 0x28000;
    r = Pool_AllocEntryThunk(data_0212f054, 4, 0x14);
    r->f8 = data_0212f12c[1].a;
    r->fc = data_0212f12c[1].b;
    DList_Append(r, data_0212f148);
    data_0212f12c[1].e = 1;
}
