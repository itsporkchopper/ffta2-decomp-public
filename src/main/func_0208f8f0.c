#include "types.h"
typedef struct { u32 p[3]; s32 f0c; } G;
typedef struct { u32 p[2]; s32 f8; } S;
extern G *data_0212eea8;
extern void func_0208efdc(void);
extern void func_0208f29c(void);
extern void func_020d5d08(void);
void func_0208f8f0(S *s)
{
    switch (s->f8) {
    case 0:
        func_0208efdc();
        s->f8 = 1;
        break;
    case 1:
        func_0208f29c();
        if (data_0212eea8 == 0) return;
        if (((data_0212eea8->f0c << 26) >> 31) == 0) return;
        func_020d5d08();
        break;
    }
}
