#include "types.h"

typedef struct Args { u8 a; u8 b; u8 c; u32 d; } Args;
extern void UiObj_Create(u32 a, u32 b, u32 c, u32 *d);
extern u32 func_ov007_02133c80(u32 a, u32 b);

void ClanPub_CreateEntryHeader(u8 a, u8 b, u8 c, u32 d)
{
    u32 t[3];
    Args args;
    args.a = a;
    args.b = b;
    args.c = c;
    args.d = d;
    t[1] = (u32)&args;
    UiObj_Create(0, 0x94, (u32)func_ov007_02133c80, t);
}
