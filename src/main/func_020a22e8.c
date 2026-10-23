#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E data_0212f0dc[];
extern u32 func_02004914(void);
extern u32 func_02004968(void);
extern u32 func_020049d8(void);
extern u32 func_02004a70(void);
u32 func_020a22e8(u32 k, u32 off) {
    u32 r = 0;
    switch (k) {
    case 0: r = func_02004914(); return off + data_0212f0dc[k].a + r;
    case 1: r = func_02004968(); return off + data_0212f0dc[k].a + r;
    case 2: r = func_020049d8(); return off + data_0212f0dc[k].a + r;
    case 3: r = func_02004a70(); return off + data_0212f0dc[k].a + r;
    }
    return r;
}
