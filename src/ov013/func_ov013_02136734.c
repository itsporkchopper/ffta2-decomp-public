#include "types.h"

typedef struct {
    u8 pad[0xc8];
    void *fc8;
} P;

extern u32 func_02008b2c(void);
extern void func_02008b40(u32 v);
extern s32 func_ov013_021361cc(void);
extern P *func_ov013_021361bc(void);

s32 func_ov013_02136734(void *f)
{
    u32 s = func_02008b2c();
    s32 r = func_ov013_021361cc();
    if (r != 0) {
        func_02008b40(s);
        return r;
    }
    func_ov013_021361bc()->fc8 = f;
    func_02008b40(s);
    return 0;
}
