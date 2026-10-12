#include "types.h"
extern u8 *data_ov004_0213e0c8;
extern BOOL func_02101c54(u8 *p);
extern BOOL func_02101f58(u8 *p);
extern BOOL func_021022bc(u8 *p);
extern void func_02009594(void *p, u32 v, u32 n);
void func_ov004_02133b4c(u8 *a) {
    for (;;) {
        if (func_02101c54(data_ov004_0213e0c8) != 0
            && func_02101f58(data_ov004_0213e0c8 + 0x24) != 0
            && func_021022bc(data_ov004_0213e0c8 + 0x48) != 0
            && func_021022bc(data_ov004_0213e0c8 + 0x70) != 0) {
            break;
        }
        (*(void (**)(u32))(a + 0xc))(1);
    }
    func_02009594(*(void **)(data_ov004_0213e0c8 + 0x88), 0, *(u32 *)(data_ov004_0213e0c8 + 0x84));
}
