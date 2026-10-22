#include "types.h"

typedef struct {
    u8 pad[0x84];
    u8 f : 1;
    u8 pad85[3];
    u32 w88;
    u32 w8c;
    u32 w90;
} S;

extern u8 *data_ov008_02139b40;
extern u32 func_020850f8(u32 a, u32 b, u32 c);
extern void func_020b02dc(u32 a, u32 b, u32 c);
extern u32 func_0204b328(u32 a);

void func_ov008_021336d4(S *s)
{
    u32 r;
    if (s->f == 0) {
        return;
    }
    s->f = 0;
    r = func_020850f8((u16)(*(u16 *)(data_ov008_02139b40 + data_ov008_02139b40[0x1715] * 0x30 + 0x334) + 0xcf08), 0, 0);
    func_020b02dc(s->w88, r, 0);
    if (r != 0) {
        r = func_0204b328(r);
    }
    func_020b02dc(s->w8c, r, 0);
    if (r != 0) {
        r = func_0204b328(r);
    }
    func_020b02dc(s->w90, r, 0);
}
