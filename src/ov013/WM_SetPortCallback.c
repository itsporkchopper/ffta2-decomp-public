#include "types.h"

typedef struct {
    u16 type;
    u16 f2;
    u16 f4;
    u16 f6;
    u32 f8;
    u32 fc;
    u16 f10;
    u16 f12;
    u8 pad14[6];
    u16 f1a;
    u32 f1c;
    u16 f20;
    u16 f22;
    u8 pad24[0x20];
} M;

typedef struct {
    u8 pad[0xcc];
    void (*fcc[16])(M *);
    u32 f10c[16];
} P;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern void OS_GetMacAddress(void *p);
extern s32 WMi_CheckInitialized(void);
extern P *WMi_GetSystemWork(void);
extern u16 WM_GetConnectedAIDs(void);
extern u16 WM_GetAID(void);

s32 WM_SetPortCallback(u32 a, void (*f)(M *), u32 c)
{
    M m;
    u32 s;
    s32 r;
    P *p;
    if (f != 0) {
        MI_CpuFill8(&m, 0, 0x44);
        m.type = 0x82;
        m.f2 = 0;
        m.f4 = 0x19;
        m.f6 = a;
        m.f8 = 0;
        m.fc = 0;
        m.f10 = 0;
        m.f1a = 0xffff;
        m.f1c = c;
        m.f12 = 0;
        OS_GetMacAddress(&m.pad14);
    }
    s = OS_DisableInterrupts();
    r = WMi_CheckInitialized();
    if (r != 0) {
        OS_RestoreInterrupts(s);
        return r;
    }
    p = WMi_GetSystemWork();
    p->fcc[a] = f;
    p->f10c[a] = c;
    if (f != 0) {
        m.f22 = WM_GetConnectedAIDs();
        m.f20 = WM_GetAID();
        f(&m);
    }
    OS_RestoreInterrupts(s);
    return 0;
}
