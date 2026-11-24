#include "types.h"

typedef struct A { u8 type; u8 pad1[7]; struct A *next; struct A *prev; } A;
extern A *gEfxResourceGroupsByType[4];
extern void *gEfxCurrentResourceGroup;
extern void *data_02128f1c;
extern void *data_02128f34;
extern void *data_02128b64;
extern void *data_02128b84;
extern void *data_02128b74;
extern void func_02036774(void);
extern void func_020388bc(void);
extern void func_02028df0(void);
extern void func_0202f3f4(void);
extern void func_0202bbf4(void);
extern void Efx_ReleaseInstancesByResourceGroup(A *n);
extern void Mem_FreeAny(A *n);

void Efx_ReleaseResourceGroup(A *n)
{
    if (n == 0) return;
    if (n->prev != 0) {
        n->prev->next = n->next;
    } else {
        gEfxResourceGroupsByType[n->type] = n->next;
    }
    if (n->next != 0) {
        n->next->prev = n->prev;
    }
    gEfxCurrentResourceGroup = n;
    data_02128f1c = (u8 *)n + 0x10;
    func_02036774();
    data_02128f34 = (u8 *)n + 0x1c;
    func_020388bc();
    data_02128b64 = (u8 *)n + 0x220;
    func_02028df0();
    data_02128b84 = (u8 *)n + 0x224;
    func_0202f3f4();
    data_02128b74 = (u8 *)n + 0x228;
    func_0202bbf4();
    Efx_ReleaseInstancesByResourceGroup(n);
    Mem_FreeAny(n);
}
