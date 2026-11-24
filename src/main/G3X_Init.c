#include "types.h"

extern void G3X_ClearFifo(void);
extern void G3X_InitMtxStack(void);
extern void G3X_InitTable(void);

void G3X_Init(void)
{
    G3X_ClearFifo();
    *(vu32 *)0x4000504 = 0;
    while (*(vu32 *)0x4000600 & 0x8000000) {
    }
    *(vu16 *)0x4000060 = 0;
    *(vu32 *)0x4000600 = 0;
    *(vu32 *)0x4000010 = 0;
    *(vu16 *)0x4000060 |= 0x2000;
    *(vu16 *)0x4000060 |= 0x1000;
    *(vu16 *)0x4000060 &= 0xffffcffd;
    *(vu16 *)0x4000060 = (*(vu16 *)0x4000060 & ~0x3000) | 0x10;
    *(vu16 *)0x4000060 &= 0xcffb;
    *(vu32 *)0x4000600 |= 0x8000;
    *(vu32 *)0x4000600 = (*(vu32 *)0x4000600 & ~0xc0000000) | 0x80000000;
    G3X_InitMtxStack();
    *(vu32 *)0x4000350 = 0;
    *(vu16 *)0x4000354 = 0x7fff;
    *(vu16 *)0x4000356 = 0;
    *(vu32 *)0x4000358 = 0;
    *(vu16 *)0x400035c = 0;
    *(vu16 *)0x4000008 &= ~3;
    G3X_InitTable();
    *(vu32 *)0x40004a4 = 0x1f0080;
    *(vu32 *)0x40004a8 = 0;
    *(vu32 *)0x40004ac = 0;
}
