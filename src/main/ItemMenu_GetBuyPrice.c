#include "types.h"

typedef struct { u8 pad[0xa]; u8 b; } A;
typedef struct { u16 pad[7]; u16 h; } B;
typedef struct { u16 h; } C;

extern u8 *func_020bd270(void);
extern A *func_020cb2cc(u32 a);
extern B *ItemData_GetRecord(u32 a);
extern C *func_020cb400(u32 a);
extern BOOL func_0210ac3c(void);

u32 ItemMenu_GetBuyPrice(u32 a)
{
    float f;
    A *o = func_020cb2cc(*(u8 *)(func_020bd270() + 0x2000 + 0x5e8));
    if (o == 0) f = 1.0f;
    else f = (float)(100 - o->b) / 100.0f;
    f *= (func_0210ac3c() != 0) ? 0.8f : 1.0f;
    {
        s32 ok;
        if (a != 0 && a < 0x19c) ok = 1; else ok = 0;
        if (ok != 0) {
            float x = (float)ItemData_GetRecord(a)->h;
            x *= f;
            return (u32)x;
        }
    }
    {
        s32 ok;
        if (a >= 0x19c && a < 0x1af) ok = 1; else ok = 0;
        if (ok == 0) return 0;
        {
            float x = (float)func_020cb400(a)->h;
            x *= f;
            return (u32)x;
        }
    }
}
