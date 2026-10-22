#include "types.h"

typedef struct { u32 a; u32 b; } G;
extern G *data_ov013_0213d190;
extern u32 data_0212f280;
extern void func_020b26d8(void);
extern s32 func_020b204c(u32 a);
extern void func_020e0f6c(void);
extern void func_020a3924(u32 a);
extern void func_0201f188(void *a);

void func_ov013_0213480c(u32 *a)
{
    if (data_ov013_0213d190->b != 0) {
        u32 q;
        func_020b26d8();
        q = data_ov013_0213d190->b;
        for (;;) {
            if (func_020b204c(q) != 0) break;
            ((void (*)(s32))a[3])(1);
        }
        data_ov013_0213d190->b = 0;
    }
    func_020e0f6c();
    func_020a3924(data_ov013_0213d190->a);
    func_020a3924(data_0212f280);
    data_0212f280 = 0;
    func_0201f188(data_ov013_0213d190);
    data_ov013_0213d190 = 0;
}
