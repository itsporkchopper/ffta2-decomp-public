#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(u32); } Obj;
extern u8 *data_ov005_02138dc0;
extern void func_02101da8(u8 *);
extern void func_0210206c(u8 *, u32);
extern void func_021023e4(u8 *, u32);
extern int func_02101e54(u8 *);
extern int func_0210219c(u8 *);
extern int func_02102514(u8 *);

void func_ov005_02133534(Obj *p)
{
    func_02101da8(data_ov005_02138dc0 + 0x48);
    func_0210206c(data_ov005_02138dc0 + 0x90, 0);
    func_021023e4(data_ov005_02138dc0 + 0xb4, 0);
    func_021023e4(data_ov005_02138dc0 + 0xdc, 2);
    for (;;) {
        if (func_02101e54(data_ov005_02138dc0 + 0x48)
            && func_0210219c(data_ov005_02138dc0 + 0x90)
            && func_02102514(data_ov005_02138dc0 + 0xb4)
            && func_02102514(data_ov005_02138dc0 + 0xdc)) {
            return;
        }
        p->cb(1);
    }
}
