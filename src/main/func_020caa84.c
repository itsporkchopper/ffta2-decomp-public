#include "types.h"
extern void func_ov003_02134248(void *w);
extern void func_ov003_02136e2c(void *w, s32 n);
extern void func_02041e10(void);
extern void func_020f65b8(void);
extern s32 func_0201f568(void);
extern void func_020caa5c(void *w, s32 n);
void func_020caa84(void *w, s32 n)
{
    s32 r;
    func_ov003_02134248(w);
    func_ov003_02136e2c(w, n);
    func_02041e10();
    switch (n) {
    case 3:
    case 8:
    case 9:
        func_020f65b8();
        break;
    case 2:
        r = func_0201f568();
        if (r == 2 || r == 5) break;
        func_020f65b8();
        break;
    }
    func_020caa5c(w, n);
}
