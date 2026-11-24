#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E data_0212f0dc[];
extern u32 G2S_GetBG0CharPtr(void);
extern u32 G2S_GetBG1CharPtr(void);
extern u32 G2S_GetBG2CharPtr(void);
extern u32 G2S_GetBG3CharPtr(void);
u32 func_020a22e8(u32 k, u32 off) {
    u32 r = 0;
    switch (k) {
    case 0: r = off + data_0212f0dc[k].a + G2S_GetBG0CharPtr(); break;
    case 1: r = off + data_0212f0dc[k].a + G2S_GetBG1CharPtr(); break;
    case 2: r = off + data_0212f0dc[k].a + G2S_GetBG2CharPtr(); break;
    case 3: r = off + data_0212f0dc[k].a + G2S_GetBG3CharPtr(); break;
    }
    return r;
}
