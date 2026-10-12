#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(u32); } Obj;
extern u8 *data_ov005_02138dc0;
extern int func_02101c54(u8 *);
extern int func_02101f58(u8 *);
extern int func_021022bc(u8 *);

void func_ov005_02133388(Obj *p)
{
    for (;;) {
        if (func_02101c54(data_ov005_02138dc0 + 0x48)
            && func_02101c54(data_ov005_02138dc0 + 0x6c)
            && func_02101f58(data_ov005_02138dc0 + 0x90)
            && func_021022bc(data_ov005_02138dc0 + 0xb4)
            && func_021022bc(data_ov005_02138dc0 + 0xdc)
            && func_021022bc(data_ov005_02138dc0 + 0x104)
            && func_021022bc(data_ov005_02138dc0 + 0x12c)) {
            return;
        }
        p->cb(1);
    }
}
