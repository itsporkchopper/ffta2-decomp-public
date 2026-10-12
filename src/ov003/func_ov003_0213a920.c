#include "types.h"

typedef struct G { u8 pad[0x88ac]; s32 w88ac; s32 w88b0; } G;
typedef struct R { u8 pad[6]; u8 b[6]; } R;
extern G *data_ov003_0213f0a0;
extern R *func_020cb7a8(void);
extern void func_ov003_0213a8f0(u32 a);

void func_ov003_0213a920(void)
{
    R *r = func_020cb7a8();
    data_ov003_0213f0a0->w88ac = r->b[0];
    data_ov003_0213f0a0->w88b0 = r->b[1];
    func_ov003_0213a8f0(r->b[2]);
    func_ov003_0213a8f0(r->b[3]);
    func_ov003_0213a8f0(r->b[4]);
    func_ov003_0213a8f0(r->b[5]);
}
