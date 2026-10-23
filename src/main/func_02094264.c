#include "types.h"
extern u8 *func_020bca94(void);
extern u32 func_020b5278();
extern u32 func_020b4e18(u32, u32);
extern u32 func_020b5980();
extern void func_0209420c();
static inline BOOL z6(u32 a) { return func_020b4e18(a, 6) == 0; }
static inline BOOL m8(u32 a, u32 m) { return (func_020b4e18(a, 8) & m) != 0; }
void func_02094264(u32 a)
{
    u8 *p;
    u32 h;
    s32 i;
    s32 fl;
    s32 y;
    s32 x;
    p = func_020bca94();
    i = 0;
    goto cond;
body:
    h = func_020b5278(p, 0x4a);
    if (!z6(h)) {
        if (func_020b5980(h, 1) == 0) {
            fl = 0;
            switch (a) {
            case 1:
                if (m8(h, 1)) fl = 1;
                break;
            case 2:
                if (m8(h, 4)) fl = 1;
                break;
            case 4:
                if (m8(h, 0x20)) fl = 1;
                break;
            case 0:
                y = 0;
                x = 0;
                if (!m8(h, 1)) {
                    if (!m8(h, 4)) x = 1;
                }
                if (x) {
                    if (!m8(h, 0x20)) y = 1;
                }
                if (y) fl = 1;
                break;
            }
            if (fl) func_0209420c(h);
        }
    }
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
}
